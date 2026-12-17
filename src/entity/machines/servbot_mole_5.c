#include "machine_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800F6494 */
void SpawnAnimatedSpriteAtRandomGroundSpot(Actor *self)
{
    Unit *dust;
    uint32_t random;
    NEXT_RANDOM2();
    g_workPoint.parts = MakeHeadingVectorXZ(g_randomSeed & 0xfff, 16);
    dust = CreateCommonUnit();
    if (dust != 0) {
        dust->flags = 1;
        dust->type = 0;
        dust->spawnFlags |= 5;
        dust->variant = 7;
        dust->position.x = (uint32_t)(self->position.components.x.parts.units + g_workPoint.parts.x) << g_mapScaleShift;
        dust->position.y = GetEntityFloorHeight((EntityBody *)self);
        dust->position.z = (uint32_t)(self->position.components.z.parts.units + g_workPoint.parts.z) << g_mapScaleShift;
        random = NEXT_RANDOM2();
        dust->spawn.values.spawnValue = (random & 0xf) + 64;
    }
}
