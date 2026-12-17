#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F44A8 in DAT/ST24T.BIN */
CollisionCylinder g_servbotSmallExtraShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800F44B4 in DAT/ST24T.BIN */
CollisionCylinder g_servbotLargeExtraShapes[1] = {
    { 0, 0, 0, 128, -128, 128 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_13_data[] = {
    {"DAT/ST24T.BIN", (void *)&g_servbotLargeExtraShapes, sizeof(g_servbotLargeExtraShapes)},
    {"DAT/ST24T.BIN", (void *)&g_servbotSmallExtraShapes, sizeof(g_servbotSmallExtraShapes)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotLargeExtraShapes, sizeof(g_servbotLargeExtraShapes)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotSmallExtraShapes, sizeof(g_servbotSmallExtraShapes)},
    {0},
};
