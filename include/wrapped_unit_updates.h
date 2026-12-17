#ifndef MML2_WRAPPED_UNIT_UPDATES_H
#define MML2_WRAPPED_UNIT_UPDATES_H

#include "entity.h"
#include "state_tables.h"
#include "vacuum_arm_work.h"

extern void (*g_vacuumArmVortexStates[])(Unit *self, ParticleSet *data);

#endif
