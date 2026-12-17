#ifndef MML2_TEISEL_KIMOTOMA_H
#define MML2_TEISEL_KIMOTOMA_H

#include "scalar_types.h"
#include "state_tables.h"

void Teisel_SpawnRandomPartEffect(Actor *self, uint32_t part);
void Teisel_Kimotoma_RunRuinGateSceneSteps(Actor *self);
void Teisel_Kimotoma_RunBlitzkriegDefeatedSceneSteps(Actor *self);

extern ActorSceneFunc g_teiselKimotomaRuinGateSceneSteps[];
extern ActorFunc g_teiselKimotomaStates[2];

#endif
