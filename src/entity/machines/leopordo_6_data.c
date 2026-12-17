#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F94B4 in DAT/ST2901T.BIN */
uint8_t g_leopordoMoveTimings[16] = {
    32, 30, 32, 30, 32, 60, 0, 0, 64, 15, 64, 15, 124, 30, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_leopordo_6_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_leopordoMoveTimings, sizeof(g_leopordoMoveTimings)},
    {"DAT/ST29T.BIN", (void *)&g_leopordoMoveTimings, sizeof(g_leopordoMoveTimings)},
    {"DAT/ST3BT.BIN", (void *)&g_leopordoMoveTimings, sizeof(g_leopordoMoveTimings)},
    {0},
};
