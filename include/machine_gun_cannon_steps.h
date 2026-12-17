#ifndef MML2_MACHINE_GUN_CANNON_STEPS_H
#define MML2_MACHINE_GUN_CANNON_STEPS_H

#include "cannon_fish_snowlbit.h"
#include "entity.h"

extern int (*g_machineGunCannonSteps[])(Actor *, MachineGunCannonData *);
void MachineGunCannon_SpawnRisingSmokeAbove(Actor *self, MachineGunCannonData *data);

#endif
