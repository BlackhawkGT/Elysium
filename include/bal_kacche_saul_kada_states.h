#ifndef MML2_BAL_KACCHE_SAUL_KADA_STATES_H
#define MML2_BAL_KACCHE_SAUL_KADA_STATES_H

#include "state_tables.h"

extern ActorFunc g_balKaccheSaulKadaStates[3];
extern ActorFunc g_balKaccheSaulKadaSteps[4];

uint32_t BalKacche_SaulKada_MoveWithCollision(Actor *self);

#endif
