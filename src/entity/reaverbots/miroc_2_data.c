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
