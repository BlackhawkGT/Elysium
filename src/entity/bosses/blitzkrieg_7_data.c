#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100DBC */
int32_t g_blitzkriegSideDistance = 64471;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_7_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegSideDistance, sizeof(g_blitzkriegSideDistance)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegSideDistance, sizeof(g_blitzkriegSideDistance)},
    {0},
};
