/* The game's frame, with the steps of the PS1's main loop (US 0x80010ED4). */
#include <stddef.h>
#include <string.h>

#include "frame_counter.h"
#include "game_globals.h"
#include "main_draw_commands.h"
#include "main_game_loop.h"
#include "main_video.h"
#include "libgpu.h"
#include "main_disc_image_header.h"
#include "main_vram_staging.h"
#include "main_vram_upload.h"
#include "render_data.h"
#include "scene_event_runners.h"
#include "game_functions.h"
#include "draw_env.h"
#include "area_door.h"
#include "callbacks_entity.h"
#include "flag_names.h"
#include "message_window.h"
#include "area_transition.h"
#include "audio_state.h"
#include "camera.h"
#include "collision_test.h"
#include "dialogue_event.h"
#include "event_scene.h"
#include "gameplay_state.h"
#include "map_drawing.h"
#include "message_data.h"
#include "player_record.h"
#include "player_struct.h"
#include "stage_tables.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_input.h"
#include "game_platform/sound/game_music.h"
#include "game_platform/debug/tour.h"
#include "game_platform/debug/warps.h"
#include "game_platform/generated/stage_areas.h"
#include "audio_sequence_engine.h"
#include "main_thread_scheduler.h"
#include "controller.h"
#include "main_controller_decode.h"
#include "recorded_input.h"

uint8_t g_quitRequested;


int g_fixOriginalBugs = 1;

int FixingOriginalBugs(void)
{
    return g_fixOriginalBugs && g_gameplayState.gameMode != 2;
}

/* The palettes the game changes as it runs go to video memory once a frame, as in the PS1's main loop.
   The upper strip loads only while g_skipUpperVramStrip is clear and the screen mode is 0. */
static void load_palette_strips(void)
{
    uint16_t *const upper = &g_mainVramStagingBuffers.committed[0];
    uint16_t *const lower = &g_mainVramStagingBuffers.committed[2048];
    const int upper_loaded = g_skipUpperVramStrip == 0 && g_screenMode == 0;
    if (upper_loaded) {
        LoadImage(&g_mainVramUploadRects[0], (unsigned long *)upper);
    }
    LoadImage(&g_mainVramUploadRects[1], (unsigned long *)lower);
    FIPaletteStrips(upper_loaded ? upper : NULL, lower);
}

/* The drawing areas the view distance needs */
static void use_start_settings(void)
{
    UseLargeDrawingAreas();
}

void game_start(void)
{
    KeepFileTables();
    use_start_settings();
    InitializeGameRuntime();
    g_mainFlowStateAll = 0;
    CreateCooperativeTask(0, MainFlowTaskLoop);
}

/* The draw buffer of the game frame the frames show, how many frames of it were drawn and how far the last one was.
   None while the game froze the display, so the screen keeps the last frame. */
static DrawBuffer *s_shown_buffer;
static int s_frames;
static float s_last_progress;
static int s_held_cleared_frame;

static void finish_frame(int keep_last_frame)
{
    const DrawBuffer *built = g_currentDrawBuffer;
    FIFrameArea((unsigned)g_gameplayState.location.bytes.stage << 8 | g_gameplayState.location.bytes.area);
    /* The fade goes on and the buffers take turns every frame, the frozen ones too, as in the PS1's main loop */
    UpdateScreenFadeOverlay();
    BeginFrameDraws();
    if (g_freezeDisplay != 0) {
        ReportFrameNotDrawn(1);
        s_shown_buffer = NULL;
    } else if (keep_last_frame && DisplayShown() && FrameDrawsNothing(built) &&
               (!built->draw.isbg || !s_held_cleared_frame)) {
        s_held_cleared_frame = built->draw.isbg;
        ReportFrameNotDrawn(0);
        s_shown_buffer = NULL;
    } else {
        s_held_cleared_frame = 0;
        s_shown_buffer = g_currentDrawBuffer;
        s_frames = 0;
    }
    g_drawBufferIndex ^= 1;
}

void game_frame_finish(void)
{
    finish_frame(1);
}

/* Each of the PS1's draw buffers shows the other one's frame while the next game frame is drawn into it. A frame
   between the game's frames shows its own instead. */
static void show_frame(const DrawBuffer *buffer)
{
    const DrawBuffer *other = buffer == &g_drawBuffers[0] ? &g_drawBuffers[1] : &g_drawBuffers[0];
    DISPENV display = buffer->display;
    if (memcmp(&display.disp, &other->draw.clip, sizeof(display.disp)) == 0) {
        display.disp = buffer->draw.clip;
    }
    PutDispEnv(&display);
}

void game_draw_frame(float progress)
{
    if (s_shown_buffer == NULL) {
        return;
    }
    const DrawBuffer *shown = s_shown_buffer;
    show_frame(shown);
    PutDrawEnv(&shown->draw);
    DrawFrame(shown, s_frames > 0, progress);
    s_frames++;
    s_last_progress = progress;
}

/* The game frame's own frame is drawn here, before the next game frame's files and palettes go up, as the PS1 draws
   it, since the game reads it back from its draw buffer. */
void game_draw_frame_end(void)
{
    if (s_shown_buffer != NULL && (s_frames == 0 || s_last_progress < 1.0f)) {
        game_draw_frame(1.0f);
    }
}

void game_draw(void)
{
    finish_frame(0);
    if (s_shown_buffer == NULL) {
        return;
    }
    PutDispEnv(&s_shown_buffer->display);
    PutDrawEnv(&s_shown_buffer->draw);
    DrawFrame(s_shown_buffer, 0, 1.0f);
}

