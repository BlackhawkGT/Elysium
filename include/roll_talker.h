#ifndef MML2_ROLL_TALKER_H
#define MML2_ROLL_TALKER_H

#include "entity.h"
#include "roll.h"

typedef void (*RollStateFunc)(Actor *self, RollData *data);

extern RollStateFunc g_rollTalkerSteps[];

#endif
