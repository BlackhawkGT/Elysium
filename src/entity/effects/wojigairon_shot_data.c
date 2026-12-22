#include "state_tables.h"

void WojigaironShot_InitFlying(SceneObject *self);
void WojigaironShot_FlyWithTrail(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void WojigaironShot_InitImpactTrail(SceneObject *self);
void WojigaironShot_DrawImpactTrailUntilDone(SceneObject *self);

/* 0x80100EF8 in DAT/ST27T.BIN */
SceneObjectFunc g_wojigaironShotFlyingStates[] = {
    WojigaironShot_InitFlying,
    WojigaironShot_FlyWithTrail,
    HomingSparkBall_Remove,
};

/* 0x80100F04 in DAT/ST27T.BIN */
SceneObjectFunc g_wojigaironShotImpactTrailStates[] = {
    WojigaironShot_InitImpactTrail,
    WojigaironShot_DrawImpactTrailUntilDone,
    HomingSparkBall_Remove,
};

void WojigaironShot_RunFlyingStates(SceneObject *self);
void WojigaironShot_RunImpactTrailStates(SceneObject *self);

/* 0x800F2654 in DAT/ST45T.BIN */
SceneObjectFunc g_wojigaironShotVariants[] = {
    WojigaironShot_RunFlyingStates,
    WojigaironShot_RunImpactTrailStates,
};
