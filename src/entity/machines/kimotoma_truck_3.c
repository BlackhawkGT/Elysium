#include "entity.h"
#include "game_functions.h"
#include "kimotoma_truck_effects.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F5AC4 */
void KimotomaTruck_SpawnAnimatedSpriteAtSpot(Model *self, int spotIndex, uint16_t heading)
{
    LongVector rotatedSpot;
    Unit *puff;
    EffectSpawnSpot *spot;
    spot = &g_kimotomaTruckEffectSpots[spotIndex];
    rotatedSpot = RotateVectorYXZ(&self->rotation, spot->x << 4, spot->y << 4, spot->z << 4);
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->type = 0;
        puff->variant = 3;
        puff->spawnFlags |= 2;
        puff->position.x = (short)(rotatedSpot.x >> 16) + self->position.components.x.parts.units;
        puff->position.y = (short)(rotatedSpot.y >> 16) + self->position.components.y.parts.units;
        puff->position.z = (short)(rotatedSpot.z >> 16) + self->position.components.z.parts.units;
        puff->spawn.values.spawnValue = heading;
    }
}

EffectSpawnSpot g_kimotomaTruckEffectSpots[4] = {
    { -100, -16, -220, 0 },
    { 100, -16, -220, 0 },
    { -100, -16, 200, 0 },
    { 100, -16, 200, 0 },
};
