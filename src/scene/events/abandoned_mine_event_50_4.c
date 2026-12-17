#include "angles.h"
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
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FD988 */
void AbandonedMineEvent50_TurnPlayerAndHead(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    int turning;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 1) {
                scene->actorTimeData.data.abandonedMine.bodyHeading = 2744;
                scene->actorTimeData.data.abandonedMine.lookHeading = 2384;
                scene->actorTimeData.data.abandonedMine.speed = 64;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 4) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            turning = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 64);
            if (turning == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
