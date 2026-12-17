#include "scalar_types.h"
#include "state_tables.h"

/* 0x80101378 in DAT/ST41T.BIN */
int16_t g_harinHeadings[8] = {
    0, 1024, 3072, 0, 2048, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_harin_4_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_harinHeadings, sizeof(g_harinHeadings)},
    {"DAT/ST42T.BIN", (void *)&g_harinHeadings, sizeof(g_harinHeadings)},
    {0},
};
