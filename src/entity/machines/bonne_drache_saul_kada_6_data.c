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