void DrawSubtitles(void);

/* Elysium --trace notes each gameplay frame where the PS1 recording does, at UpdateRecordedInputPlayback (0x800B0634) */
static void trace_gameplay_frame(void)
{
    const MainControllerDecodeData *decoded = (const MainControllerDecodeData *)&g_controller0;
    uint16_t pad[5];
    if (g_gameplayState.stateData.bytes.state <= 0) {
        return;
    }
    pad[0] = g_controller0.held;
    pad[1] = g_controller0.pressed;
    pad[2] = g_controller0.released;
    pad[3] = decoded->words.axes.halfwords.sticks;
    pad[4] = decoded->words.axes.halfwords.directions;
    WriteGameTrace(g_gameplayState.gameMode, g_gameplayState.stateData.bytes.state,
                   (int)((uint8_t *)g_demoInputCursor - (uint8_t *)g_demoInput), pad);
}

void game_update(void)
{
    BeginFrameBuild();
    CommitDirtyVramStagingRows();
    g_currentDrawBuffer = &g_drawBuffers[g_drawBufferIndex];
    g_orderingTable = SceneOrderingTable(g_drawBufferIndex);
    ClearOTagR((unsigned long *)g_currentDrawBuffer->orderingTable, 8);
    ClearOTagR((unsigned long *)g_orderingTable, SceneDepths());
    ClearOTagR((unsigned long *)g_playerOrderingTables[g_drawBufferIndex], 512);
    g_nextPacket = (uint32_t *)g_primPacketAreas[g_primPacketBank][g_drawBufferIndex];
    g_nextEffectPacket = (uint32_t *)(MAIN_EFFECT_PACKET_BASE + g_drawBufferIndex * MAIN_EFFECT_PACKET_AREA_SIZE);
    FIFrameStart(g_nextPacket);
    ViewDistanceFrameStart();
    if (TourLoadSave() != 0) {
        CreateCooperativeTask(0, MainFlowTaskLoop);
        return;
    }
    TourStep();
    ReadControllers();
    PollBothControllerStates();
    ContinueDoorArrival();
    trace_gameplay_frame();
    RunCooperativeTasks();
    ProcessPendingDatLoads();
    /* Files load at once here, where the PS1 took many game frames, so new frames never show with old palettes */
    CommitDirtyVramStagingRows();
    UpdateAudioSequenceEngine();
    UpdateVibration();
    UpdateMessageSystem();
    load_palette_strips();
    DrawSubtitles();
    AdvanceMusic(game_frame_length());
    g_frameCounter++;
}

int game_frame_length(void)
{
    return g_ticksPerFrame != 0 ? g_ticksPerFrame : 1;
}

int OpenMessageBoxText(int box, uint8_t **table, uint8_t **page)
{
    const MessageWindow *window = &g_messageBoxes[box];
    if (window->flags == 0 || !window->textTable) {
        return 0;
    }
    *table = window->textTable;
    *page = window->pageStart;
    return 1;
}

void ReopenMessageBox(int box, uint8_t *table, int message, int columnWidth)
{
    MessageWindow *window = &g_messageBoxes[box];
    const MessageWindow kept = *window;
    ResetMessageBox((char)box, 1);
    if (OpenMessageBox((signed char)box, table, (short)message) < 0) {
        return;
    }
    window->x = kept.x;
    window->y = kept.y;
    window->columns = (uint8_t)(kept.columns * columnWidth / (g_englishVersion ? 2 : 12));
    window->rows = kept.rows;
    window->rubyExtraRows = kept.rubyExtraRows;
    window->layer = kept.layer;
    window->baseColor = kept.baseColor;
    window->color = kept.color;
    window->prevColor = kept.prevColor;
    window->boxPos = kept.boxPos;
    window->boxSize = kept.boxSize;
    window->framePos = kept.framePos;
    window->frameSize = kept.frameSize;
    window->openPhase = kept.openPhase;
    window->openStyle = kept.openStyle;
}

int game_quit_requested(void)
{
    return g_quitRequested != 0;
}

/* Whether the player controls MegaMan. The player's controls then make the game's buttons, and the PS1 controller's
   buttons do everywhere else. A message that comes while he plays leaves them free. */
int PlayerHasControl(void)
{
    const GameplayState *gameplay = &g_gameplayState;
    return gameplay->stateData.bytes.state == 3 && gameplay->stateData.bytes.phase == 2 && gameplay->gameMode == 3 && g_eventScene.flags == 0 &&
           (g_player.controlLock & PLAYER_CONTROLS_LOCKED) == 0;
}

/* A scene runs that Start skips (TrySkipEventScene) */
int SceneCanBeSkipped(void)
{
    return g_gameplayState.gameMode == 3 && (g_eventScene.flags & EVENT_RUNNING) &&
           !(g_eventScene.flags & EVENT_NEVER_SKIP);
}

/* The gameplay screen Start or Select opened, 1 for the pause, 2 for the sub-screen and 0 for neither */
int OpenGameplayMenu(void)
{
    return g_gameplayState.stateData.bytes.state == 4 ? 1 : g_gameplayState.stateData.bytes.state == 5 ? 2 : 0;
}

/* Whether the game plays an area (states 0 to 3), not a demo, the pause, the sub-screen or a quit question */
int PlayingAnArea(void)
{
    return g_gameplayState.gameMode == 3 && g_gameplayState.stateData.bytes.state <= 3;
}
