#include "ps1_libgpu.h"
#include "gameplay_menu_overlay.h"
#include "message_ids.h"
#include "angles.h"
#include "audio_functions.h"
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
#include "message_data.h"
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
#include "sub_screen_state.h"
#include "units.h"
#include "world_units.h"
#include "game_player_status.h"
#include "main_resource_state.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "main_video_task.h"
#include "message_flags.h"

/* 0x800AFD24 */
void GameplayStateQuitRace(GameplayState *gameplay)
{
    int messageBoxStatus;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
                } else {
                    StoreImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
                }
                MoveImage2(&g_raceVramMoveRect, 320, 0);
                ResetAllMessageBoxes(1);
                DrawPausedScreenBackdrop(0);
                FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
                gameplay->stateData.bytes.phase = 1;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
            }
            return;
        case 1:
            DrawPausedScreenBackdrop(0);
            OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_QUIT_RACE_ASK);
            gameplay->stateData.bytes.phase = 2;
            return;
        case 2:
            DrawPausedScreenBackdrop(0);
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1)
                    gameplay->stateData.bytes.phase = 3;
                else
                    gameplay->stateData.bytes.phase = 5;
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            gameplay->stateData.bytes.phase = 4;
            return;
        case 4:
            DrawPausedScreenBackdrop(0);
            if (g_screenFadeDirection != 0) {
                return;
            }
            BeginQuitRaceTransition();
        case 5:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
            } else {
                LoadImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
            }
            if (gameplay->stateData.bytes.phase == 4) {
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 8;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 2;
            }
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
    }
}

/* 0x800AF1E8 */
void GameplayStateMenuOverlay(GameplayState *gameplay)
{
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer0);
                } else {
                    StoreImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer1);
                }
                MoveImage2(&g_frameBufferRect, 320, 0);
                ResetAllMessageBoxes(1);
                DrawPausedScreenBackdrop(1);
                OpenMessageBox(4, g_systemMessages, MESSAGE_SYSTEM_PAUSE);
                FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
                gameplay->stateData.bytes.phase = 2;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
            }
            return;
        case 1:
            OpenMessageBox(4, g_systemMessages, MESSAGE_SYSTEM_PAUSE);
            gameplay->stateData.bytes.phase = 2;
        case 2:
            DrawPausedScreenBackdrop(1);
#if !MML2_REGION_JP
            /* Shows a warning while no controller is connected. */
            if (GetMessageBoxStatus(3) == 0) {
                if (g_controller0.type == 0xff) {
                    OpenMessageBox(3, g_systemMessages, MESSAGE_SYSTEM_NO_CONTROLLER);
                } else {
                    ResetMessageBox(3, 1);
                }
            } else if (g_controller0.type != 0xff) {
                ResetMessageBox(3, 1);
            }
#endif
            if ((g_controller0.pressed & PAD_START) != 0) {
                ResetMessageBox(0, 0);
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            if ((g_controller0.pressed & PAD_SELECT) != 0) {
                ResetMessageBox(4, 1);
                OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_CONTINUE_OR_QUIT);
                gameplay->stateData.bytes.phase = 5;
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            if (GetMessageBoxStatus(0) == 0) {
                gameplay->stateData.bytes.phase = 4;
                return;
            }
            break;
        case 4:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer0);
            } else {
                LoadImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer1);
            }
            ResetPlayerInputMotionFlags();
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 2;
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
            return;
        case 5:
            DrawPausedScreenBackdrop(0);
            if ((g_controller0.pressed & PAD_START) != 0) {
                ResetAllMessageBoxes(0);
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            if (GetMessageBoxStatus(0) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1) {
                    g_controller0.held |= (PAD_SELECT | PAD_START);
                    gameplay->reset.halves.softResetHoldTime = 121;
                    return;
                }
                gameplay->stateData.bytes.phase = 1;
            }
            break;
    }
}
