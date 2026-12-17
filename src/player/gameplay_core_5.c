#include "ps1_libgpu.h"
#include "angles.h"
#include "camera.h"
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
#include "main_controllers.h"
#include "main_flow_functions.h"
#include "main_video.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_window.h"
#include "player.h"
#include "player_functions.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_state.h"
#include "units.h"
#include "world_units.h"
#include "main_resource_state.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "main_video_task.h"

/* 0x800AF6F8 */
void GameplayStateSubScreen(GameplayState *gameplay)
{
    uint8_t *stash;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                MoveImage2(&g_subScreenVramMoveRect, 0, 256);
                SetPrimPacketBank(1);
                gameplay->stateData.bytes.phase++;
            }
            break;
        case 1:
            g_subScreenSavedActorTypes = g_actorTypes;
            g_subScreenSavedClearBackground = g_drawClearBackground;
            g_drawClearBackground = 1;
            SetDrawBuffersClear();
            stash = (g_mapBufferIndex ? g_mapFileBuffer0 : g_mapFileBuffer1);
            StoreImage2(g_subScreenSavedVramRect, (unsigned long *)stash);
            StoreImage2(g_subScreenSavedVramStripRect, (unsigned long *)(stash + 0x18000));
            stash += 0x22000;
            StopMessageVoices();
            CopyWords(g_messageBoxes, stash,
                      (unsigned)(sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT / sizeof(uint32_t)));
            g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
            g_pausedMessageFlags = g_messageGlobalFlags;
            g_messageGlobalFlags = 0;
            g_waitingMessageBoxes = 0;
            CopyWords(&g_cameraState, stash + sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT,
                      (unsigned)(sizeof(Camera) / sizeof(uint32_t)));
            ResetAllMessageBoxes(1);
            ResetBothControllersTapsAndRepeats();
            OpenSubScreen();
            FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
            gameplay->stateData.bytes.phase++;
            break;
        case 2:
            if (UpdateSubScreen() != 0) {
                gameplay->stateData.bytes.phase++;
            }
            DrawEffectPackets();
            break;
        case 3:
            g_actorTypes = g_subScreenSavedActorTypes;
            g_drawClearBackground = g_subScreenSavedClearBackground;
            SetDrawBuffersClear();
            SetPrimPacketBank(0);
            gameplay->stateData.bytes.phase++;
            break;
        case 4:
            stash = (g_mapBufferIndex ? g_mapFileBuffer0 : g_mapFileBuffer1);
            LoadImage(g_subScreenSavedVramRect, (unsigned long *)stash);
            LoadImage(g_subScreenSavedVramStripRect, (unsigned long *)(stash + 0x18000));
            stash += 0x22000;
            CopyWords(stash, g_messageBoxes,
                      (unsigned)(sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT / sizeof(uint32_t)));
            MessageBoxesJumped(); /* native UI */
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            stash += sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT;
            CopyWords(stash, &g_cameraState, (unsigned)(sizeof(Camera) / sizeof(uint32_t)));
            FICameraCut(); /* frame interpolation */
            DrawSync(0);
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 1;
            break;
    }
    AdvanceGameplayTimers();
}
