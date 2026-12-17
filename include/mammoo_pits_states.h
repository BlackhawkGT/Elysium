#ifndef MML2_MAMMOO_PITS_STATES_H
#define MML2_MAMMOO_PITS_STATES_H

#include "state_tables.h"

extern ActorFunc g_mammooPitsStates[3];
extern ActorFunc g_mammooPitsSteps[];
void UpdateMammoo_CalincaRuinsPits_Variant5(Actor *self);
void Mammoo_CalincaRuinsPits_RunStep(Actor *self);

#endif
