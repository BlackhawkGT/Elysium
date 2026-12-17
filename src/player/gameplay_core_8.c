#include "ps1_libgpu.h"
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
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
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
#include "message_flags.h"

/* 0x800AF9D0 */
void GameplayStateQuitDiggerTest(GameplayState *gameplay)
{
    Player *player = &g_player;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
                } else {
                    StoreImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
                }
                MoveImage2(&g_diggerTestVramMoveRect, 320, 0);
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
            OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_QUIT_DIGGER_TEST_ASK);
            gameplay->stateData.bytes.phase = 2;
            return;
        case 2:
            DrawPausedScreenBackdrop(0);
            if (GetMessageBoxStatus(0) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1) {
                    gameplay->stateData.bytes.phase = 3;
                } else {
                    gameplay->stateData.bytes.phase = 4;
                }
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            if (g_drawBufferIndex == 0) {
                return;
            }
            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
            SetupReturnFromDiggerTest();
            SetGameFlag(FLAG_QUIT_DIGGER_TEST);
            player->controlLock |= PLAYER_CONTROLS_LOCKED;
            player->talking = 1;
            player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER_WITH_LAYERS, POOLS_REMOVE);
        case 4:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
            } else {
                LoadImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
            }
            ResetPlayerInputMotionFlags();
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 2;
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
    }
}
