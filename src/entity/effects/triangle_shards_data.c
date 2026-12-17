#include "common_entity_dispatchers.h"
#include "drill_bon_bomb_tether.h"
#include "game_functions.h"
#include "game_globals.h"
#include "ground_debris.h"
#include "state_tables.h"

void GroundDebris_Init(Unit *self);
void GroundDebris_MoveAndDraw(Unit *self);

/* 0x800FF63C in DAT/ST50T.BIN */
/* 0x800FA100 in DAT/ST1001T.BIN */
UnitFunc g_groundDebrisStates[] = {
    GroundDebris_Init,
    GroundDebris_MoveAndDraw,
    DespawnUnit,
};

/* 0x800FF5A0 in DAT/ST50T.BIN */
DebrisShardCorner g_groundDebrisShape0[12] = {
    { 32, 40, 16, 0 }, { 16, 0, 0, 0 },  { 32, 24, 48, 0 }, { 16, 48, 0, 0 },  { 16, 28, 16, 0 }, { 16, 0, 0, 0 },
    { 48, 40, 16, 0 }, { 32, 8, 16, 0 }, { 16, 28, 16, 0 }, { 16, 48, 32, 0 }, { 8, 40, 64, 0 },  { 32, 8, 32, 0 },
};

/* 0x800FF5D0 in DAT/ST50T.BIN */
DebrisShardCorner g_groundDebrisShape1[12] = {
    { 12, 40, 8, 0 },  { 32, 0, 8, 0 },  { 8, 24, 8, 0 },   { 8, 48, 0, 0 }, { 24, 24, 16, 0 }, { 12, 8, 0, 0 },
    { 16, 48, 32, 0 }, { 32, 0, 32, 0 }, { 16, 16, 32, 0 }, { 0, 0, 0, 0 },  { 32, 32, 0, 0 },  { 8, 4, 0, 0 },
};

/* 0x800FF600 in DAT/ST50T.BIN */
DebrisShardCorner g_groundDebrisShape2[12] = {
    { 64, 40, 0, 0 }, { 32, 0, 0, 0 }, { 32, 24, 0, 0 }, { 32, 48, 48, 0 }, { 48, 28, 0, 0 }, { 48, 0, 16, 0 },
    { 48, 40, 0, 0 }, { 32, 8, 0, 0 }, { 64, 28, 0, 0 }, { 64, 48, 16, 0 }, { 32, 40, 0, 0 }, { 64, 8, 48, 0 },
};

/* 0x800FF630 in DAT/ST50T.BIN */
/* 0x800FA0F4 in DAT/ST1001T.BIN */
DebrisShardCorner *g_groundDebrisShapes[3] = {
    g_groundDebrisShape0,
    g_groundDebrisShape1,
    g_groundDebrisShape2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_triangle_shards_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST1001T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST10T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST1F01T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST1F02T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST1FT.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST20T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST21T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST22T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST40T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST48T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisShape0, sizeof(g_groundDebrisShape0)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisShape1, sizeof(g_groundDebrisShape1)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisShape2, sizeof(g_groundDebrisShape2)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisShapes, sizeof(g_groundDebrisShapes)},
    {"DAT/ST50T.BIN", (void *)&g_groundDebrisStates, sizeof(g_groundDebrisStates)},
    {0},
};
