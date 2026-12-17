#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100E84 in DAT/ST0FT.BIN */
uint8_t g_mimicModel[4] = {
    1,
    0,
    0,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_mimic_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST14T.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST2DT.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST2ET.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST34T.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST42T.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST4DT.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST4ET.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {"DAT/ST50T.BIN", (void *)&g_mimicModel, sizeof(g_mimicModel)},
    {0},
};
