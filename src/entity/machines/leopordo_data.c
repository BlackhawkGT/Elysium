#include "entity_helpers.h"
#include "leopordo_steps.h"
#include "state_tables.h"

void Leopordo_Init(Actor *self);
void Leopordo_RunVariantAndSmoke(Actor *self);

/* 0x800F9474 in DAT/ST2901T.BIN */
ActorFunc g_leopordoStates[] = {
    Leopordo_Init,
    Leopordo_RunVariantAndSmoke,
    Leopordo_DieOnce,
    RemoveActorState,
};
