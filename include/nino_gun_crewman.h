#ifndef MML2_NINO_GUN_CREWMAN_H
#define MML2_NINO_GUN_CREWMAN_H

#include "scalar_types.h"

struct Actor;
struct Model;
extern void (*g_ninoGunCrewmanStates[])(struct Actor *self);
void NinoGunCrewman_LowerReputation(struct Actor *self);
uint32_t BounceNinoGunCrewman(struct Actor *self, uint32_t heading);
struct Model *NinoGunCrewman_SpawnRisingSmoke(struct Actor *self, short height, uint8_t variant);
void NinoGunCrewman_HoldWhileLifted(struct Actor *self);

#endif
