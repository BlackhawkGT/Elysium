#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "explosion_blast.h"
#include "object_state_dispatch.h"
#include "state_tables.h"
#include "hit_record.h"
#include "collision_shape.h"
#include "scalar_types.h"

void MatrixBatteryShell_Init(SceneObject *self);
void MatrixBatteryShell_FlyInArc(SceneObject *self);
void MatrixBatteryShell_ExplodeAlongPath(SceneObject *self);
void MatrixBatteryShell_ExplodeOnImpact(SceneObject *self);
void SeraMissileBlast_Init(SceneObject *self);
void SeraMissileBlast_ExpandAndPushPlayer(SceneObject *self);

/* 0x800F410C in DAT/ST2BT.BIN */
SceneObjectFunc g_pokteVillageExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_abandonedMineExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_mandaRuinsAExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_mandaRuinsCExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_kimotomaCExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_kimotomaEExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_defenseAreaAExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_defenseAreaBExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_motherZoneAExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_sulphurBottomDeckExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_motherZoneDExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_pokteCavernsBExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

SceneObjectFunc g_motherZoneFExplosionBlastStates[] = {
    ExplosionBlast_Init,
    ExplosionBlast_Update,
};

/* 0x800F4120 */
SceneObjectFunc g_matrixBatteryShellStates[] = {
    MatrixBatteryShell_Init,
    MatrixBatteryShell_FlyInArc,
    MatrixBatteryShell_ExplodeAlongPath,
    MatrixBatteryShell_ExplodeOnImpact,
};

/* 0x801012D4 */
SceneObjectFunc g_seraMissileBlastStates[] = {
    SeraMissileBlast_Init,
    SeraMissileBlast_ExpandAndPushPlayer,
};

void GeetzWingShot_Init(SceneObject *self);
void GeetzWingShot_Fly(SceneObject *self);
void GeetzWingShot_BurstAndRemove(SceneObject *self);
void GalgalfummiBubble_Init(SceneObject *self);
void GalgalfummiBubble_HomeInOnPlayer(SceneObject *self);
void GalgalfummiBubble_FadeOutAndRemove(SceneObject *self);

void ExplosivePod_Init(SceneObject *self);
void ExplosivePod_FallAndHit(SceneObject *self);
void ExplosivePod_Burst(SceneObject *self);

/* 0x801052F4 in DAT/ST13T.BIN; 2 other stage files have a copy. */
SceneObjectFunc g_explosivePodStates[] = {
    ExplosivePod_Init,
    ExplosivePod_FallAndHit,
    ExplosivePod_Burst,
};

/* 0x80106E68 in DAT/ST14T.BIN */
SceneObjectFunc g_galgalfummiBubbleStates[] = {
    GalgalfummiBubble_Init,
    GalgalfummiBubble_HomeInOnPlayer,
    GalgalfummiBubble_FadeOutAndRemove,
};

void DamagingParticles_Init(SceneObject *self);
void BolaShot_Init(SceneObject *self);

/* 0x80104D90 in DAT/ST15T.BIN */
SceneObjectFunc g_damagingParticlesStates[] = {
    DamagingParticles_Init,
    UpdateDamagingParticles,
};

/* 0x801081B4 in DAT/ST12T.BIN */
SceneObjectFunc g_bolaShotStates[] = {
    BolaShot_Init,
    BolaShot_SpinThenBounceOff,
};

uint32_t StraightBullet_LaunchMissile(SceneObject *self, uint32_t *hit);
uint32_t StraightBullet_FlyMissile(SceneObject *self, HitRecord *hit);

/* 0x80104D3C in DAT/ST15T.BIN; 24 other stage files have a copy. */
StraightBulletFunc g_straightBulletStates[2] = {
    StraightBullet_LaunchMissile,
    StraightBullet_FlyMissile,
};

/* 0x800F9A38 in DAT/ST4BT.BIN */
SceneObjectFunc g_geetzWingShotStates[] = {
    GeetzWingShot_Init,
    GeetzWingShot_Fly,
    GeetzWingShot_BurstAndRemove,
};

/* 0x80104D44 in DAT/ST15T.BIN */
CollisionShape g_bazookaRocketCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x80104D50 in DAT/ST15T.BIN */
int16_t g_unusedBazookaRocketData[12] = {
    96, 0, 144, 0, 0, 48, 48, 48, 96, 48, 144, 48,
};

/* 0x80104D84 in DAT/ST15T.BIN */
CollisionShape g_damagingParticlesCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x80105300 in DAT/ST13T.BIN */
CollisionShape g_explosivePodCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x80106E40 in DAT/ST14T.BIN */
CollisionShape g_gasCloudCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x801081A8 in DAT/ST12T.BIN */
CollisionShape g_bolaShotCollisionShape = { -8, 8, -8, 8, -8, 8 };
