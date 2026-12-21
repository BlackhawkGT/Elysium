#include "entity_helpers.h"
#include "koni_states.h"
#include "state_tables.h"

void Koni_Init(Actor *self);
void Koni_RunStep(Actor *self);

/* 0x800FB354 in DAT/ST26T.BIN */
ActorFunc g_koniStates[] = {
    Koni_Init,
    Koni_RunStep,
    RemoveActorState,
};
