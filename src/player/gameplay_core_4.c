#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_flow_functions.h"
#include "main_flow_word_view.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"
#include "gameplay_soft_reset.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "main_controller_poll.h"


/* 0x800B006C */
void GameplayStateDefeated(GameplayState *gameplay)
{
    int result;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            ResetAllMessageBoxes(1);
            gameplay->stateData.bytes.phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                result = IsGameFlagSet(FLAG_IN_DIGGER_TEST);
                if (result != 0) {
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    gameplay->stateData.bytes.phase++;
                } else {
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                }
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL, 182, 0);
                gameplay->stateData.bytes.phase++;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                StopAllSound();
                MAIN_FLOW_WORD_DATA(&g_mainFlowState)->words.stateAndPhase = 5;
                g_mainFlowState.gameOverFromEvent = 0;
                RestartCurrentTask(MainFlowTaskLoop);
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                SetupReturnFromDiggerTest();
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            break;
        default:
            return;
    }
    ResetPlayerInputMotionFlags();
    UpdateGameplayFrame();
    BuildGameplayRenderList();
}

/* 0x800B0804 */
void UpdateGameplayTaskControl(void)
{
    int isGameFlagSet;
    if (g_gameplayState.stateData.bytes.state >= 3 && g_gameplayState.stateData.bytes.state <= 7) {
        isGameFlagSet = IsGameFlagSet(FLAG_PAUSE_AND_RESET_DISABLED);
        if (isGameFlagSet == 0) {
            if ((g_controller0.held & (PAD_SELECT | PAD_START)) == (PAD_SELECT | PAD_START)) {
                g_gameplayState.reset.halves.softResetHoldTime += (short)g_ticksPerFrame;
                if (g_gameplayState.reset.halves.softResetHoldTime > 120 && g_screenFadeDirection == 0) {
                    g_ticksPerFrame = 2;
                    StopAllSound();
                    /* Cancels the disc requests before returning to the title. */
                    g_discRequestFlags &= ~(DISC_SEEKING | DISC_DRIVE_BUSY);
                    SetPendingDiscFileSeek(-1);
                    PauseDisc();
                    ClearDiscRequestQueue();
                    ResetAllMessageBoxes(1);
                    SetControllerRepeatRates(15, 1);
                    StartScreenFade(FADE_SPINNING_WIPE, 0);
                    g_mainFlowStateAll = 2;
                    RestartCurrentTask(MainFlowTaskLoop);
                    return;
                }
            } else {
                g_gameplayState.reset.halves.softResetHoldTime = 0;
            }
        }
    }
}
