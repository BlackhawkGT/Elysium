#include "blade_and_drill_arm_updates.h"
#include "entity_pool_updates.h"
#include "machine_gun_arm_updates.h"
#include "scalar_types.h"
#include "state_tables.h"

void UpdateDroppedPickup(Model *self);
void UpdateSwingingDoor(Model *self);
void UpdateDoubleSwingingDoor(Model *self);
void UpdateSlidingDoubleDoor(Model *self);
void UpdateSlidingDoubleDoorFixedWidth(Model *self);
void UpdateHyperShellTrail(Model *self);
void UpdateSmokeRibbonTrail(Model *self);
void UpdateExplosion(Model *self);
void UpdateExplosionCluster(Model *self);
void UpdateRubbleChunk(Model *self);
void UpdateFlipUpDoor(Model *self);
void UpdateBusterCannonBurst(Model *self);
void UpdateBrokenMapPiece(Model *self);
void UpdateHitSparks(Model *self);
void UpdateShieldArmShield(Model *self);
void UpdateReflectorArmBounceSpark(Model *self);
void UpdateCrusherBlast(Model *self);
void UpdateMachineGunShellCasing(Model *self);
void UpdatePlayerStatusParticles(Model *self);
void UpdatePlayerStatusSparks(Model *self);
void UpdatePlayerStatusTrails(Model *self);
void UpdateSpreadBusterSpark(Model *self);
void UpdateAquaBlasterStream(Model *self);
void UpdateShieldArmBurst(Model *self);
void UpdateHunterSeekerShot(Model *self);
void UpdateDrillArmSpin(Model *self);
void UpdateAnimatedSpriteUnit(Unit *self);
void UpdateAnimatedSpriteUnit_Stage00(Unit *self);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *self);
void UpdateColorBurstUnit(Unit *unit);
void UpdatePaletteFade(Unit *self);
void UpdateDustPuff(Unit *self);
void UpdateVacuumArmVortex(Unit *unit);
void UpdateBladeArmBeam(Unit *self);
void UpdateShieldArmBlockFlash(Unit *self);
void UpdateGroundImpactRing(Unit *self);
void UpdateShiningLaserBeam(Unit *self);
void UpdateBladeArmWallFlash(Unit *self);
void UpdateMachineGunArmBulletGlow(Unit *self);
void UpdateMachineGunArmHitBurst(Unit *self);

/* 0x8006B1A0 - the functions from 0x8010A000 on are in the special weapon overlay that is loaded (PL00Rxx.BIN) */
ModelFunc g_commonModelTypes[26] = {
    UpdateDroppedPickup,
    UpdateSwingingDoor,
    UpdateDoubleSwingingDoor,
    UpdateSlidingDoubleDoor,
    UpdateSlidingDoubleDoorFixedWidth,
    UpdateHyperShellTrail,
    UpdateSmokeRibbonTrail,
    UpdateExplosion,
    UpdateExplosionCluster,
    UpdateRubbleChunk,
    UpdateFlipUpDoor,
    UpdateBusterCannonBurst,
    UpdateBrokenMapPiece,
    UpdateHitSparks,
    UpdateShieldArmShield,
    UpdateReflectorArmBounceSpark,
    UpdateCrusherBlast,
    UpdateMachineGunShellCasing,
    UpdatePlayerStatusParticles,
    UpdatePlayerStatusSparks,
    UpdatePlayerStatusTrails,
    UpdateSpreadBusterSpark,
    UpdateAquaBlasterStream,
    UpdateShieldArmBurst,
    UpdateHunterSeekerShot,
    UpdateDrillArmSpin,
};

/* 0x8006B208 */
UnitFunc g_commonUnitTypes[12] = {
    UpdateAnimatedSpriteUnit,
    UpdateColorBurstUnit,
    UpdatePaletteFade,
    UpdateDustPuff,
    UpdateVacuumArmVortex,
    UpdateBladeArmBeam,
    UpdateShieldArmBlockFlash,
    UpdateGroundImpactRing,
    UpdateShiningLaserBeam,
    UpdateBladeArmWallFlash,
    UpdateMachineGunArmBulletGlow,
    UpdateMachineGunArmHitBurst,
};

/* 0x80078FB4 */
SceneObjectFunc *g_objectTypes = 0;

void UpdateKickHit(Effect *self);
void UpdateMegaBusterShot(Effect *self);
void UpdateCrusherShot(Effect *self);
void UpdateBusterCannonShot(Effect *self);
void UpdateHyperShellShot(Effect *self);
void UpdateHomingMissileShot(Effect *self);
void UpdateGroundCrawlerShot(Effect *self);
void UpdateVacuumArmEffect(Effect *self);
void UpdateReflectorArmShot(Effect *self);
void UpdateShiningLaserEffect(Effect *self);
void UpdateSpreadBusterShot(Effect *self);
void UpdateAquaBlasterSpray(Effect *self);
void UpdateHunterSeekerMissile(Effect *self);
void RunShotLauncherState(Effect *self);

/* 0x8006B15C - the effects of the special weapons all start at 0x8010A004, in the special weapon file that is loaded
   (COMMON/PL00Rxx.BIN) */
EffectFunc g_effectTypes[17] = {
    UpdateKickHit,           UpdateMegaBusterShot,
    UpdateCrusherShot,       UpdateBusterCannonShot,
    UpdateHyperShellShot,    UpdateHomingMissileShot,
    UpdateGroundCrawlerShot, UpdateVacuumArmEffect,
    UpdateReflectorArmShot,  0,
    UpdateBladeArmEffect,    UpdateShiningLaserEffect,
    UpdateMachineGunArmShot, UpdateSpreadBusterShot,
    UpdateAquaBlasterSpray,  UpdateHunterSeekerMissile,
    RunShotLauncherState,
};
