#include "rimblemenji_tables.h"
#include "state_tables.h"

void Rimblemenji_WanderUntilHit(Actor *self);
void Rimblemenji_FleeFromPlayer(Actor *self);
void Rimblemenji_ExplodeAndFlatten(Actor *self);

/* 0x8010390C in DAT/ST2FT.BIN */
ActorFunc g_rimblemenjiWanderSteps[] = {
    Rimblemenji_WanderUntilHit,
    Rimblemenji_FleeFromPlayer,
    Rimblemenji_ExplodeAndFlatten,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_rimblemenji_2_data[] = {
    {"DAT/ST2FT.BIN", (void *)&g_rimblemenjiWanderSteps, sizeof(g_rimblemenjiWanderSteps)},
    {"DAT/ST58T.BIN", (void *)&g_rimblemenjiWanderSteps, sizeof(g_rimblemenjiWanderSteps)},
    {0},
};
