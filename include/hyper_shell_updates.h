#ifndef MML2_HYPER_SHELL_UPDATES_H
#define MML2_HYPER_SHELL_UPDATES_H

#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"

extern int (*g_hyperShellShotStates[5])(Effect *, PlayerWeaponData *);

void HyperShellShot_AddHitCapsule(Effect *self, PlayerWeaponData *data);

#endif
