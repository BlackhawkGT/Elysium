#include "background_layer_data.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "race_course_callbacks.h"
#include "stage_59.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "scalar_types.h"

#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
void UpdateWeatherParticles(Model *self);


void UpdateRaceHourglass(Model *self);
void UpdateRisingSmoke(Model *self);
void UpdateScreenWave(Unit *self);

/* 0x800E9464 in DAT/ST59T.BIN */
ModelFunc g_stage59RaceHourglassSubtypes[] = {
    UpdateRaceHourglass,
};

/* 0x800E9674 in DAT/ST59T.BIN */
SmallEntityFunc g_stage59SmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateRaceCourse,
};

/* 0x800EA3FC in DAT/ST5AT.BIN */
ModelFunc g_stage5BRisingSmokeSubtypes[] = {
    UpdateWeatherParticles,
};

ModelFunc g_stage5BStage5BRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800EB1D4 */
UnitFunc g_stage5BUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateScreenWave, 0, 0, 0, 0, 0,
};

/* 0x800E93DC in DAT/ST59T.BIN */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage59EmptyActorSubtypes[1] = { 0 };

/* 0x800E93E0 in DAT/ST59T.BIN */
ActorFunc *g_stage59ActorTypes[32] = {
    /* 0x00 */ g_stage59EmptyActorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800E9460 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage59EmptyModelSubtypes[1] = { 0 };

/* 0x800E9468 in DAT/ST59T.BIN */
ModelFunc *g_stageModelTypes[99] = {
    /* 0x00 */ g_stage59EmptyModelSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x48 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x60 */ 0,
    0,
    g_stage59RaceHourglassSubtypes
};

/* 0x800E98D8 in DAT/ST59T.BIN */
GroupSpawn g_stage59SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800E98F0 in DAT/ST59T.BIN */
GroupSpawn *g_stage59SpawnGroups[1] = { g_stage59SpawnGroup0 };

/* 0x800E98F4 */
SpawnTrigger g_stage59Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800E9904 in DAT/ST59T.BIN and DAT/ST5AT.BIN */
SpawnTrigger *g_stage59SpawnTriggers[1] = {
    g_stage59Area0SpawnTriggers,
};

/* 0x800E9B14 */
PaletteFadeKey g_stage59PaletteFade0Steps[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0xC8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800E9B1C */
StagePaletteFade g_stagePaletteFadeList[1] = {
    { g_stage59PaletteFade0Steps, 0 },
};

/* 0x800E9720 */
uint32_t g_stage59Area0Sky[93] = {
    0x00E0D0B0, 0x00E0D0B0, /* band 0 */
    0x00E0D0B0, 0x00E0D0B0, /* band 1 */
    0x00E0D0B0, 0x00E0D0B0, /* band 2 */
    0x00E0D0B0, 0x00E0D0B0, /* band 3 */
    0x00E0D0B0, 0x00E0D0B0, /* band 4 */
    0x00E0D0B0, 0x00E0D0B0, /* band 5 */
    0x00E0D0B0, 0x00E0D0B0, /* band 6 */
    0x00E0D0B0, 0x00E0D0B0, /* band 7 */
    0x00E0D0B0, 0x00E0D0B0, /* band 8 */
    0x00E0D0B0, 0x00E0D0B0, /* band 9 */
    0x00E0D0B0, 0x00E0D0B0, /* band 10 */
    0x00E0D0B0, 0x00E0D0B0, /* band 11 */
    0x00E0D0B0, 0x00E0D0B0, /* band 12 */
    0x00E0D0B0, 0x00E0D0B0, /* band 13 */
    0x00E0D0B0, 0x00E0D0B0, /* band 14 */
    0x00E0D0B0, 0x00E0D0B0, /* band 15 */
    0x00E0D0B0, 0x00E0D0B0, /* band 16 */
    0x00E0D0B0, 0x00E0D0B0, /* band 17 */
    0x00E0D0B0, 0x00E0D0B0, /* band 18 */
    0x00E0D0B0, 0x00E0D0B0, /* band 19 */
    0x00E0D0B0, 0x00E0D0B0, /* band 20 */
    0x00E0D0B0, 0x00508098, /* band 21 */
    0x00508098, 0x00508098, /* band 22 */
    0x00508098, 0x00508098, /* band 23 */
    0x00508098, 0x00508098, /* band 24 */
    0x00508098, 0x00508098, /* band 25 */
    0x00508098, 0x00508098, /* band 26 */
    0x00508098, 0x00508098, /* band 27 */
    0x00508098, 0x00508098, /* band 28 */
    0x00508098, 0x00508098, /* band 29 */
    0x00508098, 0x00508098, /* band 30 */
    0x00508098, 0x00508098, /* band 31 */
    0x00508098, 0x00508098, /* band 32 */
    0x00508098, 0x00508098, /* band 33 */
    0x00508098, 0x00508098, /* band 34 */
    0x00508098, 0x00508098, /* band 35 */
    0x00508098, 0x00508098, /* band 36 */
    0x00508098, 0x00508098, /* band 37 */
    0x00508098, 0x00508098, /* band 38 */
    0x00508098, 0x00508098, /* band 39 */
    0x00508098, 0x00508098, /* band 40 */
    0x00508098, 0x00508098, /* band 41 */
    0x00508098, 0x00508098, /* band 42 */
    0x00508098, 0x00508098, /* band 43 */
    0x00508098, 0x00508098, /* band 44 */
    0x00508098, 0x00508098, /* band 45 */
    0xFFFFFFFF              /* end */
};

/* 0x800E9894 */
uint32_t *g_stage59Backdrops[1] = { g_stage59Area0Sky };

/* clang-format off */
/* 0x800E9898 */
EntitySpawn g_stage59Area0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3152, -657, -7936, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 },     0,    0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800E98D4 */
EntitySpawn *g_stage59AreaEntities[1] = { g_stage59Area0Entities };

/* 0x800E9908 */
AreaDoor g_stage59Area0Doors[1] = {
    { LIST_END },
};

/* 0x800E9920 */
AreaDoor *g_stage59AreaDoors[1] = {
    g_stage59Area0Doors,
};

/* 0x800E95F4 */
SceneObjectFunc g_emptyObjectTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800E9634 in DAT/ST59T.BIN */
UnitFunc g_stage59UnitTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800E971C */
BackgroundLayerSettings **g_stage59BackgroundLayers[] = {
    0,
};

/* 0x800E9924 */
EventSceneStepFunc g_stage59EmptyEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800E9964 */
AreaCamera g_stage59AreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800E9970 */
MapTileTextures g_stage59MapTileTextures = {
    { { 0x00, 0x20, 0x1F, 0x20 }, { 0x20, 0x20, 0x3F, 0x20 }, { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 },
      { 0x80, 0x20, 0x9F, 0x20 }, { 0x00, 0x60, 0x1F, 0x60 }, { 0x20, 0x60, 0x3F, 0x60 }, { 0x40, 0x60, 0x5F, 0x60 },
      { 0x60, 0x60, 0x7F, 0x60 }, { 0x80, 0x60, 0x9F, 0x60 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x00, 0xC0, 0x1F, 0xC0 },
      { 0x20, 0xC0, 0x3F, 0xC0 }, { 0x40, 0xC0, 0x5F, 0xC0 }, { 0x60, 0xC0, 0x7F, 0xC0 }, { 0x80, 0xC0, 0x9F, 0xC0 },
      { 0xA0, 0xC0, 0xBF, 0xC0 }, { 0xC0, 0xC0, 0xDF, 0xC0 }, { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xC0, 0xE0, 0xDF, 0xE0 },
      { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xE0, 0x80, 0xFF, 0x80 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x01, 0x05, 0x04, 0x04 }, { 0x02, 0x04, 0x04, 0x04 }, { 0x00, 0x03, 0x03, 0x02 },
      { 0x04, 0x04, 0x04, 0x04 }, { 0x11, 0x11, 0x11, 0x11 }, { 0x13, 0x53, 0xD3, 0x93 }, { 0x10, 0x10, 0x16, 0x12 },
      { 0x15, 0x14, 0x14, 0x11 }, { 0x10, 0x10, 0x10, 0x15 }, { 0x20, 0x20, 0x21, 0x21 }, { 0x28, 0x68, 0x29, 0xA9 },
      { 0x28, 0x69, 0x29, 0x2B }, { 0x29, 0x2B, 0x29, 0xAB }, { 0x2B, 0x2B, 0x2B, 0xAB }, { 0x2A, 0x2B, 0x2B, 0x2B },
      { 0x2A, 0xA9, 0x2B, 0xA9 }, { 0xAB, 0xA9, 0xEA, 0xA9 }, { 0x29, 0xA9, 0x29, 0xA9 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x11, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x11, 0x11, 0x11, 0x30 }, { 0x30, 0x31, 0x31, 0x32 }, { 0x32, 0x35, 0x35, 0x35 }, { 0x35, 0x38, 0x35, 0x35 },
      { 0x11, 0x11, 0x36, 0x11 }, { 0x37, 0x36, 0x38, 0x37 }, { 0x35, 0x35, 0x35, 0x35 }, { 0x27, 0x27, 0x27, 0x67 } }
};

/* 0x800E9A70 */
uint32_t g_stage59FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800E9AF0 */
MapRenderSettings g_stage59AreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_59_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_emptyObjectTypes, sizeof(g_emptyObjectTypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59ActorTypes, sizeof(g_stage59ActorTypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59Area0Doors, sizeof(g_stage59Area0Doors)},
    {"DAT/ST59T.BIN", (void *)&g_stage59Area0Entities, sizeof(g_stage59Area0Entities)},
    {"DAT/ST59T.BIN", (void *)&g_stage59Area0Sky, sizeof(g_stage59Area0Sky)},
    {"DAT/ST59T.BIN", (void *)&g_stage59Area0SpawnTriggers, sizeof(g_stage59Area0SpawnTriggers)},
    {"DAT/ST59T.BIN", (void *)&g_stage59AreaCameras, sizeof(g_stage59AreaCameras)},
    {"DAT/ST59T.BIN", (void *)&g_stage59AreaDoors, sizeof(g_stage59AreaDoors)},
    {"DAT/ST59T.BIN", (void *)&g_stage59AreaDrawSettings, sizeof(g_stage59AreaDrawSettings)},
    {"DAT/ST59T.BIN", (void *)&g_stage59AreaEntities, sizeof(g_stage59AreaEntities)},
    {"DAT/ST59T.BIN", (void *)&g_stage59Backdrops, sizeof(g_stage59Backdrops)},
    {"DAT/ST59T.BIN", (void *)&g_stage59BackgroundLayers, sizeof(g_stage59BackgroundLayers)},
    {"DAT/ST59T.BIN", (void *)&g_stage59EmptyActorSubtypes, sizeof(g_stage59EmptyActorSubtypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59EmptyEventScenes, sizeof(g_stage59EmptyEventScenes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59EmptyModelSubtypes, sizeof(g_stage59EmptyModelSubtypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59FogLevels, sizeof(g_stage59FogLevels)},
    {"DAT/ST59T.BIN", (void *)&g_stage59MapTileTextures, sizeof(g_stage59MapTileTextures)},
    {"DAT/ST59T.BIN", (void *)&g_stage59PaletteFade0Steps, sizeof(g_stage59PaletteFade0Steps)},
    {"DAT/ST59T.BIN", (void *)&g_stage59RaceHourglassSubtypes, sizeof(g_stage59RaceHourglassSubtypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59SmallTypes, sizeof(g_stage59SmallTypes)},
    {"DAT/ST59T.BIN", (void *)&g_stage59SpawnGroup0, sizeof(g_stage59SpawnGroup0)},
    {"DAT/ST59T.BIN", (void *)&g_stage59SpawnGroups, sizeof(g_stage59SpawnGroups)},
    {"DAT/ST59T.BIN", (void *)&g_stage59SpawnTriggers, sizeof(g_stage59SpawnTriggers)},
    {"DAT/ST59T.BIN", (void *)&g_stage59UnitTypes, sizeof(g_stage59UnitTypes)},
    {"DAT/ST59T.BIN", (void *)&g_stageModelTypes, sizeof(g_stageModelTypes)},
    {"DAT/ST59T.BIN", (void *)&g_stagePaletteFadeList, sizeof(g_stagePaletteFadeList)},
    {"DAT/ST5AT.BIN", (void *)&g_emptyObjectTypes, sizeof(g_emptyObjectTypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59ActorTypes, sizeof(g_stage59ActorTypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59Area0SpawnTriggers, sizeof(g_stage59Area0SpawnTriggers)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59EmptyActorSubtypes, sizeof(g_stage59EmptyActorSubtypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59RaceHourglassSubtypes, sizeof(g_stage59RaceHourglassSubtypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59SmallTypes, sizeof(g_stage59SmallTypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59SpawnGroup0, sizeof(g_stage59SpawnGroup0)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59SpawnGroups, sizeof(g_stage59SpawnGroups)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59SpawnTriggers, sizeof(g_stage59SpawnTriggers)},
    {"DAT/ST5AT.BIN", (void *)&g_stage59UnitTypes, sizeof(g_stage59UnitTypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage5BRisingSmokeSubtypes, sizeof(g_stage5BRisingSmokeSubtypes)},
    {"DAT/ST5BT.BIN", (void *)&g_emptyObjectTypes, sizeof(g_emptyObjectTypes)},
    {"DAT/ST5BT.BIN", (void *)&g_stage59RaceHourglassSubtypes, sizeof(g_stage59RaceHourglassSubtypes)},
    {"DAT/ST5BT.BIN", (void *)&g_stage5BStage5BRisingSmokeSubtypes, sizeof(g_stage5BStage5BRisingSmokeSubtypes)},
    {"DAT/ST5BT.BIN", (void *)&g_stage5BUnitTypes, sizeof(g_stage5BUnitTypes)},
    {0},
};
