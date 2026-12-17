#ifndef MML2_BLADE_AND_DRILL_ARM_UPDATES_H
#define MML2_BLADE_AND_DRILL_ARM_UPDATES_H

#include "entity.h"

extern void (*g_bladeArmEffectStates[])(void *, void *);

void UpdateBladeArmEffect(Effect *self);

#endif
