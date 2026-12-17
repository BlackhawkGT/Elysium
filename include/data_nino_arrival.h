#ifndef MML2_DATA_NINO_ARRIVAL_H
#define MML2_DATA_NINO_ARRIVAL_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_dataNinoArrivalStates[];

void Data_NinoArrival_WalkInWithTurn(Actor *self);

#endif
