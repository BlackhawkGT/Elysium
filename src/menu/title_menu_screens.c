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
#include "demo_menu.h"
#include "game_records.h"
#include "gameplay_state.h"
#include "main_flow_boot.h"
#include "main_video.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "main_task_switch.h"
#include "main_video_task.h"
void DrawDifficultyMenu();
void DrawTitleBackground();
void UpdateAndDrawActors();
void UpdateDifficultyMenu();


/* 0x800AD984 */
void RunDifficultyMenuScreen(TitleScreen *screen)
{
    GameplayState *state = &g_gameplayState;
    const uint32_t confirmButtons = g_englishVersion ? PAD_CROSS | PAD_START : PAD_CIRCLE | PAD_START;
    const uint32_t cancelButton = g_englishVersion ? PAD_TRIANGLE : PAD_CROSS;
    uint32_t input = g_controller0.pressed;
    switch (screen->stateData.bytes.phase) {
        case 0:
            screen->difficultyCursor = 0;
            ++screen->stateData.bytes.phase;
        case 1:
            if (input & (confirmButtons | cancelButton)) {
                if (input & confirmButtons)
                    ++screen->stateData.bytes.phase;
                else {
                    screen->stateData.stateAndPhase = 0x202;
                    screen->unusedExitWord = 0;
                    PlaySound(SOUND_MENU_CANCEL);
                }
            } else
                UpdateDifficultyMenu(screen);
            DrawTitleBackground(screen);
            DrawDifficultyMenu(screen);
            break;
        case 2:
            DrawTitleBackground(screen);
            DrawDifficultyMenu(screen);
            PlaySound(SOUND_MENU_CONFIRM);
            state->loadingSavedGame = 0;
            state->startingLoadout = 0;
            state->location.bytes.stage = 0x39;
            state->location.bytes.area = 0;
            state->storyProgress = 0;
            state->sceneCommandCounter = 0;
            state->region = 0;
            state->savedPlayerBodyKind = 0;
            state->difficulty = screen->difficultyCursor + (screen->difficultyCursor >= 2);
            g_screenFadeDirection = 0;
            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
            g_mainFlowStateAndPhase = 4;
            RestartCurrentTask(MainFlowTaskLoop);
            break;
    }
    UpdateAndDrawActors();
}

/* 0x800ADBE0 */
void ShowBackgroundScreen(TitleScreen *screen)
{
    GameplayState *state = &g_gameplayState;
    switch (screen->stateData.bytes.phase) {
        case 0:
            if (!g_screenFadeDirection)
                ++screen->stateData.bytes.phase;
            break;
        case 1:
            if (g_drawBufferIndex) {
                g_savedActorTypes = g_actorTypes;
                g_menuSavedDrawClearBackground = g_drawClearBackground;
                g_drawClearBackground = 1;
                SetScreenMode(0);
                ResetBackgroundScreenState();
                ++screen->stateData.bytes.phase;
            }
            break;
        case 2:
            screen->stateData.bytes.phase += RunBackgroundScreen();
            break;
        case 3:
            state->loadingSavedGame = 1;
            state->startingLoadout = 0;
            g_mainFlowStateAndPhase = 4;
            RestartCurrentTask(MainFlowTaskLoop);
            break;
        case 4:
            if (g_drawBufferIndex) {
                g_actorTypes = g_savedActorTypes;
                g_drawClearBackground = g_menuSavedDrawClearBackground;
                SetDrawBuffersClear();
                SetScreenMode(2);
                screen->stateData.stateAndPhase = 2;
                screen->unusedExitWord = 0;
            }
    }
}

/* 0x800ADD3C */
void OpenOptionsScreen(TitleScreen *screen)
{
    switch (screen->stateData.bytes.phase) {
        case 0:
            if (!g_screenFadeDirection)
                ++screen->stateData.bytes.phase;
            break;
        case 1:
            if (g_drawBufferIndex) {
                g_savedActorTypes = g_actorTypes;
                g_menuSavedDrawClearBackground = g_drawClearBackground;
                g_drawClearBackground = 1;
                SetScreenMode(0);
                OpenSubScreen();
                StartOnOptionsPage();
                ++screen->stateData.bytes.phase;
            }
            break;
        case 2:
            if (UpdateSubScreen())
                ++screen->stateData.bytes.phase;
            break;
        case 3:
            if (g_drawBufferIndex) {
                g_actorTypes = g_savedActorTypes;
                g_drawClearBackground = g_menuSavedDrawClearBackground;
                SetDrawBuffersClear();
                SetScreenMode(2);
                screen->stateData.stateAndPhase = 2;
                screen->unusedExitWord = 0;
            }
    }
}
