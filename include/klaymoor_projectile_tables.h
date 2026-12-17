#ifndef MML2_KLAYMOOR_PROJECTILE_TABLES_H
#define MML2_KLAYMOOR_PROJECTILE_TABLES_H

#include "collision_shape.h"
#include "entity.h"

typedef struct KlaymoorWaveData {
    int16_t phase;
    uint8_t unused[6];
    ShortVector points[10];
    uint8_t spare[4];
} KlaymoorWaveData;

#define KLAYMOOR_WAVE_DATA(e) ((KlaymoorWaveData *)&(e)->matrix)

extern void (*g_klaymoorProjectileChildSteps[])(SceneObject *);
extern void (*g_klaymoorProjectileSteps[])(SceneObject *);
extern CollisionShape g_klaymoorProjectileCollisionShape;
extern int16_t g_klaymoorProjectileLaunchPoints[28];
extern int16_t g_klaymoorProjectileSpeeds[8];
extern int16_t g_klaymoorProjectileTurnRates[8];

void KlaymoorProjectile_QueueSpinningQuad(SceneObject *self);

#endif
