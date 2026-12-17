#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FD4B4 */
CollisionShape g_servbotCalincaTundraCollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x800FD4C0 */
CollisionCylinder g_servbotCalincaTundraExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800FD4D8 */
int32_t g_servbotEyeFrames[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 4, 5, 6, 7,
};

/* 0x800FD550 */
CollisionShape g_servbotCalincaTundraVariant1CollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x800FD55C */
CollisionCylinder g_servbotCalincaTundraVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_servbot_calinca_tundra_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraCollisionShape, sizeof(g_servbotCalincaTundraCollisionShape)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraExtraCollisionShapes, sizeof(g_servbotCalincaTundraExtraCollisionShapes)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraVariant1CollisionShape, sizeof(g_servbotCalincaTundraVariant1CollisionShape)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotCalincaTundraVariant1ExtraCollisionShapes, sizeof(g_servbotCalincaTundraVariant1ExtraCollisionShapes)},
    {"DAT/ST0E01T.BIN", (void *)&g_servbotEyeFrames, sizeof(g_servbotEyeFrames)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraCollisionShape, sizeof(g_servbotCalincaTundraCollisionShape)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraExtraCollisionShapes, sizeof(g_servbotCalincaTundraExtraCollisionShapes)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraVariant1CollisionShape, sizeof(g_servbotCalincaTundraVariant1CollisionShape)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotCalincaTundraVariant1ExtraCollisionShapes, sizeof(g_servbotCalincaTundraVariant1ExtraCollisionShapes)},
    {"DAT/ST0E02T.BIN", (void *)&g_servbotEyeFrames, sizeof(g_servbotEyeFrames)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraCollisionShape, sizeof(g_servbotCalincaTundraCollisionShape)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraExtraCollisionShapes, sizeof(g_servbotCalincaTundraExtraCollisionShapes)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraVariant1CollisionShape, sizeof(g_servbotCalincaTundraVariant1CollisionShape)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotCalincaTundraVariant1ExtraCollisionShapes, sizeof(g_servbotCalincaTundraVariant1ExtraCollisionShapes)},
    {"DAT/ST0ET.BIN", (void *)&g_servbotEyeFrames, sizeof(g_servbotEyeFrames)},
    {0},
};
