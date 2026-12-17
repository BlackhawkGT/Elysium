#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F9394 in DAT/ST2901T.BIN */
CollisionCylinder g_servbotCommonExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_8_data[] = {
    {"DAT/ST2901T.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST29T.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST2AT.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST2BT.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST3BT.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST3C01T.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST3CT.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {"DAT/ST48T.BIN", (void *)&g_servbotCommonExtraCollisionShapes, sizeof(g_servbotCommonExtraCollisionShapes)},
    {0},
};
