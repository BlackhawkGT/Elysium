#include "callback_adapters.h"
#include "player.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "bal_kacche_trigger.h"
#include "collision_shape.h"
#include "scalar_types.h"

/* 0x80107214 in DAT/ST28T.BIN */
/* The default list holds no map pieces. */
uint8_t g_noLavaSmokeMapPieces[1] = { 0 };

/* 0x80107218 in DAT/ST28T.BIN */
uint8_t g_saulKadaRuinsCLavaSmokeMapPieces1[24] = {
    22,   0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x1d, 0x1e, 0x1f,
    0x20, 0x21, 0x22, 0x23, 0x28, 0x30, 0x3a, 0x3b, 0x40, 0x41, 0x42, 0,
};

/* 0x80107230 in DAT/ST28T.BIN */
uint8_t g_lavaSmokeMapPieces2[16] = {
    14, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0x11, 0x12, 0,
};

/* 0x80107240 in DAT/ST28T.BIN */
uint8_t g_lavaSmokeMapPieces3[12] = {
    8, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1f, 0, 0, 0,
};

/* 0x8010724C in DAT/ST28T.BIN */
/* The map pieces lava smoke can rise from, for each spawn setting: a count, then the piece numbers. */
uint8_t *g_lavaSmokeMapPieceLists[4] = {
    g_noLavaSmokeMapPieces,
    g_saulKadaRuinsCLavaSmokeMapPieces1,
    g_lavaSmokeMapPieces2,
    g_lavaSmokeMapPieces3,
};

/* 0x801072E8 in DAT/ST28T.BIN */
FlaggedEntitySpawn g_balKaccheAreaTriggerSpawns0[3] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 1, 0, { 0, 0, 0, 0 }, -1184, -672, 512, 3072, 3 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 1, 0, { 0, 0, 0, 0 }, -1184, -864, 1536, 3072, 4 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 1, 0, { 0, 0, 0, 0 }, -1888, -864, 1536, 1024, 5 },
};

/* 0x80107330 in DAT/ST28T.BIN */
FlaggedEntitySpawn g_balKaccheAreaTriggerSpawns1[2] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 1, 0, { 0, 0, 0, 0 }, 2208, -344, 752, 1024, 4 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 1, 0, { 0, 0, 0, 0 }, 2912, -488, 1184, 3072, 5 },
};

/* 0x80107360 in DAT/ST28T.BIN */
FlaggedEntitySpawn *g_balKaccheAreaTriggerSpawnLists[2] = {
    g_balKaccheAreaTriggerSpawns0,
    g_balKaccheAreaTriggerSpawns1,
};

/* 0x80107368 in DAT/ST28T.BIN */
/* Shaped like the stay areas in g_balKaccheTriggerAreas. */
CellArea g_unusedBalKaccheAreaTriggerArea = { -4, 2, 2, 1 };

/* 0x80071528 */
int16_t g_waveFightSpawnSpots[8] = {
    -3328, 768, 3328, 768, 3328, -3840, -3328, -3840,
};

/* 0x80071538 */
int16_t g_keptActorSpawnSpots[8] = {
    -3328, 768, 3328, 768, 3328, -3840, -3328, -3840,
};

/* 0x80100F9C in DAT/ST27T.BIN */
CollisionShape g_saulKadaRuinsLavaSmokeFloorTestShape = { -16, 16, -16, 16, -16, 16 };

/* 0x80100FB4 in DAT/ST27T.BIN */
int16_t g_saulKadaRuinsLavaSmokeSpawnDistances[4] = {
    600,
    1600,
    2600,
    3600,
};

/* 0x80100FBC in DAT/ST27T.BIN */
int16_t g_saulKadaRuinsLavaSmokeSpawnHeadings[4] = {
    2048,
    2304,
    1792,
    2048,
};

/* 0x80100FC4 in DAT/ST27T.BIN */
int16_t g_saulKadaRuinsLavaSmokeFallHeights[5] = {
    -62,
    -64,
    0,
    -1,
    0,
};

/* 0x80107378 in DAT/ST28T.BIN */
BalKaccheTriggerAreas g_balKaccheTriggerAreas[2] = {
    { { -4, -2, 2, 5 }, { -4, -7, 2, 1 }, { -4, 6, 2, 1 } },
    { { 4, -2, 2, 4 }, { 4, -4, 2, 1 }, { 4, -4, 2, 1 } },
};

/* 0x800F5704 in DAT/ST21T.BIN */
uint8_t g_watchedMapPieceCells[13][2] = {
    { 58, 60 }, { 59, 66 }, { 64, 70 }, { 70, 77 }, { 77, 61 }, { 76, 59 }, { 51, 54 },
    { 59, 60 }, { 62, 83 }, { 66, 54 }, { 75, 56 }, { 75, 82 }, { 88, 62 },
};

