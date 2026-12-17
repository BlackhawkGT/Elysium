#include "game_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void Mutti_Init(Model *self);
void Mutti_RunVariant(Model *self);

/* 0x80107778 in DAT/ST1703T.BIN */
ModelFunc g_muttiStates[] = {
    Mutti_Init,
    Mutti_RunVariant,
    Mutti_ExplodeAndCrash,
};

/* 0x8010779C */
int16_t g_muttiBlastOffsets[16] = {
    256, 96, 128, 0, -256, -64, -128, 0, 256, 64, 128, 0, -256, -96, -128, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_mutti_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_muttiBlastOffsets, sizeof(g_muttiBlastOffsets)},
    {"DAT/ST1703T.BIN", (void *)&g_muttiStates, sizeof(g_muttiStates)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiBlastOffsets, sizeof(g_muttiBlastOffsets)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiStates, sizeof(g_muttiStates)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiBlastOffsets, sizeof(g_muttiBlastOffsets)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiStates, sizeof(g_muttiStates)},
    {"DAT/ST17T.BIN", (void *)&g_muttiBlastOffsets, sizeof(g_muttiBlastOffsets)},
    {"DAT/ST17T.BIN", (void *)&g_muttiStates, sizeof(g_muttiStates)},
    {0},
};
