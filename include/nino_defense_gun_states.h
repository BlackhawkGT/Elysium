#ifndef MML2_NINO_DEFENSE_GUN_STATES_H
#define MML2_NINO_DEFENSE_GUN_STATES_H

#include "entity.h"
#include "struct_copies.h"

typedef struct NinoDefenseGunFiringData {
    uint8_t cooldowns[48];
    int16_t smokeSpots[2][2][2];
} NinoDefenseGunFiringData;

extern NinoDefenseGunFiringData g_ninoDefenseGunFiringData;
extern uint8_t g_ninoDefenseGunFireTimes[48];
extern uint8_t g_ninoDefenseGunLeadShifts[24];
extern void (*g_ninoDefenseGunSteps[])(Actor *self);
int NinoDefenseGun_TakeDamage(Actor *self);
void NinoDefenseGun_ExplodeAndReleaseCrewman(Actor *self);

#endif
