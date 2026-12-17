#include "controller.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "scalar_types.h"
#include "screen_fade_state.h"
#include "title_screen.h"
#include "units.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "main_task_switch.h"
#include "main_video_task.h"
void DrawTitleBackground();
void DrawTitleText();
void UpdateAndDrawActors();


/* 0x800AD308 */
/* Cycles through four demos. */
void WaitForInputOrStartDemo(TitleScreen *title)
{
    signed char step;
    GameplayState *state;
    step = title->stateData.bytes.phase;
    state = &g_gameplayState;
    switch (step) {
        case 0:
            if (g_screenFadeDirection != 0) {
                return;
            }
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED) {
                return;
            }
            StartScreenFade(FADE_CLEAR, 0);
            title->fade = 0;
            title->stateData.bytes.phase++;
        case 1:
            title->fade += 2;
            if (title->fade > 128) {
                title->fade = 128;
                title->timer = (3 - g_ticksPerFrame) * 256;
                title->stateData.bytes.phase++;
            }
            DrawTitleBackground(title);
            DrawTitleText(title);
            break;
        case 2:
            DrawTitleBackground(title);
            DrawTitleText(title);
            title->timer--;
            if (title->timer == 0) {
                StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
                title->demoToggle = (title->demoToggle + 1) & 3;
                switch (title->demoToggle) {
                    case 0:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 0;
                        state->location.bytes.stage = 2;
                        state->location.bytes.area = 0;
                        state->storyProgress = 0;
                        state->sceneCommandCounter = 0;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 4;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 1:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 2;
                        state->location.bytes.stage = 0x50;
                        state->location.bytes.area = 0;
                        state->storyProgress = 13;
                        state->sceneCommandCounter = 13;
                        state->region = 5;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 2:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 3;
                        state->location.bytes.stage = 0x22;
                        state->location.bytes.area = 0;
                        state->storyProgress = 8;
                        state->sceneCommandCounter = 8;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                    case 3:
                        state->loadingSavedGame = 0;
                        state->startingLoadout = 4;
                        state->location.bytes.stage = 0x51;
                        state->location.bytes.area = 1;
                        state->storyProgress = 3;
                        state->sceneCommandCounter = 3;
                        state->region = 0;
                        state->savedPlayerBodyKind = 0;
                        state->difficulty = 1;
                        g_mainFlowStateAndPhase = 3;
                        RestartCurrentTask(MainFlowTaskLoop);
                        return;
                }
                return;
            }
            break;
    }
    if (g_controller0Pressed & (PAD_START | CONFIRM_BUTTON)) {
        ScreenFadeState *fade;
        PlaySound(SOUND_MENU_CONFIRM);
        fade = &g_screenFadeState;
        if (fade->direction <= 0 && *(uint16_t *)&fade->overlay != 0) {
            title->stateData.stateAndPhase = 2;
        } else {
            title->stateData.stateAndPhase = 0x102;
        }
        title->unusedExitWord = 0;
    }
    UpdateAndDrawActors();
}
