#include "scalar_types.h"
#include "state_tables.h"

/* 0x801011E8 */
int32_t g_blitzkriegChainParts[4] = {
    4,
    9,
    12,
    14,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_4_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegChainParts, sizeof(g_blitzkriegChainParts)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegChainParts, sizeof(g_blitzkriegChainParts)},
    {0},
};
