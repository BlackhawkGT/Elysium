#include "entity_helpers.h"
#include "rush_mammoo_update.h"
#include "state_tables.h"

void RushMammoo_Init(Actor *self);
void RushMammoo_Fight(Actor *self);

/* 0x800FCD70 in DAT/ST1D01T.BIN */
ActorFunc g_rushMammooStates[] = {
    RushMammoo_Init,
    RushMammoo_Fight,
    RemoveActorState,
};
