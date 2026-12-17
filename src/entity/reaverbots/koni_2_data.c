#include "state_tables.h"

void Koni_HopInPlace(Actor *self);
void Koni_RunLiftedPhase(Actor *self);
void Koni_Explode(Actor *self);
void Koni_ChaseTarget(Actor *self);
void Koni_FallOffLedge(Actor *self);
void Koni_PounceOnTarget(Actor *self);
void Koni_MoveAroundNeighbor(Actor *self);
void Koni_StaggerAfterDamage(Actor *self);
void Koni_WanderNearHome(Actor *self);
void Koni_FleeFromTarget(Actor *self);
void Koni_DropInAndWander(Actor *self);
void Koni_HeldUntilLaunched(Actor *self);

/* 0x800FB360 in DAT/ST26T.BIN */
ActorFunc g_koniSteps[] = {
    Koni_HopInPlace,         Koni_RunLiftedPhase,     Koni_Explode,
    Koni_ChaseTarget,        Koni_FallOffLedge,       Koni_PounceOnTarget,
    Koni_MoveAroundNeighbor, Koni_StaggerAfterDamage, Koni_WanderNearHome,
    Koni_FleeFromTarget,     Koni_DropInAndWander,    Koni_HeldUntilLaunched,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_koni_2_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_koniSteps, sizeof(g_koniSteps)},
    {"DAT/ST27T.BIN", (void *)&g_koniSteps, sizeof(g_koniSteps)},
    {"DAT/ST34T.BIN", (void *)&g_koniSteps, sizeof(g_koniSteps)},
    {0},
};
