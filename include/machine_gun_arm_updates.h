#ifndef MML2_MACHINE_GUN_ARM_UPDATES_H
#define MML2_MACHINE_GUN_ARM_UPDATES_H

#include "effects_small.h"
#include "entity.h"

extern int (*g_machineGunArmShotStates[2])(Effect *, PlayerWeaponData *);

void AddUnitHitCapsule(Effect *self, PlayerWeaponData *data);
void SpawnAnimatedSpriteAtLinkOffset(Effect *self, PlayerWeaponData *data, int variant);
void SpawnMachineGunArmHitBurstAtLinkOffset(Effect *self, PlayerWeaponData *data, int unused);
void RemoveEffectAndUnit(Effect *self, PlayerWeaponData *data);
void UpdateMachineGunArmShot(Effect *self);

#endif
