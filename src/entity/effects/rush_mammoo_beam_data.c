#include "collision_shape.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "rush_mammoo_beam_motion.h"
#include "state_tables.h"

void RushMammooBeam_Icefield_InitShot(SceneObject *self);
void RushMammooBeam_Icefield_RunShotStep(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void RushMammooBeam_Icefield_InitBlastWave(SceneObject *self);
void RushMammooBeam_Icefield_ExpandBlastWave(SceneObject *self);
void RushMammooBeam_Icefield_GrowShotIn(SceneObject *self);
void RushMammooBeam_SpawnExplosionsAndWait(SceneObject *self);

/* 0x800FCE08 in DAT/ST1D01T.BIN */
SceneObjectFunc g_rushMammooBeamShotStates[] = {
    RushMammooBeam_Icefield_InitShot,
    RushMammooBeam_Icefield_RunShotStep,
    HomingSparkBall_Remove,
};

/* 0x800FCE14 in DAT/ST1D01T.BIN */
SceneObjectFunc g_rushMammooBeamBlastWaveStates[] = {
    RushMammooBeam_Icefield_InitBlastWave,
    RushMammooBeam_Icefield_ExpandBlastWave,
    HomingSparkBall_Remove,
};

/* 0x800FCE28 in DAT/ST1D01T.BIN */
SceneObjectFunc g_rushMammooBeamSteps[] = {
    RushMammooBeam_Icefield_GrowShotIn,
    RushMammooBeam_TurnTowardPlayer,
    RushMammooBeam_SpawnExplosionsAndWait,
};

/* 0x800FCE20 in DAT/ST1D01T.BIN */
SceneObjectFunc *g_stageObjectKindStates[2] = {
    g_rushMammooBeamShotStates,
    g_rushMammooBeamBlastWaveStates,
};

/* 0x800FCE34 */
CollisionShape g_rushMammooBeamCollisionShape = { -64, 64, -64, 64, -64, 64 };
