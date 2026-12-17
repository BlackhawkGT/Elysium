#ifndef MML2_MACHINE_GUN_SHELL_CASING_STATES_H
#define MML2_MACHINE_GUN_SHELL_CASING_STATES_H

#include "entity.h"
#include "models_misc.h"

typedef void (*MachineGunShellCasingFunc)(Model *self, EffectModelData *data);
extern MachineGunShellCasingFunc g_machineGunShellCasingStates[];

#endif
