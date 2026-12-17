#ifndef MML2_KIMOTOMA_TRUCK_EFFECTS_H
#define MML2_KIMOTOMA_TRUCK_EFFECTS_H

#include "entity.h"
#include "scalar_types.h"

typedef struct EffectSpawnSpot {
    int16_t x, y, z;
    int16_t unused;
} EffectSpawnSpot;

extern EffectSpawnSpot g_kimotomaTruckEffectSpots[4];
extern int16_t g_kimotomaTruckBlasts[4][4];
extern int16_t g_kimotomaTruckBlastMotions[6][4];
void KimotomaTruck_SpawnAnimatedSpriteAtSpot(Model *self, int spotIndex, uint16_t heading);

#endif
