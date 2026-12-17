#include "kimotoma_truck_effects.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "machine_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F5B94 */
void KimotomaTruck_SpawnDustAtSpot(Model *truck, int spotIndex, int unused)
{
    LongVector rotatedSpot;
    Unit *puff;
    EffectSpawnSpot *spot = &g_kimotomaTruckEffectSpots[spotIndex];
    rotatedSpot = RotateVectorYXZ(&truck->rotation, spot->x << 4, spot->y << 4, spot->z << 4);
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 3;
        puff->variant = 0x17;
        puff->spawnFlags |= 2;
        puff->position.x = (short)(rotatedSpot.x >> 16) + truck->position.components.x.parts.units;
        puff->position.y = (short)(rotatedSpot.y >> 16) + truck->position.components.y.parts.units;
        puff->position.z = (short)(rotatedSpot.z >> 16) + truck->position.components.z.parts.units;
        puff->spawn.values.spawnValue = truck->rotation.heading + ANGLE_180;
    }
}
