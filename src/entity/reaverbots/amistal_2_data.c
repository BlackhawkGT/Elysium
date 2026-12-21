#include "amistal_states.h"
#include "state_tables.h"

void Amistal_SpawnSmallAmistals(Actor *self);
void Amistal_Flinch(Actor *self);

/* 0x800FE7DC in DAT/ST2DT.BIN */
ActorFunc g_amistalSteps[] = {
    Amistal_SpawnSmallAmistals,
    Amistal_Flinch,
};
