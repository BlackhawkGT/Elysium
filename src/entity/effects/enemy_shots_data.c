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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_enemy_shots_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineExplosionBlastStates, sizeof(g_abandonedMineExplosionBlastStates)},
    {"DAT/ST12T.BIN", (void *)&g_bolaShotCollisionShape, sizeof(g_bolaShotCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_bolaShotStates, sizeof(g_bolaShotStates)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAExplosionBlastStates, sizeof(g_mandaRuinsAExplosionBlastStates)},
    {"DAT/ST13T.BIN", (void *)&g_bolaShotCollisionShape, sizeof(g_bolaShotCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaShotStates, sizeof(g_bolaShotStates)},
    {"DAT/ST13T.BIN", (void *)&g_explosivePodCollisionShape, sizeof(g_explosivePodCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_explosivePodStates, sizeof(g_explosivePodStates)},
    {"DAT/ST14T.BIN", (void *)&g_bolaShotCollisionShape, sizeof(g_bolaShotCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_bolaShotStates, sizeof(g_bolaShotStates)},
    {"DAT/ST14T.BIN", (void *)&g_galgalfummiBubbleStates, sizeof(g_galgalfummiBubbleStates)},
    {"DAT/ST14T.BIN", (void *)&g_gasCloudCollisionShape, sizeof(g_gasCloudCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsCExplosionBlastStates, sizeof(g_mandaRuinsCExplosionBlastStates)},
    {"DAT/ST15T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_damagingParticlesCollisionShape, sizeof(g_damagingParticlesCollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_damagingParticlesStates, sizeof(g_damagingParticlesStates)},
    {"DAT/ST15T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST16T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST16T.BIN", (void *)&g_damagingParticlesCollisionShape, sizeof(g_damagingParticlesCollisionShape)},
    {"DAT/ST16T.BIN", (void *)&g_damagingParticlesStates, sizeof(g_damagingParticlesStates)},
    {"DAT/ST1703T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1704T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1706T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST17T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1802T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1804T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST18T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST1FT.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageExplosionBlastStates, sizeof(g_pokteVillageExplosionBlastStates)},
    {"DAT/ST2502T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageExplosionBlastStates, sizeof(g_pokteVillageExplosionBlastStates)},
    {"DAT/ST25T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST28T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST2901T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST29T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaCExplosionBlastStates, sizeof(g_kimotomaCExplosionBlastStates)},
    {"DAT/ST2BT.BIN", (void *)&g_matrixBatteryShellStates, sizeof(g_matrixBatteryShellStates)},
    {"DAT/ST2BT.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST2FT.BIN", (void *)&g_explosivePodCollisionShape, sizeof(g_explosivePodCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_explosivePodStates, sizeof(g_explosivePodStates)},
    {"DAT/ST3001T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST30T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST31T.BIN", (void *)&g_bazookaRocketCollisionShape, sizeof(g_bazookaRocketCollisionShape)},
    {"DAT/ST31T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST3501T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST35T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST3AT.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaEExplosionBlastStates, sizeof(g_kimotomaEExplosionBlastStates)},
    {"DAT/ST3BT.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaAExplosionBlastStates, sizeof(g_defenseAreaAExplosionBlastStates)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaBExplosionBlastStates, sizeof(g_defenseAreaBExplosionBlastStates)},
    {"DAT/ST43T.BIN", (void *)&g_galgalfummiBubbleStates, sizeof(g_galgalfummiBubbleStates)},
    {"DAT/ST43T.BIN", (void *)&g_gasCloudCollisionShape, sizeof(g_gasCloudCollisionShape)},
    {"DAT/ST43T.BIN", (void *)&g_motherZoneAExplosionBlastStates, sizeof(g_motherZoneAExplosionBlastStates)},
    {"DAT/ST48T.BIN", (void *)&g_gasCloudCollisionShape, sizeof(g_gasCloudCollisionShape)},
    {"DAT/ST48T.BIN", (void *)&g_straightBulletStates, sizeof(g_straightBulletStates)},
    {"DAT/ST4BT.BIN", (void *)&g_geetzWingShotStates, sizeof(g_geetzWingShotStates)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckExplosionBlastStates, sizeof(g_sulphurBottomDeckExplosionBlastStates)},
    {"DAT/ST4CT.BIN", (void *)&g_motherZoneDExplosionBlastStates, sizeof(g_motherZoneDExplosionBlastStates)},
    {"DAT/ST51T.BIN", (void *)&g_pokteCavernsBExplosionBlastStates, sizeof(g_pokteCavernsBExplosionBlastStates)},
    {"DAT/ST58T.BIN", (void *)&g_explosivePodCollisionShape, sizeof(g_explosivePodCollisionShape)},
    {"DAT/ST58T.BIN", (void *)&g_explosivePodStates, sizeof(g_explosivePodStates)},
    {"DAT/ST5CT.BIN", (void *)&g_motherZoneFExplosionBlastStates, sizeof(g_motherZoneFExplosionBlastStates)},
    {"DAT/ST5CT.BIN", (void *)&g_seraMissileBlastStates, sizeof(g_seraMissileBlastStates)},
    {0},
};
