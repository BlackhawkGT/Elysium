#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FB3D8 in DAT/ST26T.BIN */
uint8_t g_koniWanderRanges[8] = {
    160, 160, 160, 160, 160, 160, 160, 160,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_bal_kacche_2_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_koniWanderRanges, sizeof(g_koniWanderRanges)},
    {"DAT/ST27T.BIN", (void *)&g_koniWanderRanges, sizeof(g_koniWanderRanges)},
    {"DAT/ST34T.BIN", (void *)&g_koniWanderRanges, sizeof(g_koniWanderRanges)},
    {0},
};
