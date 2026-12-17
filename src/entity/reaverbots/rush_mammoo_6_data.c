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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_rush_mammoo_6_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_rushMammooStates, sizeof(g_rushMammooStates)},
    {"DAT/ST1DT.BIN", (void *)&g_rushMammooStates, sizeof(g_rushMammooStates)},
    {0},
};
