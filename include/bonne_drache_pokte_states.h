#ifndef MML2_BONNE_DRACHE_POKTE_STATES_H
#define MML2_BONNE_DRACHE_POKTE_STATES_H

#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "handler_tables.h"

typedef void (*BonneDrachePokteState)(Model *self, BonneDracheData *data, EventScene *scene);

extern BonneDrachePokteState g_bonneDrachePokteStates[2];

void BonneDrache_Pokte_Init(Model *self, BonneDracheData *data, EventScene *scene);
void BonneDrache_Pokte_RunAction(Model *self, BonneDracheData *data, EventScene *scene);

#endif
