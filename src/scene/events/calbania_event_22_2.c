#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_event_effects.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"

/* 0x800FFCA0 */
void CalbaniaEvent22_ChangeMapPiecesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 2047, 0);
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            ControlEntityPools(0xfbe, POOLS_REMOVE);
            ControlEntityPools(POOLS_GROUP1_MODELS, POOLS_ENABLE_DRAW | POOLS_ENABLE_UPDATE);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (65 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (59 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (67 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (61 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (69 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}
