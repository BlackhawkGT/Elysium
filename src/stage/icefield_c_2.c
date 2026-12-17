#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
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
#include "map_piece.h"
#include "player.h"
#include "quailbon.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "audio_listener.h"
#include "icefield_c_area_spawns.h"
#include "kimotoma_e_stage_flags.h"

static inline int IcefieldMammoosStillAlive(StageEventState *event)
{
    short i;
    short alive = 0;
    for (i = 0; i < 3; i++) {
        if (*(signed char *)event->entities[i].bytes != 0) {
            alive = 1;
            break;
        }
    }
    return alive;
}

/* 0x800E7798 */
void UpdateIcefieldC_Area0(StageEventState *event)
{
    CellArea zones[2] = { { -10, 4, 4, 5 }, { 6, 10, 2, 1 } };
    switch (event->step) {
        case 0:
            SpawnStageEntities(g_icefieldCSnowstormOverlay, 1);
            SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
            SpawnStageEntities(g_icefieldCArea0MessageTrigger, 1);
            event->step++;
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) != 0) {
                SpawnStageEntities(g_icefieldCLateHorokkoSpawners, 6);
            } else {
                SpawnStageEntities(g_icefieldCHorokkoSpawners, 6);
                SpawnStageEntities(g_icefieldCArea0MammooSpawner, 1);
            }
        case 1:
            if (IsInCellArea(g_playerPos, &zones[0]) == 0 && IsInCellArea(g_playerPos, &zones[1]) == 0) {
                return;
            }
            SpawnStageEntities(g_icefieldCMammoos, 3);
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) == 0) {
                SpawnStageEntities(g_icefieldCArea0FlickeringBarrier, 1);
            }
            event->step++;
            break;
        case 2:
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) == 0) {
                if (IcefieldMammoosStillAlive(event) != 0) {
                    return;
                }
                event->entities[15].body->state = 2;
                event->step = 0xff;
            } else {
                event->step = 0xff;
            }
            break;
    }
}
