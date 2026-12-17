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
#include "game_player_animation.h"
#include "mine_saul_scene_entries.h"

/* 0x800FF0F8 */
void AbandonedMineEvent54_TurnPlayerAndHead(EventScene *scene)
{
    EntityBody *player = (EntityBody *)&g_player;
    int turning;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 10) {
                RequestPlayerAnimation(3, 0, PLAYER_ANIMATION_RESTART);
                scene->actorTimeData.data.abandonedMine.bodyHeading = ANGLE_135;
                scene->actorTimeData.data.abandonedMine.lookHeading = ANGLE_135;
                scene->actorTimeData.data.abandonedMine.speed = 96;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 13) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            turning = TurnEntityToward(player, scene->actorTimeData.data.abandonedMine.bodyHeading, 96);
            if (turning == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}
