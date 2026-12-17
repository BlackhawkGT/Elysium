#ifndef MML2_RACE_HOURGLASS_STATES_H
#define MML2_RACE_HOURGLASS_STATES_H

#include "entity.h"

extern void (*g_raceHourglassStates[])(Model *self);
void RaceHourglass_FloatUntilTouched(Model *self);

#endif
