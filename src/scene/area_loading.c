#include "event_scene_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_task_loop.h"
#include "gameplay_state.h"
#include "main_state_words.h"
#include "main_workspaces.h"
#include "message_progress.h"
#include "minimap_runtime_state.h"
#include "player_struct.h"
#include "scene_audio_listener.h"
#include "scene_dat_tables.h"
#include "scene_map_setup.h"

/* 0x800BA3C4 */
void LoadCurrentArea(int mode)
{
    Player *player = &g_player;
    if (mode >= 0) {
        ControlEntityPools(POOLS_ALL_BUT_PLAYER_WITH_LAYERS, POOLS_REMOVE);
        FreeRemovedEntities();
        HookPlacesLeftBeforeWarp(); /* warp menu */
        g_enterAreaByStage[g_gameplayState.location.bytes.stage](mode);
        if (mode != 0 || !g_eventScene.flags) {
            PLAYER_START_STATE(player, PLAYER_STATE_START);
            player->controlLock &= ~PLAYER_CONTROLS_LOCKED;
            UpdatePlayerInputState();
        }
        ResetMapMarkers();
    } else {
        g_enterAreaByStage[g_gameplayState.location.bytes.stage](mode);
        UpdateAutoNavMarker();
    }
    if (g_minimapDrawer) {
        g_minimapRuntimeState.flags.bytes.flags = 3;
        g_minimapRuntimeState.startup.word = 0;
    }
    if (g_gameplayState.gameMode == 2)
        g_minimapDrawer = 0;
    ClearHitSpheres();
}
