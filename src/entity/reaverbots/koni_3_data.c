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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_koni_3_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_koniStates, sizeof(g_koniStates)},
    {"DAT/ST27T.BIN", (void *)&g_koniStates, sizeof(g_koniStates)},
    {"DAT/ST34T.BIN", (void *)&g_koniStates, sizeof(g_koniStates)},
    {0},
};
