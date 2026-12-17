#include "unit_spatial_views.h"
#include "struct_copies.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800F3B4C */
void RushMammoo_SpawnSmokePuffRing(Actor *self, short count)
{
    Unit *dust;
    uint32_t random;
    int height;
    while (count-- != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            random = g_randomSeed;
            random = g_randomSeed = (random * 2 + (random >> 31) + 1) ^ RANDOM_SEED_XOR;
            UNIT_SPATIAL_DATA(dust)->motion.position = MakeHeadingVectorXZ(random & 0xfff, 640);
            dust->position.x += self->position.components.x.parts.units;
            height = (uint16_t)self->position.components.y.parts.units - 32;
            dust->position.y = height - ((g_randomSeed >> 12) & 0xff);
            dust->position.z += self->position.components.z.parts.units;
            dust->spawn.values.spawnValue = ((g_randomSeed >> 20) & 0x7f) + 0x100;
        }
    }
}
