#ifndef MML2_BAL_KACCHE_DEFENSE_ACTIONS_H
#define MML2_BAL_KACCHE_DEFENSE_ACTIONS_H

#include "state_tables.h"

#define BAL_KACCHE_LIFTED 0x01
#define BAL_KACCHE_STUNNED 0x08
#define BAL_KACCHE_AWAKE 0x20
#define BAL_KACCHE_TURNING 0x40

extern ActorFunc g_balKacchePatrollerSteps[7];

#endif
