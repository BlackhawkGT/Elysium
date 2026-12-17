#include "handler_tables.h"
#include "state_tables.h"

void RuinsBoulder_InitAndSpawnHorokko(Model *self);
void RuinsBoulder_WaitForFlag(Model *self);
void RuinsBoulder_Remove(Model *self);

/* 0x800FEAB0 in DAT/ST2DT.BIN */
ModelFunc g_ruinsBoulderStates[] = {
    RuinsBoulder_InitAndSpawnHorokko,
    RuinsBoulder_WaitForFlag,
    RuinsBoulder_Remove,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_ruins_boulder_2_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_ruinsBoulderStates, sizeof(g_ruinsBoulderStates)},
    {"DAT/ST2ET.BIN", (void *)&g_ruinsBoulderStates, sizeof(g_ruinsBoulderStates)},
    {0},
};
