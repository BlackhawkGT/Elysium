#include "bonne_drache_pokte_states.h"
#include "drache_ships.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "tron_story.h"

void BonneDrache_Pokte_Init(Model *self, BonneDracheData *data, EventScene *scene);

/* 0x800FA27C in DAT/ST2502T.BIN */
BonneDrachePokteState g_bonneDrachePokteStates[] = {
    BonneDrache_Pokte_Init,
    BonneDrache_Pokte_RunAction,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_bonne_drache_saul_kada_6_data[] = {
    {"DAT/ST2502T.BIN", (void *)&g_bonneDrachePokteStates, sizeof(g_bonneDrachePokteStates)},
    {"DAT/ST25T.BIN", (void *)&g_bonneDrachePokteStates, sizeof(g_bonneDrachePokteStates)},
    {0},
};
