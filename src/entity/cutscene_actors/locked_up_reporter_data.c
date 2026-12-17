#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void LockedUpReporter_Stage03_Update(Actor *self, EventScene *scene);

/* 0x800F5DE8 */
ActorSceneFunc g_lockedUpReporterVariants[] = {
    LockedUpReporter_Stage03_Update,
};

/* 0x800F5DDC */
CollisionShape g_lockedUpReporterStage03CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5DEC */
uint8_t g_lockedUpReporterPartCycle[28] = {
    12, 12, 12, 11, 11, 11, 1, 1, 1, 11, 11, 11, 12, 12, 12, 1, 1, 1, 12, 12, 12, 11, 11, 11, 255,
/* Leftover bytes after the end marker; they differ between versions. */
#if MML2_REGION_JP
    48, 49, 48,
#else
    240, 237, 254,
#endif
};
