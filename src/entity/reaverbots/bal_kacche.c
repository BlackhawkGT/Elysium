#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "koni.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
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

/* 0x800F2798 */
void Koni_DropInAndWander(Actor *self)
{
    int range;
    int distanceXZ;
    EntityPosition home = {0}; /* original stack */
    signed char wanderHeading;
    KoniData *data = (KoniData *)&self->data;
    switch (self->phase) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            if (2816 < self->velocity.y) {
                self->velocity.y = 2816;
            }
            Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_LANDED) != 0) {
                data->status &= ~KONI_FALLING;
                self->animation = 1;
                g_randomSeed = (((g_randomSeed * 2 + (g_randomSeed >> 31)) + 1) ^ RANDOM_SEED_XOR);
                /* Only the low byte of the heading is kept, and it is always 0. */
                self->spawn.settings.spawnSetting2 = g_koniWanderHeadings[g_randomSeed & 7];
                g_randomSeed = (((g_randomSeed * 2 + (g_randomSeed >> 31)) + 1) ^ RANDOM_SEED_XOR);
                self->spawn.settings.spawnSetting3 = g_koniWanderRanges[g_randomSeed & 7];
                self->phase++;
            }
            break;
        case 1:
            wanderHeading = self->spawn.settings.spawnSetting2;
            TurnEntityToward((struct EntityBody *)self, wanderHeading << 4, 32);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -614);
            home.x.parts.units = data->homeZData.extra.targetHeading;
            home.z.parts.units = data->homeZData.extra.timer;
            home.y.parts.units = self->position.components.y.parts.units;
            range = self->spawn.settings.spawnSetting3 * 16;
            distanceXZ = GetDistanceXZ(&home, &self->position.coordinates);
            if (distanceXZ > range) {
                self->step = 0;
                self->phase = 0;
                self->animation = 0;
            }
            range = Koni_MoveWithCollision(self);
            if ((data->wallHits & KONI_HIT_WALL) != 0) {
                ReflectAnglesOnCollision(&self->rotation, range);
                return;
            }
            break;
    }
}

/* 0x800FB3C8 */
int16_t g_koniWanderHeadings[8] = {
    0, 512, 1024, 1536, 2048, 2560, 3072, 3584,
};
