#include "amistal_states.h"
#include "state_tables.h"

void Amistal_SpawnSmallAmistals(Actor *self);
void Amistal_Flinch(Actor *self);

/* 0x800FE7DC in DAT/ST2DT.BIN */
ActorFunc g_amistalSteps[] = {
    Amistal_SpawnSmallAmistals,
    Amistal_Flinch,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_amistal_2_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_amistalSteps, sizeof(g_amistalSteps)},
    {"DAT/ST2ET.BIN", (void *)&g_amistalSteps, sizeof(g_amistalSteps)},
    {"DAT/ST4FT.BIN", (void *)&g_amistalSteps, sizeof(g_amistalSteps)},
    {"DAT/ST55T.BIN", (void *)&g_amistalSteps, sizeof(g_amistalSteps)},
    {0},
};
