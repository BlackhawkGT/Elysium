#ifndef MML2_TOWNSPERSON_KIMOTOMA_STATES_H
#define MML2_TOWNSPERSON_KIMOTOMA_STATES_H

#include "state_tables.h"

extern ActorFunc g_townspersonKimotomaEStates[2];

void UpdateTownsperson_KimotomaEVariant1(Actor *self);
void Townsperson_KimotomaEVariant1_RunVariant(Actor *self);
void Townsperson_KimotomaEVariant1_RunStep(Actor *self);
void Townsperson_RemoveIfFlagSet(Actor *self);

#endif
