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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_wojigairon_shot_3_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_wojigaironShotFlyingStates, sizeof(g_wojigaironShotFlyingStates)},
    {"DAT/ST27T.BIN", (void *)&g_wojigaironShotImpactTrailStates, sizeof(g_wojigaironShotImpactTrailStates)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironShotFlyingStates, sizeof(g_wojigaironShotFlyingStates)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironShotImpactTrailStates, sizeof(g_wojigaironShotImpactTrailStates)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironShotFlyingStates, sizeof(g_wojigaironShotFlyingStates)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironShotImpactTrailStates, sizeof(g_wojigaironShotImpactTrailStates)},
    {"DAT/ST34T.BIN", (void *)&g_wojigaironShotFlyingStates, sizeof(g_wojigaironShotFlyingStates)},
    {"DAT/ST34T.BIN", (void *)&g_wojigaironShotImpactTrailStates, sizeof(g_wojigaironShotImpactTrailStates)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironShotFlyingStates, sizeof(g_wojigaironShotFlyingStates)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironShotImpactTrailStates, sizeof(g_wojigaironShotImpactTrailStates)},
    {0},
};
