#include "game_globals.h"
#include "collision_shape.h"

/* 0x800FF238 in DAT/ST50T.BIN */
int16_t g_mirocRoute0[8] = {
    2048, 1024, 3072, 3072, 0, -256, 1, 0,
};

/* 0x800FF248 in DAT/ST50T.BIN */
int16_t g_mirocRoute1[8] = {
    2048, -128, 1024, -2176, 2048, 1024, 1, 0,
};

/* 0x800FF258 in DAT/ST50T.BIN */
int16_t g_mirocRoute2[6] = {
    3072, 3584, 0, -1024, 1, 0,
};

/* 0x800FF264 in DAT/ST50T.BIN */
int16_t g_mirocRoute3[6] = {
    3072, 3712, 0, -1024, 1, 0,
};

/* 0x800FF270 in DAT/ST50T.BIN */
/* 0x800FE86C in DAT/ST2DT.BIN */
int16_t *g_mirocRoutes[4] = {
    g_mirocRoute0,
    g_mirocRoute1,
    g_mirocRoute2,
    g_mirocRoute3,
};

/* 0x800FE804 in DAT/ST2DT.BIN */
CollisionShape g_mirocCollisionShapes[2] = {
    { -24, 24, -128, 0, -48, 32 },
    { -72, 72, -384, 0, -144, 96 },
};

/* 0x800FE81C in DAT/ST2DT.BIN */
CollisionCylinder g_mirocExtraCollisionShapes[2] = {
    { 0, 0, 0, 64, -64, 64 },
    { 0, 0, 0, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_miroc_2_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST2DT.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST2ET.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST4DT.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST4ET.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST4FT.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {"DAT/ST50T.BIN", (void *)&g_mirocCollisionShapes, sizeof(g_mirocCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_mirocExtraCollisionShapes, sizeof(g_mirocExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_mirocRoute0, sizeof(g_mirocRoute0)},
    {"DAT/ST50T.BIN", (void *)&g_mirocRoute1, sizeof(g_mirocRoute1)},
    {"DAT/ST50T.BIN", (void *)&g_mirocRoute2, sizeof(g_mirocRoute2)},
    {"DAT/ST50T.BIN", (void *)&g_mirocRoute3, sizeof(g_mirocRoute3)},
    {"DAT/ST50T.BIN", (void *)&g_mirocRoutes, sizeof(g_mirocRoutes)},
    {0},
};
