#include "entity_variant_dispatch.h"
#include "state_tables.h"
#include "effect_functions.h"
#include "game_globals.h"
#include "collision_shape.h"

void WojigaironShot_RunFlyingStates(SceneObject *self);
void WojigaironShot_RunImpactTrailStates(SceneObject *self);

/* 0x800F2654 in DAT/ST45T.BIN */
SceneObjectFunc g_wojigaironShotVariants[] = {
    WojigaironShot_RunFlyingStates,
    WojigaironShot_RunImpactTrailStates,
};

void DrillBonLaunchedArm_SaulKadaRuins_ChasePlayer(SceneObject *self);
void DrillBonLaunchedArm_SaulKadaRuins_RunLiftedStep(SceneObject *self);
void DrillBonLaunchedArm_SaulKadaRuins_SpawnEffectAndEnd(SceneObject *self);
void DrillBonLaunchedArm_SaulKadaRuins_HeldByPlayer(SceneObject *self);
void DrillBonLaunchedArm_SaulKadaRuins_MoveUntilBlocked(SceneObject *self);
void DrillBonLaunchedArm_ChasePlayer(SceneObject *self);
void DrillBonLaunchedArm_Explode(SceneObject *self);
void DrillBonLaunchedArm_SaulKadaRuins_RunStates(SceneObject *self);
void UpdateDrillBonChasingBomb_Variant1(SceneObject *self);
void UpdateDrillBonChasingBomb_Variant2(SceneObject *self);

/* 0x80106F20 */
SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsVariants[] = {
    DrillBonLaunchedArm_SaulKadaRuins_RunStates,
    UpdateDrillBonChasingBomb_Variant1,
    UpdateDrillBonChasingBomb_Variant2,
};

/* 0x80106F38 */
SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsSteps[] = {
    DrillBonLaunchedArm_SaulKadaRuins_ChasePlayer,
    DrillBonLaunchedArm_SaulKadaRuins_RunLiftedStep,
    DrillBonLaunchedArm_SaulKadaRuins_SpawnEffectAndEnd,
};

/* 0x80106F44 */
SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsLiftedSteps[] = {
    DrillBonLaunchedArm_SaulKadaRuins_HeldByPlayer,
    DrillBonLaunchedArm_SaulKadaRuins_MoveUntilBlocked,
};

/* 0x80106F58 */
SceneObjectFunc g_drillBonLaunchedArmVariant1Steps[] = {
    DrillBonLaunchedArm_ChasePlayer,
    DrillBonLaunchedArm_Explode,
};

void DrillBonLaunchedArm_SaulKadaRuins_Init(SceneObject *self);
void DrillBonLaunchedArm_TakeHitsWhileLiftable(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);
void DrillBonLaunchedArm_Variant1_Init(SceneObject *self);
void DrillBonLaunchedArm_TakeHits(SceneObject *self);

/* 0x80106F2C */
SceneObjectFunc g_drillBonLaunchedArmSaulKadaRuinsStates[] = {
    DrillBonLaunchedArm_SaulKadaRuins_Init,
    DrillBonLaunchedArm_TakeHitsWhileLiftable,
    HomingSparkBall_Remove,
};

/* 0x80106F4C */
SceneObjectFunc g_drillBonLaunchedArmVariant1States[] = {
    DrillBonLaunchedArm_Variant1_Init,
    DrillBonLaunchedArm_TakeHits,
    HomingSparkBall_Remove,
};

/* 0x80106F08 */
CollisionShape g_drillBonLaunchedArmCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x80106F14 */
CollisionCylinder g_drillBonLaunchedArmExtraCollisionShapes[1] = {
    { 0, 0, 0, 200, -200, 200 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_drill_bon_chasing_bomb_saul_kada_ruins_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_wojigaironShotVariants, sizeof(g_wojigaironShotVariants)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmCollisionShape, sizeof(g_drillBonLaunchedArmCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmExtraCollisionShapes, sizeof(g_drillBonLaunchedArmExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmSaulKadaRuinsLiftedSteps, sizeof(g_drillBonLaunchedArmSaulKadaRuinsLiftedSteps)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmSaulKadaRuinsStates, sizeof(g_drillBonLaunchedArmSaulKadaRuinsStates)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmSaulKadaRuinsSteps, sizeof(g_drillBonLaunchedArmSaulKadaRuinsSteps)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmSaulKadaRuinsVariants, sizeof(g_drillBonLaunchedArmSaulKadaRuinsVariants)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmVariant1States, sizeof(g_drillBonLaunchedArmVariant1States)},
    {"DAT/ST28T.BIN", (void *)&g_drillBonLaunchedArmVariant1Steps, sizeof(g_drillBonLaunchedArmVariant1Steps)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironShotVariants, sizeof(g_wojigaironShotVariants)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironShotVariants, sizeof(g_wojigaironShotVariants)},
    {"DAT/ST34T.BIN", (void *)&g_wojigaironShotVariants, sizeof(g_wojigaironShotVariants)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironShotVariants, sizeof(g_wojigaironShotVariants)},
    {0},
};