/* 0x800F571E in DAT/ST21T.BIN - unused bytes */
uint16_t g_watchedMapPieceCellsPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_area_controllers_data[] = {
    {"DAT/ST21T.BIN", (void *)&g_watchedMapPieceCells, sizeof(g_watchedMapPieceCells)},
    {"DAT/ST21T.BIN", (void *)&g_watchedMapPieceCellsPadding, sizeof(g_watchedMapPieceCellsPadding)},
    {"DAT/ST22T.BIN", (void *)&g_watchedMapPieceCells, sizeof(g_watchedMapPieceCells)},
    {"DAT/ST22T.BIN", (void *)&g_watchedMapPieceCellsPadding, sizeof(g_watchedMapPieceCellsPadding)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFallHeights, sizeof(g_saulKadaRuinsLavaSmokeFallHeights)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFloorTestShape, sizeof(g_saulKadaRuinsLavaSmokeFloorTestShape)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnDistances, sizeof(g_saulKadaRuinsLavaSmokeSpawnDistances)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnHeadings, sizeof(g_saulKadaRuinsLavaSmokeSpawnHeadings)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheAreaTriggerSpawnLists, sizeof(g_balKaccheAreaTriggerSpawnLists)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheAreaTriggerSpawns0, sizeof(g_balKaccheAreaTriggerSpawns0)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheAreaTriggerSpawns1, sizeof(g_balKaccheAreaTriggerSpawns1)},
    {"DAT/ST28T.BIN", (void *)&g_balKaccheTriggerAreas, sizeof(g_balKaccheTriggerAreas)},
    {"DAT/ST28T.BIN", (void *)&g_lavaSmokeMapPieceLists, sizeof(g_lavaSmokeMapPieceLists)},
    {"DAT/ST28T.BIN", (void *)&g_lavaSmokeMapPieces2, sizeof(g_lavaSmokeMapPieces2)},
    {"DAT/ST28T.BIN", (void *)&g_lavaSmokeMapPieces3, sizeof(g_lavaSmokeMapPieces3)},
    {"DAT/ST28T.BIN", (void *)&g_noLavaSmokeMapPieces, sizeof(g_noLavaSmokeMapPieces)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCLavaSmokeMapPieces1, sizeof(g_saulKadaRuinsCLavaSmokeMapPieces1)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFallHeights, sizeof(g_saulKadaRuinsLavaSmokeFallHeights)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFloorTestShape, sizeof(g_saulKadaRuinsLavaSmokeFloorTestShape)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnDistances, sizeof(g_saulKadaRuinsLavaSmokeSpawnDistances)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnHeadings, sizeof(g_saulKadaRuinsLavaSmokeSpawnHeadings)},
    {"DAT/ST28T.BIN", (void *)&g_unusedBalKaccheAreaTriggerArea, sizeof(g_unusedBalKaccheAreaTriggerArea)},
    {"DAT/ST3302T.BIN", (void *)&g_lavaSmokeMapPieceLists, sizeof(g_lavaSmokeMapPieceLists)},
    {"DAT/ST3302T.BIN", (void *)&g_lavaSmokeMapPieces2, sizeof(g_lavaSmokeMapPieces2)},
    {"DAT/ST3302T.BIN", (void *)&g_lavaSmokeMapPieces3, sizeof(g_lavaSmokeMapPieces3)},
    {"DAT/ST3302T.BIN", (void *)&g_noLavaSmokeMapPieces, sizeof(g_noLavaSmokeMapPieces)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsCLavaSmokeMapPieces1, sizeof(g_saulKadaRuinsCLavaSmokeMapPieces1)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFallHeights, sizeof(g_saulKadaRuinsLavaSmokeFallHeights)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFloorTestShape, sizeof(g_saulKadaRuinsLavaSmokeFloorTestShape)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnDistances, sizeof(g_saulKadaRuinsLavaSmokeSpawnDistances)},
    {"DAT/ST3302T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnHeadings, sizeof(g_saulKadaRuinsLavaSmokeSpawnHeadings)},
    {"DAT/ST33T.BIN", (void *)&g_lavaSmokeMapPieceLists, sizeof(g_lavaSmokeMapPieceLists)},
    {"DAT/ST33T.BIN", (void *)&g_lavaSmokeMapPieces2, sizeof(g_lavaSmokeMapPieces2)},
    {"DAT/ST33T.BIN", (void *)&g_lavaSmokeMapPieces3, sizeof(g_lavaSmokeMapPieces3)},
    {"DAT/ST33T.BIN", (void *)&g_noLavaSmokeMapPieces, sizeof(g_noLavaSmokeMapPieces)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsCLavaSmokeMapPieces1, sizeof(g_saulKadaRuinsCLavaSmokeMapPieces1)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFallHeights, sizeof(g_saulKadaRuinsLavaSmokeFallHeights)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFloorTestShape, sizeof(g_saulKadaRuinsLavaSmokeFloorTestShape)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnDistances, sizeof(g_saulKadaRuinsLavaSmokeSpawnDistances)},
    {"DAT/ST33T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnHeadings, sizeof(g_saulKadaRuinsLavaSmokeSpawnHeadings)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFallHeights, sizeof(g_saulKadaRuinsLavaSmokeFallHeights)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsLavaSmokeFloorTestShape, sizeof(g_saulKadaRuinsLavaSmokeFloorTestShape)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnDistances, sizeof(g_saulKadaRuinsLavaSmokeSpawnDistances)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsLavaSmokeSpawnHeadings, sizeof(g_saulKadaRuinsLavaSmokeSpawnHeadings)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheAreaTriggerSpawnLists, sizeof(g_balKaccheAreaTriggerSpawnLists)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheAreaTriggerSpawns0, sizeof(g_balKaccheAreaTriggerSpawns0)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheAreaTriggerSpawns1, sizeof(g_balKaccheAreaTriggerSpawns1)},
    {"DAT/ST55T.BIN", (void *)&g_balKaccheTriggerAreas, sizeof(g_balKaccheTriggerAreas)},
    {"DAT/ST55T.BIN", (void *)&g_unusedBalKaccheAreaTriggerArea, sizeof(g_unusedBalKaccheAreaTriggerArea)},
    {0},
};
