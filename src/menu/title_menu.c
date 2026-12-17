#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_units.h"
#include "audio_reverb.h"
#include "demo_scene.h"
#include "entity_descriptor_creation.h"
#include "game_task_loop.h"
#include "main_flow_boot.h"
#include "map_render_state.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "main_task_switch.h"
#include "main_video_task.h"
void DrawTitleBackground();
void DrawTitleMenu();
void MoveTitleMenuCursor();
int PlaySoundIfEnabled();
void UpdateAndDrawActors();


/* 0x800AD600 */
void RunTitleMenu(TitleScreen *title)
{
    GameplayState *state = &g_gameplayState;
    uint32_t input = g_controller0Pressed;
    signed char phase = (signed char)title->stateData.bytes.phase;
    switch (phase) {
        case 0:
            if (g_screenFadeDirection || (g_discRequestFlags & DISC_REQUESTS_QUEUED))
                break;
            StartScreenFade(FADE_CLEAR, 0);
            title->fade = 0;
            ++title->stateData.bytes.phase;
        case 1:
            PlaySoundIfEnabled(MUSIC_TITLE);
            ++title->stateData.bytes.phase;
        case 2:
            title->fade += 4;
            if (title->fade > 128) {
                title->fade = 128;
                ++title->stateData.bytes.phase;
            }
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            break;
        case 3:
            if (input & (g_englishVersion ? PAD_CROSS | PAD_TRIANGLE | PAD_START : PAD_CIRCLE | PAD_CROSS | PAD_START)) {
                if (input & (g_englishVersion ? PAD_CROSS | PAD_START : PAD_CIRCLE | PAD_START)) {
                    title->stateData.bytes.phase =
                        (uint8_t)title->stateData.bytes.phase + 1 + (uint8_t)title->menuCursor;
                } else {
                    title->stateData.stateAndPhase = 0x101;
                    title->unusedExitWord = 0;
                    PlaySound(SOUND_MENU_CANCEL);
                }
            } else
                MoveTitleMenuCursor(title);
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            break;
        case 4:
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            PlaySound(SOUND_MENU_CONFIRM);
            if (state->highestDifficultyCleared) {
                title->stateData.stateAndPhase = 3;
                title->unusedExitWord = 0;
                break;
            }
            state->loadingSavedGame = 0;
            state->startingLoadout = 0;
            state->location.bytes.stage = 0x39;
            state->location.bytes.area = 0;
            state->storyProgress = 0;
            state->sceneCommandCounter = 0;
            state->region = 0;
            state->savedPlayerBodyKind = 0;
            state->difficulty = 1;
            g_screenFadeDirection = 0;
            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
            g_mainFlowStateAndPhase = 4;
            RestartCurrentTask(MainFlowTaskLoop);
            break;
        case 5:
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            title->stateData.stateAndPhase = 4;
            title->unusedExitWord = 0;
            StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
            PlaySound(SOUND_MENU_CONFIRM);
            break;
        case 6:
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            state->loadingSavedGame = 0;
            state->startingLoadout = 1;
            state->location.bytes.stage = 0x4a;
            state->location.bytes.area = 0;
            state->storyProgress = 0;
            state->sceneCommandCounter = 0;
            state->region = 0;
            state->savedPlayerBodyKind = 0;
            state->difficulty = 1;
            g_screenFadeDirection = 0;
            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
            PlaySound(SOUND_MENU_CONFIRM);
            g_mainFlowStateAndPhase = 4;
            RestartCurrentTask(MainFlowTaskLoop);
            break;
        case 7:
            DrawTitleBackground(title);
            DrawTitleMenu(title);
            title->stateData.stateAndPhase = 5;
            title->unusedExitWord = 0;
            StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
            PlaySound(SOUND_MENU_CONFIRM);
            break;
    }
    UpdateAndDrawActors();
}

/* 0x800AD1C0 */
void LoadSceneDatAndSpawnEntities(TitleScreen *title)
{
    switch (title->stateData.bytes.phase) {
        case 0:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                ApplyReverbPreset(1);
                ++title->stateData.bytes.phase;
            }
            break;
        case 1:
            QueueDiscFile(0x39);
            ++title->stateData.bytes.phase;
            break;
        case 2:
            if (!g_screenFadeDirection && g_drawBufferIndex) {
                g_drawClearBackground = 1;
                SetScreenMode(2);
                SelectActorRenderBuffer();
                ResetEntityPools(1);
                SpawnAreaEntities((const Descriptor *)g_titleSceneEntities, 0);
                g_actorTypes = g_titleSceneActorTypes;
                g_mapFogLevels = g_titleSceneFogLevels;
                title->timer = 0;
                title->unusedSetupWord = 0;
                title->menuCursor = g_gameplayState.saveFilesExist;
                title->difficultyCursor = 0;
                if ((signed char)title->unusedExitWord == 0) {
                    title->stateData.stateAndPhase = 1;
                } else {
                    title->stateData.stateAndPhase = 2;
                }
                title->unusedExitWord = 0;
            }
            break;
    }
}
