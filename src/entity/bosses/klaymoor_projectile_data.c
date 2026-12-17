#include "boss_master_tables2.h"
#include "state_tables.h"
#include "game_functions.h"
#include "scalar_types.h"

void HarinShot_Init(SceneObject *self);
void KlaymoorProjectile_RunVariant(SceneObject *self);
void PlayQuadFramesThenAdvance(SceneObject *object);
void HomingSparkBall_Remove(SceneObject *self);
void HarinShot_FallUntilImpact(SceneObject *self);
void DropToPlayerHeightAndChase(SceneObject *object);
void RiseToPlayerHeightAndChase(SceneObject *object);
void HarinShot_RunVariant(SceneObject *self);

/* 0x80101758 in DAT/ST41T.BIN */
SceneObjectFunc g_harinShotStates[] = {
    HarinShot_Init,
    HarinShot_RunVariant,
    PlayQuadFramesThenAdvance,
    HomingSparkBall_Remove,
};

/* 0x80101768 in DAT/ST41T.BIN */
SceneObjectFunc g_harinShotVariants[] = {
    HarinShot_FallUntilImpact,
    DropToPlayerHeightAndChase,
    RiseToPlayerHeightAndChase,
};

void KlaymoorProjectile_Init(SceneObject *self);
void KlaymoorProjectile_Expire(SceneObject *self);
void KlaymoorProjectile_RunStepWithElectricHitSphere(SceneObject *self);
void KlaymoorProjectile_UpdateChild(SceneObject *self);
void KlaymoorProjectile_RunStepWithSegmentHitSpheres(SceneObject *self);
void KlaymoorProjectile_RunStepWithHitSphere(SceneObject *self);
void KlaymoorProjectile_DriftRandomly(SceneObject *self);
void KlaymoorProjectile_TrackPlayer(SceneObject *self);
void KlaymoorProjectile_CountDownAndDrift(SceneObject *self);
void KlaymoorProjectile_SwimInWave(SceneObject *self);
void KlaymoorProjectile_LaunchFromParent(SceneObject *self);
void KlaymoorProjectile_SlowAndTurn(SceneObject *self);

/* 0x800FA378 in DAT/ST3501T.BIN */
SceneObjectFunc g_klaymoorProjectileStates[] = {
    KlaymoorProjectile_Init,
    KlaymoorProjectile_RunVariant,
    KlaymoorProjectile_Expire,
    HomingSparkBall_Remove,
};

/* 0x800FA388 in DAT/ST3501T.BIN */
SceneObjectFunc g_klaymoorProjectileVariants[] = {
    DoNothing,
    KlaymoorProjectile_RunStepWithElectricHitSphere,
    KlaymoorProjectile_UpdateChild,
    KlaymoorProjectile_RunStepWithSegmentHitSpheres,
    KlaymoorProjectile_RunStepWithHitSphere,
};

/* 0x800FA39C in DAT/ST3501T.BIN */
SceneObjectFunc g_klaymoorProjectileSteps[] = {
    KlaymoorProjectile_DriftRandomly,
    KlaymoorProjectile_TrackPlayer,
    KlaymoorProjectile_CountDownAndDrift,
};

/* 0x800FA3A8 in DAT/ST3501T.BIN */
SceneObjectFunc g_klaymoorProjectileChildSteps[] = {
    KlaymoorProjectile_SwimInWave,
};

/* 0x800FA3AC in DAT/ST3501T.BIN */
SceneObjectFunc g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers[] = {
    KlaymoorProjectile_LaunchFromParent,
    KlaymoorProjectile_SlowAndTurn,
};

void KlaymoorProjectile_SlowToStop(SceneObject *self);
void KlaymoorProjectile_DriftUntilPlayerNear(SceneObject *self);
void KlaymoorProjectile_FlyWithAcceleration(SceneObject *self);
void KlaymoorProjectile_MoveWithTrail(SceneObject *self);

/* 0x800FA3D4 */
SceneObjectFunc g_klaymoorProjectileHitSphereSteps[4] = {
    KlaymoorProjectile_SlowToStop,
    KlaymoorProjectile_DriftUntilPlayerNear,
    KlaymoorProjectile_FlyWithAcceleration,
    KlaymoorProjectile_MoveWithTrail,
};

/* 0x800FA3B4 */
int16_t g_klaymoorProjectileSpeeds[8] = {
    -800, -720, -640, -560, -480, -400, -320, -240,
};

/* 0x800FA3C4 */
int16_t g_klaymoorProjectileTurnRates[8] = {
    24, 36, 48, 60, 72, 84, 96, 108,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_projectile_data[] = {
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileChildSteps, sizeof(g_klaymoorProjectileChildSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileHitSphereSteps, sizeof(g_klaymoorProjectileHitSphereSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers, sizeof(g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileSpeeds, sizeof(g_klaymoorProjectileSpeeds)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileStates, sizeof(g_klaymoorProjectileStates)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileSteps, sizeof(g_klaymoorProjectileSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileTurnRates, sizeof(g_klaymoorProjectileTurnRates)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorProjectileVariants, sizeof(g_klaymoorProjectileVariants)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileChildSteps, sizeof(g_klaymoorProjectileChildSteps)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileHitSphereSteps, sizeof(g_klaymoorProjectileHitSphereSteps)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers, sizeof(g_klaymoorProjectileRunStepWithSegmentHitSpheresHandlers)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileSpeeds, sizeof(g_klaymoorProjectileSpeeds)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileStates, sizeof(g_klaymoorProjectileStates)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileSteps, sizeof(g_klaymoorProjectileSteps)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileTurnRates, sizeof(g_klaymoorProjectileTurnRates)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorProjectileVariants, sizeof(g_klaymoorProjectileVariants)},
    {"DAT/ST41T.BIN", (void *)&g_harinShotStates, sizeof(g_harinShotStates)},
    {"DAT/ST41T.BIN", (void *)&g_harinShotVariants, sizeof(g_harinShotVariants)},
    {"DAT/ST42T.BIN", (void *)&g_harinShotStates, sizeof(g_harinShotStates)},
    {"DAT/ST42T.BIN", (void *)&g_harinShotVariants, sizeof(g_harinShotVariants)},
    {0},
};
