#include "bal_kacche_trigger.h"
#include "callback_adapters.h"
#include "collision_shape.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "player.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "stage_spawner_data.h"
#include "stage_tables.h"
#include "state_tables.h"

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

/* 0x80100C28 */
EntitySpawn g_enemyRespawnerList0[5] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 255, 128, 239 }, -512, -1, -4224, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 2, 0, 243 }, 1024, -1, -3328, 1024 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 1, 0, 1 }, 512, -1, 0, 3072 },
    /* 3 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 252, 0, 10 }, -896, -1, 2816, 0 },
    /* 4 */ { LIST_END },
};

/* 0x80100C8C */
EntitySpawn g_enemyRespawnerList1[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 249, 128, 4 }, -1792, -1, 256, 2048 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 244, 0, 4 }, -2560, -1, 0, 2048 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 247, 128, 10 }, -2560, -1, 3072, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100CDC */
EntitySpawn g_enemyRespawnerList2[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 242, 128, 8 }, -3328, -1, 2816, 0 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 241, 128, 6 }, -3840, -1, 1408, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 235, 0, 255 }, -5888, -1, -256, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100D2C */
EntitySpawn g_enemyRespawnerList3[3] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 236, 128, 1 }, -5632, -1, 384, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 240, 0, 2 }, -3840, -1, 512, 1024 },
    /* 2 */ { LIST_END },
};

/* 0x80100D68 */
EntitySpawn g_enemyRespawnerList4[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 249, 128, 0 }, -1792, -1, 0, 1024 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 253, 0, 9 }, -768, -1, 2560, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 2, 0, 1 }, 256, -1, 256, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100DB8 */
EntitySpawn g_enemyRespawnerList5[7] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 1, 0, 251 }, 256, -1, -1280, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 254, 0, 247 }, -512, -1, -2048, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 9, 0, 245 }, 2304, -1, -3072, 2048 },
    /* 3 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 13, 0, 246 }, 3328, -1, -3072, 2048 },
    /* 4 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 4, 0, 242 }, 1280, -1, -3584, 1024 },
    /* 5 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 6, 0, 241 }, 1792, -1, -3584, 1024 },
    /* 6 */ { LIST_END },
};

/* 0x80100E44 */
EntitySpawn *g_enemyRespawnerLists[6] = {
    g_enemyRespawnerList0, g_enemyRespawnerList1, g_enemyRespawnerList2,
    g_enemyRespawnerList3, g_enemyRespawnerList4, g_enemyRespawnerList5,
};

/* 0x80103A84 */
EntitySpawn g_calbaniaBaseFrontTwoActorSpawns[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x43, 0, 0, 0, { 0, 0, 0, 0 }, -4056, -699, -2134, 3072 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x43, 0, 1, 0, { 0, 0, 0, 0 }, -4094, -683, -1484, 3072 },
};

void SaulKadaRuinsLavaSmoke_SpawnAroundPlayer(SmallEntity *self);
void SaulKadaRuinsLavaSmoke_SaulKadaRuinsB_SpawnAroundPlayer(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);
void MirumijeeAmbushSpawner_Init(SmallEntity *self);
void MirumijeeAmbushSpawner_SpawnActorByPlayerAngle(SmallEntity *self);

/* 0x80100FA8 in DAT/ST27T.BIN */
SmallEntityFunc g_saulKadaRuinsLavaSmokeStates[] = {
    SaulKadaRuinsLavaSmoke_Init,
    SaulKadaRuinsLavaSmoke_SpawnAroundPlayer,
    DespawnSmallEntity,
};

SmallEntityFunc g_saulKadaRuinsBSaulKadaRuinsLavaSmokeStates[] = {
    SaulKadaRuinsLavaSmoke_Init,
    SaulKadaRuinsLavaSmoke_SaulKadaRuinsB_SpawnAroundPlayer,
    DespawnSmallEntity,
};

/* 0x8010835C in DAT/ST12T.BIN */
SmallEntityFunc g_mirumijeeAmbushSpawnerStates[] = {
    MirumijeeAmbushSpawner_Init,
    MirumijeeAmbushSpawner_SpawnActorByPlayerAngle,
    DespawnSmallEntity,
};

void DrillBonBattleSetup_SetupWaveFight(SmallEntity *self);
void KeepSixActorsSpawned(SmallEntity *spawner);

/* JP 0x8007151C; US 0x8007128C in the main program */
SmallEntityFunc g_drillBonBattleSetupStates[] = {
    DrillBonBattleSetup_SetupWaveFight,
    KeepSixActorsSpawned,
    DespawnSmallEntity,
};

void BalKaccheAreaTrigger_Init(SmallEntity *self);
void BalKaccheAreaTrigger_WatchCellArea(SmallEntity *self);

/* 0x8010736C in DAT/ST28T.BIN and DAT/ST55T.BIN */
SmallEntityFunc g_stageSmallEntityStates[] = {
    BalKaccheAreaTrigger_Init,
    BalKaccheAreaTrigger_WatchCellArea,
    DespawnSmallEntity,
};
