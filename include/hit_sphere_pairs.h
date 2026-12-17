#ifndef MML2_HIT_SPHERE_PAIRS_H
#define MML2_HIT_SPHERE_PAIRS_H
#include "hit_spheres.h"

/* Fast memory used by TestHitPair. It holds each sphere's two end points (x, y, z, radius) and the bounds around
   both. */
typedef struct PairVec {
    short x, y, z, r;
} PairVec;
#define firstStart (*(PairVec *)FAST_MEMORY(0x1F800120))
#define firstEnd (*(PairVec *)FAST_MEMORY(0x1F800128))
#define secondStart (*(PairVec *)FAST_MEMORY(0x1F800130))
#define secondEnd (*(PairVec *)FAST_MEMORY(0x1F800138))
#define firstBounds (*(PairVec *)FAST_MEMORY(0x1F800140))
#define secondBounds (*(PairVec *)FAST_MEMORY(0x1F800148))

extern uint8_t g_hitClassCollisions[];
void UpdateLockOnTargets(uint32_t sphereCount, uint32_t mask);
uint32_t TestHitPair(int *firstIndex, int *secondIndex);
#endif
