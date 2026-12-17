#include "background_layer_data.h"
#include "race_course_callbacks.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "scalar_types.h"
#include "handler_tables.h"
#include "stage_palette_fades.h"

#include "callback_adapters.h"
#include "game_globals.h"
#include "game_functions.h"
#include "entity.h"
#include "area_signal.h"
#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
void UpdateSunLensFlare(SmallEntity *self);
void AnimateDesertTexture(SmallEntity *animator);
void UpdateQuicksandPit(SmallEntity *self);

/* 0x800EB214 */
SmallEntityFunc g_stage5BSmallTypes[] = {
    0,
    UpdateSunLensFlare,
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
    AnimateDesertTexture,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateQuicksandPit,
    0,
    0,
    0,
    0,
    0,
    UpdateRaceCourse,
};

extern ActorFunc g_stage5BEmptyActorSubtypes[];
extern ModelFunc g_stage5BEmptyModelSubtypes[];
extern ModelFunc g_stage5BStage5BRisingSmokeSubtypes[];
extern ModelFunc g_stage59RaceHourglassSubtypes[];
extern GroupSpawn g_stage5BSpawnGroup0[];

/* 0x800EB530 */
SpawnTrigger g_stage5BArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EAF7C */
ActorFunc *g_stage5BActorTypes[32] = {
    g_stage5BEmptyActorSubtypes,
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
};

/* 0x800EB008 */
ModelFunc *g_stage5BModelTypes[99] = {
    g_stage5BEmptyModelSubtypes,
    0,
    0,
    g_stage5BStage5BRisingSmokeSubtypes,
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

/* 0x800EB52C */
GroupSpawn *g_stage5BSpawnGroups[1] = {
    g_stage5BSpawnGroup0,
};

/* 0x800EB540 */
SpawnTrigger *g_stage5BSpawnTriggers[1] = {
    g_stage5BArea0SpawnTriggers,
};

/* 0x800EB750 */
PaletteFadeKey g_stage5BPaletteFade0Steps[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EB758 */
StagePaletteFade g_stage5BPaletteFades[1] = {
    { g_stage5BPaletteFade0Steps, 0 },
};

/* 0x800EB2C0 */
uint32_t g_stage5BArea0Sky[97] = {
    0x00F89870, 0x00F89870, /* band 0 */
    0x00F89870, 0x00F89870, /* band 1 */
    0x00F89870, 0x00F89870, /* band 2 */
    0x00F89870, 0x00F89870, /* band 3 */
    0x00F89870, 0x00F89870, /* band 4 */
    0x00F89870, 0x00F89870, /* band 5 */
    0x00F89870, 0x00F89870, /* band 6 */
    0x00F89870, 0x00F89870, /* band 7 */
    0x00F89870, 0x00F89870, /* band 8 */
    0x00F89870, 0x00F89870, /* band 9 */
    0x00F89870, 0x00F89870, /* band 10 */
    0x00F89870, 0x00F89870, /* band 11 */
    0x00F89870, 0x00F89870, /* band 12 */
    0x00F89870, 0x00F89870, /* band 13 */
    0x00F89870, 0x00F89870, /* band 14 */
    0x00F89870, 0x00F89870, /* band 15 */
    0x00F89870, 0x00F89870, /* band 16 */
    0x00F89870, 0x00F89870, /* band 17 */
    0x00F89870, 0x00D0AA9C, /* band 18 */
    0x00D0AA9C, 0x00A8BBC8, /* band 19 */
    0x00A8BBC8, 0x0098D0E0, /* band 20 */
    0x0098D0E0, 0x007098A8, /* band 21 */
    0x007098A8, 0x007098A8, /* band 22 */
    0x007098A8, 0x007098A8, /* band 23 */
    0x007098A8, 0x007098A8, /* band 24 */
    0x007098A8, 0x007098A8, /* band 25 */
    0x007098A8, 0x007098A8, /* band 26 */
    0x007098A8, 0x007098A8, /* band 27 */
    0x007098A8, 0x007098A8, /* band 28 */
    0x007098A8, 0x007098A8, /* band 29 */
    0x007098A8, 0x007098A8, /* band 30 */
    0x007098A8, 0x007098A8, /* band 31 */
    0x007098A8, 0x007098A8, /* band 32 */
    0x007098A8, 0x007098A8, /* band 33 */
    0x007098A8, 0x007098A8, /* band 34 */
    0x007098A8, 0x007098A8, /* band 35 */
    0x007098A8, 0x007098A8, /* band 36 */
    0x007098A8, 0x007098A8, /* band 37 */
    0x007098A8, 0x007098A8, /* band 38 */
    0x007098A8, 0x007098A8, /* band 39 */
    0x007098A8, 0x007098A8, /* band 40 */
    0x007098A8, 0x007098A8, /* band 41 */
    0x007098A8, 0x007098A8, /* band 42 */
    0x007098A8, 0x007098A8, /* band 43 */
    0x007098A8, 0x007098A8, /* band 44 */
    0x007098A8, 0x007098A8, /* band 45 */
    0x007098A8, 0x007098A8, /* band 46 */
    0x007098A8, 0x007098A8, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800EB444 */
uint32_t *g_stage5BBackdrops[1] = {
    g_stage5BArea0Sky,
};

/* clang-format off */
/* 0x800EB448 */
EntitySpawn g_stage5BArea0Entities[10] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2640, -705, -9984, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, 0x00, 0x0A, 0, 5, 0, { 128, 128, 128, 1 }, 0, 0, 0, 0 }, /* effect that does nothing */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -12288, -8192, 0 }, /* sun lens flare */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* desert texture animator */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x23, 0, 0, 0, { 0, 1, 128, 4 }, 11776, 0, -3072, 0 }, /* quicksand pit */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x23, 0, 0, 0, { 0, 1, 128, 4 }, 9216, 0, 4608, 0 }, /* quicksand pit */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x23, 0, 0, 0, { 0, 1, 128, 4 }, 4096, 0, 8192, 0 }, /* quicksand pit */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x23, 0, 0, 0, { 0, 1, 128, 4 }, -8704, 0, 3584, 0 }, /* quicksand pit */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EB510 */
EntitySpawn *g_stage5BAreaEntities[1] = {
    g_stage5BArea0Entities,
};

