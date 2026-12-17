#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F94B0 in DAT/ST2901T.BIN */
uint8_t g_leopordoShotPauses[4] = {
    20,
    8,
    8,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_leopordo_2_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_leopordoShotPauses, sizeof(g_leopordoShotPauses)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoShotPauses, sizeof(g_leopordoShotPauses)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoShotPauses, sizeof(g_leopordoShotPauses)},
    {0},
};
