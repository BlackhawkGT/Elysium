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
