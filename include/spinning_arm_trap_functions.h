#ifndef MML2_SPINNING_ARM_TRAP_FUNCTIONS_H
#define MML2_SPINNING_ARM_TRAP_FUNCTIONS_H

#include "scalar_types.h"
#include "small_actors.h"
#include "state_tables.h"

#define SPINNING_ARM_TRAP_DATA(e) ((SpinningArmTrapData *)&(e)->data)

extern ActorFunc g_spinningArmTrapStates[];

#endif
