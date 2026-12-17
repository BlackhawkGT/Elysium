#ifndef MML2_COMMON_MODEL_FUNCTIONS_H
#define MML2_COMMON_MODEL_FUNCTIONS_H

#include "scalar_types.h"

struct Model;
struct PlayerStatusParticleWork;

void DrawHitSparks(struct Model *self, uint8_t *rays);

extern signed char g_swingingDoorSines[8];

typedef struct HitSparkVariant {
    uint8_t sizeRange;
    uint8_t minSize;
    uint8_t count;
    uint8_t lifetime;
    uint16_t brightness;
    int16_t leadAngle;
} HitSparkVariant;

extern HitSparkVariant g_hitSparksVariants[2];
extern void (*g_rubbleChunkSteps[2])(struct Model *);

extern void (*g_rubbleChunkStates[3])(struct Model *);
extern int16_t g_rubbleChunkCarryPositions[4][4];
extern int16_t g_rubbleChunkShadowSizes[4][2];
extern signed char g_flipUpDoorDirections[5];
void DrawPlayerStatusParticles(void *self, struct PlayerStatusParticleWork *data, int side);

#endif
