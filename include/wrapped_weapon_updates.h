#ifndef MML2_WRAPPED_WEAPON_UPDATES_H
#define MML2_WRAPPED_WEAPON_UPDATES_H

#include "effects_small.h"
#include "entity.h"

extern void (*g_crusherShotStates[])(Effect *, CrusherShotData *);
extern uint32_t (*g_homingMissileShotStates[])(Effect *, PlayerWeaponData *);
extern uint32_t (*g_groundCrawlerShotStates[])(Effect *, PlayerWeaponData *);
extern int (*g_reflectorArmShotStates[])(Effect *, PlayerWeaponData *);
extern void (*g_vacuumArmEffectStates[2])(Effect *);
extern uint32_t (*g_busterCannonShotStates[3])(Effect *, PlayerWeaponData *);

void HomingMissileShot_AddHitCapsule(Effect *self, PlayerWeaponData *data);
void GroundCrawlerShot_AddHitSphere(Effect *self, PlayerWeaponData *data);
void ReflectorArmShot_AddHitSphere(Effect *self, PlayerWeaponData *data);
void ReflectorArmShot_SpawnCommonUnit(Effect *self, PlayerWeaponData *data);
void BusterCannonShot_SpawnCommonModel(Effect *self, PlayerWeaponData *data, uint8_t variant);
uint32_t BusterCannonShot_Fly(Effect *self, PlayerWeaponData *data);

void VacuumArmEffect_Init(Effect *self);
void AddGraySprite(Effect *self, PlayerWeaponData *data);

#endif
