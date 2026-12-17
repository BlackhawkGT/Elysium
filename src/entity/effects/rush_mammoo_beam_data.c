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
void BlitzkriegMissile_Init(SceneObject *self);
void BlitzkriegMissile_ExplodeAndRemove(SceneObject *self);
void BlitzkriegMissile_InitWithLinkedModel(SceneObject *self);
void BlitzkriegMissile_RemoveWithModel(SceneObject *self);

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

/* 0x80101470 in DAT/ST3C01T.BIN */
SceneObjectFunc g_blitzkriegMissileStates[] = {
    BlitzkriegMissile_Init,
    BlitzkriegMissile_UpdateAndCheckWalls,
    BlitzkriegMissile_ExplodeAndRemove,
};

/* 0x8010147C in DAT/ST3C01T.BIN */
SceneObjectFunc g_blitzkriegMissileLinkedModelStates[] = {
    BlitzkriegMissile_InitWithLinkedModel,
    BlitzkriegMissile_UpdateLinkedAndCheckWalls,
    BlitzkriegMissile_RemoveWithModel,
};

extern SceneObjectFunc g_rushMammooBeamShotStates[];
extern SceneObjectFunc g_rushMammooBeamBlastWaveStates[];

/* 0x800FCE20 in DAT/ST1D01T.BIN */
SceneObjectFunc *g_stageObjectKindStates[2] = {
    g_rushMammooBeamShotStates,
    g_rushMammooBeamBlastWaveStates,
};

/* 0x800FCE34 */
CollisionShape g_rushMammooBeamCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_rush_mammoo_beam_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooBeamBlastWaveStates, sizeof(g_rushMammooBeamBlastWaveStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooBeamCollisionShape, sizeof(g_rushMammooBeamCollisionShape)},
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooBeamShotStates, sizeof(g_rushMammooBeamShotStates)},
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooBeamSteps, sizeof(g_rushMammooBeamSteps)},
    {"DAT/ST1D01T.BIN", (void *)&g_stageObjectKindStates, sizeof(g_stageObjectKindStates)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooBeamBlastWaveStates, sizeof(g_rushMammooBeamBlastWaveStates)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooBeamCollisionShape, sizeof(g_rushMammooBeamCollisionShape)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooBeamShotStates, sizeof(g_rushMammooBeamShotStates)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooBeamSteps, sizeof(g_rushMammooBeamSteps)},
    {"DAT/ST1DT.BIN", (void *)&g_stageObjectKindStates, sizeof(g_stageObjectKindStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegMissileLinkedModelStates, sizeof(g_blitzkriegMissileLinkedModelStates)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegMissileStates, sizeof(g_blitzkriegMissileStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegMissileLinkedModelStates, sizeof(g_blitzkriegMissileLinkedModelStates)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegMissileStates, sizeof(g_blitzkriegMissileStates)},
    {0},
};