/* 0x800EB544 */
AreaDoor g_stage5BArea0Doors[1] = {
    { LIST_END },
};

/* 0x800EB55C */
AreaDoor *g_stage5BAreaDoors[1] = {
    g_stage5BArea0Doors,
};

/* 0x800EB5AC */
MapTileTextures g_stage5BMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0x80, 0x1F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 },
      { 0x60, 0x80, 0x7F, 0x80 }, { 0x40, 0x20, 0x5F, 0x20 }, { 0xA0, 0x00, 0xBF, 0x00 }, { 0xA0, 0x80, 0xBF, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0x00, 0xC0, 0x1F, 0xC0 }, { 0x20, 0xC0, 0x3F, 0xC0 }, { 0x40, 0xC0, 0x5F, 0xC0 },
      { 0x60, 0xC0, 0x7F, 0xC0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0xA0, 0xC0, 0xBF, 0xC0 }, { 0xC0, 0xC0, 0xDF, 0xC0 },
      { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x11, 0x14, 0x1B },
      { 0x10, 0x15, 0x1C, 0x1D }, { 0x0A, 0x0A, 0x0A, 0x0A }, { 0x03, 0x04, 0x0B, 0x0C }, { 0x00, 0x24, 0x08, 0x24 },
      { 0xA4, 0x01, 0xA4, 0x09 }, { 0x28, 0x68, 0x29, 0xA9 }, { 0x28, 0x69, 0x29, 0x2B }, { 0x29, 0x2B, 0x29, 0x2B },
      { 0x2B, 0x2B, 0x2B, 0x2B }, { 0x2A, 0x2B, 0x2B, 0x2B }, { 0x2A, 0xA9, 0x2B, 0xA9 }, { 0x2B, 0xA9, 0xEA, 0xA9 },
      { 0x29, 0xA9, 0x29, 0xA9 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EAF78 */
ActorFunc g_stage5BEmptyActorSubtypes[1] = { 0 };

/* 0x800EAFFC */
ModelFunc g_stage5BEmptyModelSubtypes[1] = { 0 };

/* 0x800EB194 */
extern SceneObjectFunc g_emptyObjectTypes[16];

/* 0x800EB2BC */
BackgroundLayerSettings **g_stage5BBackgroundLayers[] = {
    0,
};

/* 0x800EB514 */
GroupSpawn g_stage5BSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EB560 */
EventSceneStepFunc g_stage5BEmptyEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EB5A0 */
AreaCamera g_stage5BAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EB6AC */
uint32_t g_stage5BFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800EB72C */
MapRenderSettings g_stage5BAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_5b_data[] = {
    {"DAT/ST5BT.BIN", (void *)&g_stage5BEmptyEventScenes, sizeof(g_stage5BEmptyEventScenes)},
    {0},
};
