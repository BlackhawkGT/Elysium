#include "background_layer_data.h"
#include "callback_adapters.h"
#include "game_globals.h"
#include "game_functions.h"
#include "entity.h"
#include "area_signal.h"
#include "stage_tables.h"
#include "handler_tables.h"

#include "player.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "entity_spawn.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "scalar_types.h"
/* 0x800EA940 */
AreaDoor g_stage5AArea0Doors[1] = {
    { LIST_END },
};

/* 0x800EA958 */
AreaDoor *g_stage5AAreaDoors[1] = { g_stage5AArea0Doors };

/* 0x800EA95C */
EventSceneStepFunc g_stage5AEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EA6BC */
uint32_t g_stage5AArea0Sky[97] = {
    0x00B8B0B0, 0x00B8B0B0, /* band 0 */
    0x00B8B0B0, 0x00B8B0B0, /* band 1 */
    0x00B8B0B0, 0x00B8B0B0, /* band 2 */
    0x00B8B0B0, 0x00B8B0B0, /* band 3 */
    0x00B8B0B0, 0x00B8B0B0, /* band 4 */
    0x00B8B0B0, 0x00B8B0B0, /* band 5 */
    0x00B8B0B0, 0x00B8B0B0, /* band 6 */
    0x00B8B0B0, 0x00B8B0B0, /* band 7 */
    0x00B8B0B0, 0x00B8B0B0, /* band 8 */
    0x00B8B0B0, 0x00B8B0B0, /* band 9 */
    0x00B8B0B0, 0x00B8B0B0, /* band 10 */
    0x00B8B0B0, 0x00B8B0B0, /* band 11 */
    0x00B8B0B0, 0x00B8B0B0, /* band 12 */
    0x00B8B0B0, 0x00B8B0B0, /* band 13 */
    0x00B8B0B0, 0x00B8B0B0, /* band 14 */
    0x00B8B0B0, 0x00B8B0B0, /* band 15 */
    0x00B8B0B0, 0x00B8B0B0, /* band 16 */
    0x00B8B0B0, 0x00B8B0B0, /* band 17 */
    0x00B8B0B0, 0x00B8B0B0, /* band 18 */
    0x00B8B0B0, 0x00B8B0B0, /* band 19 */
    0x00B8B0B0, 0x00B8B0B0, /* band 20 */
    0x00B8B0B0, 0x00B8B0B0, /* band 21 */
    0x00B8B0B0, 0x00B8B0B0, /* band 22 */
    0x00B8B0B0, 0x00B8B0B0, /* band 23 */
    0x00B8B0B0, 0x00B8B0B0, /* band 24 */
    0x00B8B0B0, 0x00B8B0B0, /* band 25 */
    0x00B8B0B0, 0x00B8B0B0, /* band 26 */
    0x00B8B0B0, 0x00B8B0B0, /* band 27 */
    0x00B8B0B0, 0x00B8B0B0, /* band 28 */
    0x00B8B0B0, 0x00B8B0B0, /* band 29 */
    0x00B8B0B0, 0x00B8B0B0, /* band 30 */
    0x00B8B0B0, 0x00B8B0B0, /* band 31 */
    0x00B8B0B0, 0x00B8B0B0, /* band 32 */
    0x00B8B0B0, 0x00B8B0B0, /* band 33 */
    0x00B8B0B0, 0x00B8B0B0, /* band 34 */
    0x00B8B0B0, 0x00B8B0B0, /* band 35 */
    0x00B8B0B0, 0x00B8B0B0, /* band 36 */
    0x00B8B0B0, 0x00B8B0B0, /* band 37 */
    0x00B8B0B0, 0x00B8B0B0, /* band 38 */
    0x00B8B0B0, 0x00B8B0B0, /* band 39 */
    0x00B8B0B0, 0x00B8B0B0, /* band 40 */
    0x00B8B0B0, 0x00B8B0B0, /* band 41 */
    0x00B8B0B0, 0x00B8B0B0, /* band 42 */
    0x00B8B0B0, 0x00B8B0B0, /* band 43 */
    0x00B8B0B0, 0x00B8B0B0, /* band 44 */
    0x00B8B0B0, 0x00B8B0B0, /* band 45 */
    0x00B8B0B0, 0x00B8B0B0, /* band 46 */
    0x00B8B0B0, 0x00B8B0B0, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800EA840 */
uint32_t *g_stage5ABackdrops[1] = {
    g_stage5AArea0Sky,
};

/* clang-format off */
/* 0x800EA844 */
EntitySpawn g_stage5AArea0Entities[10] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3152, -305, -9984, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 7, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 9, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 }, 0, -1, 0, 0 }, /* weather particles */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EA90C */
EntitySpawn *g_stage5AAreaEntities[1] = {
    g_stage5AArea0Entities,
};

