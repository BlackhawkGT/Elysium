#include "entity_pool_updates.h"
#include "blade_and_drill_arm_updates.h"
#include "machine_gun_arm_updates.h"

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
