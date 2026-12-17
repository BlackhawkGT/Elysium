#ifndef MML2_BOLA_PHASE_TABLES_H
#define MML2_BOLA_PHASE_TABLES_H

#include "state_tables.h"

void Bola_WaitForAreaSignal(Actor *self);
void Bola_Variant0_LeaderFireVolleys(Actor *self);
extern ActorFunc g_bolaLeaderSteps[4];

#endif
