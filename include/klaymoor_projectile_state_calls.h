#ifndef MML2_KLAYMOOR_PROJECTILE_STATE_CALLS_H
#define MML2_KLAYMOOR_PROJECTILE_STATE_CALLS_H
#include "state_tables.h"
extern SceneObjectFunc g_klaymoorProjectileVariants[5];
extern SceneObjectFunc g_klaymoorProjectileHitSphereSteps[4];
void DrawKlaymoorProjectileGrid(const void *unused, EntityMatrix *grid);
#endif
