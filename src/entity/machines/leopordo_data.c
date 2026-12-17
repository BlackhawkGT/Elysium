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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_leopordo_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_leopordoStates, sizeof(g_leopordoStates)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoStates, sizeof(g_leopordoStates)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoStates, sizeof(g_leopordoStates)},
    {0},
};
