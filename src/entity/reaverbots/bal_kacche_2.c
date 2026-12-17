#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "koni.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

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
