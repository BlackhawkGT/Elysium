#ifndef MML2_HUNTER_SEEKER_UPDATES_H
#define MML2_HUNTER_SEEKER_UPDATES_H

#include "effects_small.h"
#include "entity.h"

extern signed char g_hunterSeekerShotSizes[4];

extern uint32_t (*g_hunterSeekerShotStates[3])(Model *, PlayerWeaponData *);

uint32_t HunterSeekerShot_FlyAndDraw(Model *self, PlayerWeaponData *data);
void HunterSeekerShot_AddHitSphere(Model *self, PlayerWeaponData *data);
void SpawnColorBurstAtEntity(EntityBody *self, PlayerWeaponData *data, uint8_t variant);

#endif
