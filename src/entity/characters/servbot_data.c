#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F0D60 */
CollisionCylinder g_servbotThrowerExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800FD540 */
PaddedShortVector g_servbotPerchSpots[2] = {
    { -128, 43, 576, 0 },
    { 0, 320, 576, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_servbotPerchSpots, sizeof(g_servbotPerchSpots)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotPerchSpots, sizeof(g_servbotPerchSpots)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotPerchSpots, sizeof(g_servbotPerchSpots)},
    {"DAT/ST2AT.BIN", (void *)&g_servbotThrowerExtraCollisionShapes, sizeof(g_servbotThrowerExtraCollisionShapes)},
    {0},
};
