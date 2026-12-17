#include "scalar_types.h"
#include "state_tables.h"

/* 0x80105150 */
CollisionCylinder g_frongelExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x80107D8C in DAT/ST12T.BIN */
CollisionCylinder g_frongelVariant1ExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_frongel_manda_ruins_2_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_frongelVariant1ExtraCollisionShapes, sizeof(g_frongelVariant1ExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_frongelExtraCollisionShapes, sizeof(g_frongelExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_frongelVariant1ExtraCollisionShapes, sizeof(g_frongelVariant1ExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_frongelVariant1ExtraCollisionShapes, sizeof(g_frongelVariant1ExtraCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_frongelVariant1ExtraCollisionShapes, sizeof(g_frongelVariant1ExtraCollisionShapes)},
    {0},
};