extern ModelFunc g_stage5AEmptyModelSubtypes[];
extern ModelFunc g_stage5BRisingSmokeSubtypes[];
extern ModelFunc g_stage5BStage5BRisingSmokeSubtypes[];
extern ModelFunc g_stage59RaceHourglassSubtypes[];

/* 0x800EA404 */
ModelFunc *g_stage5AStageModelTypes[] = {
    g_stage5AEmptyModelSubtypes,
    0,
    g_stage5BRisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage59RaceHourglassSubtypes,
};

/* 0x800EAB4C */
PaletteFadeKey g_stage5APaletteFade0Steps[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EAB54 */
StagePaletteFade g_stage5AStagePaletteFadeList[1] = {
    { g_stage5APaletteFade0Steps, 0 },
};

/* 0x800EA3F8 */
ModelFunc g_stage5AEmptyModelSubtypes[1] = { 0 };

/* 0x800EA590 */
extern SceneObjectFunc g_emptyObjectTypes[16];

/* 0x800EA6B8 */
BackgroundLayerSettings **g_stage5ABackgroundLayers[] = {
    0,
};

/* 0x800EA99C */
AreaCamera g_stage5AAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EA9A8 */
MapTileTextures g_stage5AMapTileTextures = {
    { { 0x60, 0x00, 0x7F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x00, 0x40, 0x1F, 0x40 }, { 0x20, 0x40, 0x3F, 0x40 },
      { 0x40, 0x40, 0x5F, 0x40 }, { 0x40, 0x60, 0x5F, 0x60 }, { 0x00, 0x60, 0x1F, 0x60 }, { 0x20, 0x60, 0x3F, 0x60 },
      { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0xC0, 0x1F, 0xC0 }, { 0x20, 0xC0, 0x3F, 0xC0 }, { 0x40, 0xC0, 0x5F, 0xC0 },
      { 0x60, 0xC0, 0x7F, 0xC0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0xA0, 0xC0, 0xBF, 0xC0 }, { 0xC0, 0xC0, 0xDF, 0xC0 },
      { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0xE0, 0xE0, 0xFF, 0xE0 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xC0, 0xE0, 0xDF, 0xE0 },
      { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xE0, 0x80, 0xFF, 0x80 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x8A, 0x02, 0x82, 0x0A }, { 0x04, 0x05, 0x0C, 0x0D }, { 0x06, 0x07, 0x0C, 0x0D },
      { 0x04, 0x05, 0x0E, 0x0F }, { 0x00, 0x14, 0x1C, 0x1E }, { 0x15, 0x13, 0x1B, 0x09 }, { 0x15, 0x16, 0x0C, 0x1E },
      { 0x20, 0x20, 0x08, 0x09 }, { 0x28, 0x68, 0x29, 0xA9 }, { 0x28, 0x69, 0x29, 0x2B }, { 0x29, 0x2B, 0x29, 0x2B },
      { 0x2B, 0x2B, 0x2B, 0x2B }, { 0x2A, 0x2B, 0x2B, 0x2B }, { 0x2A, 0xA9, 0x2B, 0xA9 }, { 0x2B, 0xA9, 0xEA, 0xA9 },
      { 0x29, 0xA9, 0x29, 0xA9 }, { 0x5F, 0x35, 0x3C, 0x3D }, { 0x36, 0x36, 0x3E, 0x3E }, { 0x2F, 0x2F, 0x2F, 0x2F },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x11, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x11, 0x11, 0x11, 0x30 }, { 0x30, 0x31, 0x31, 0x32 }, { 0x32, 0x35, 0x35, 0x35 }, { 0x35, 0x38, 0x35, 0x35 },
      { 0x11, 0x11, 0x36, 0x11 }, { 0x37, 0x36, 0x38, 0x37 }, { 0x35, 0x35, 0x35, 0x35 }, { 0x27, 0x27, 0x27, 0x67 } },
};

/* 0x800EAAA8 */
uint32_t g_stage5AFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800EAB28 */
MapRenderSettings g_stage5AAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3072, 1536, 768 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_5a_data[] = {
    {"DAT/ST5AT.BIN", (void *)&g_stage5AStageModelTypes, sizeof(g_stage5AStageModelTypes)},
    {"DAT/ST5AT.BIN", (void *)&g_stage5AStagePaletteFadeList, sizeof(g_stage5AStagePaletteFadeList)},
    {0},
};
