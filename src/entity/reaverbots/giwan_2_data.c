#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100B3C in DAT/ST0FT.BIN */
int16_t g_giwanUnitPositions[16] = {
    -24, -56, -66, 0, 24, -56, -66, 0, -24, -34, -68, 0, 24, -34, -68, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_giwan_2_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_giwanUnitPositions, sizeof(g_giwanUnitPositions)},
    {"DAT/ST51T.BIN", (void *)&g_giwanUnitPositions, sizeof(g_giwanUnitPositions)},
    {0},
};
