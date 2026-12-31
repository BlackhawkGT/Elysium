#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800F5150 */
void BalKacche_SpawnMothSporeCloudGroup(Actor *self)
{
    Model *sporeCloud;
    signed char i;
    for (i = 0; i < 2; i++) {
        sporeCloud = CreateStageModel();
        if (sporeCloud != 0) {
            sporeCloud->flags = 1;
            sporeCloud->type = 0x4c;
            sporeCloud->spawnFlags |= 2;
            sporeCloud->variant = 0;
            sporeCloud->position.components.x.value = self->position.components.x.value;
            sporeCloud->position.components.y.value = self->position.components.y.value;
            sporeCloud->position.components.z.value = self->position.components.z.value;
            sporeCloud->rotation.heading = self->rotation.heading;
            if (i == 0)
                MoveEntityLocal((struct EntityBody *)sporeCloud, 640, 0, 0);
            else
                MoveEntityLocal((struct EntityBody *)sporeCloud, -640, 0, 0);
        }
    }
}

/* 0x800F4414 */
int IsInFacingArc(EntityBody *entity, EntityPosition *target, int halfAngle)
{
    int relativeHeading;
    int reversedHeading;
    relativeHeading = GetHeadingTo(&entity->position.coordinates, target);
    reversedHeading = (uint16_t)entity->rotation.heading - ANGLE_180;
    relativeHeading = halfAngle + (relativeHeading - reversedHeading);
    if ((relativeHeading & ANGLE_MASK) <= (short)halfAngle * 2)
        return 1;
    return 0;
}
