#include "background_layer_data.h"
#include "auto_nav.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "player.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "stage_palette_fades.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "texture_value_animation.h"
void RunDoorScene0(EventScene *scene);
void UpdateTownsperson(Actor *self);
void UpdateTownsperson_YosyonkeCityVariant3(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateCandleFlame_Yosyonke(Unit *self);
void StartOrUpdateSmallEntity(SmallEntity *self);
void UpdateYosyonkeB_Area0_Story0(StageEventState *state);
void UpdateYosyonkeB_GeneralStore_Story0(StageEventState *state);
void UpdateYosyonkeB_Area2_Story0(StageEventState *state);
void UpdateYosyonkeB_Area3_Story0(StageEventState *state);
void UpdatePokteVillageArea5(StageEventState *state);
void UpdatePokteVillageArea6(StageEventState *state);
void UpdatePokteVillageArea0(StageEventState *state);
void UpdatePokteVillageArea1_Story4To7(StageEventState *state);
void UpdatePokteVillageArea2_Story4To7(StageEventState *state);
void UpdatePokteVillageArea3_Story4To7(StageEventState *state);
void UpdatePokteVillageArea4_Story4To7(StageEventState *state);

/* 0x800EEE10 */
UnitFunc g_yosyonkeBUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCandleFlame_Yosyonke,
};

/* 0x800EEE90 */
SmallEntityFunc g_yosyonkeBSmallTypes[] = {
    0, 0, 0, 0, StartOrUpdateSmallEntity,
};

/* 0x800EF114 */
EventSceneStepFunc g_yosyonkeBEventScenes[] = {
    RunDoorScene0,
};

void YosyonkeB_DoNothing2(StageEventState *state);

/* 0x800EF4B0 */
StageAreaUpdate g_yosyonkeBAreaUpdatesStory0[] = {
    UpdateYosyonkeB_Area0_Story0, UpdateYosyonkeB_GeneralStore_Story0,
    UpdateYosyonkeB_Area2_Story0, UpdateYosyonkeB_Area3_Story0,
    YosyonkeB_DoNothing2,
};

/* 0x800F99E8 in DAT/ST2502T.BIN */
StageAreaUpdate g_idleAreaUpdates[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800F9A04 in DAT/ST2502T.BIN */
StageAreaUpdate g_pokteVillageAreaUpdatesStory3[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, UpdatePokteVillageArea5, UpdatePokteVillageArea6,
};

/* 0x800F9A20 in DAT/ST2502T.BIN */
StageAreaUpdate g_pokteVillageAreaUpdatesStory4To20[] = {
    UpdatePokteVillageArea0,
    UpdatePokteVillageArea1_Story4To7,
    UpdatePokteVillageArea2_Story4To7,
    UpdatePokteVillageArea3_Story4To7,
    UpdatePokteVillageArea4_Story4To7,
    DoNothing,
    DoNothing,
};

void UpdateTownsperson_YosyonkeBVariant1(Actor *self);

/* 0x800EEDEC */
ActorFunc g_yosyonkeBTownspersonSubtypes[2] = { UpdateTownsperson, UpdateTownsperson_YosyonkeBVariant1 };

/* 0x800EEDF4 */
ActorFunc *g_yosyonkeBActorTypes[1] = {
    g_yosyonkeBTownspersonSubtypes /* 0x00 */
};

/* clang-format off */
/* 0x800EEECC */
EntitySpawn g_yosyonkeBArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 384, -1, -256, 1024 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEEF4 */
EntitySpawn g_yosyonkeBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 384, -1, 256, 1024 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEF1C */
EntitySpawn g_yosyonkeBArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 864, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,   0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEF58 */
EntitySpawn g_yosyonkeBArea3StartEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -448, -1, -256, 3072 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EEF80 */
EntitySpawn g_yosyonkeBArea4StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 384, -1, 288, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x04, 0, 0, 0, { 0, 0, 0, 0 },   0, -1,   0,    0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EEFBC */
EntitySpawn *g_yosyonkeBAreaEntities[5] = { g_yosyonkeBArea0Entities, g_yosyonkeBArea1Entities,
                                            g_yosyonkeBArea2Entities, g_yosyonkeBArea3StartEntities,
                                            g_yosyonkeBArea4StartEntities };

/* clang-format off */
/* 0x800EEFD0 */
GroupSpawn g_yosyonkeBSpawnGroup0[1] = {
    { LIST_END },
};
/* clang-format on */

/* 0x800EEFE8 */
GroupSpawn *g_yosyonkeBSpawnGroups[1] = { g_yosyonkeBSpawnGroup0 };

/* 0x800EEFEC */
SpawnTrigger g_yosyonkeBAreas0To4SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* clang-format off */
/* 0x800EF010 */
AreaDoor g_yosyonkeBArea0Doors[2] = {
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 528, 0, -256, 3072 }, { -960, -257, -6400, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF040 */
AreaDoor g_yosyonkeBArea1Doors[2] = {
    { 0x00, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 520, 0, 256, 3072 }, { -960, -257, -4864, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF070 */
AreaDoor g_yosyonkeBArea2Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 0, 0, 1000, 2048 }, { -3840, -257, -5568, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF0A0 */
AreaDoor g_yosyonkeBArea3Doors[2] = {
    { 0x00, 3, 0x06, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { -584, 0, -256, 1024 }, { -2624, -257, -6912, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF0D0 */
AreaDoor g_yosyonkeBArea4Doors[2] = {
    { 0x00, 1, 0x05, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 520, 0, 288, 3072 }, { -3008, -257, -6912, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EF100 */
AreaDoor *g_yosyonkeBAreaDoors[5] = { g_yosyonkeBArea0Doors, g_yosyonkeBArea1Doors, g_yosyonkeBArea2Doors,
                                      g_yosyonkeBArea3Doors, g_yosyonkeBArea4Doors };

void UpdateYosyonkeB_Area0_Story1(StageEventState *state);
void UpdateYosyonkeB_GeneralStore_Story1(StageEventState *state);
void UpdateYosyonkeB_Area2_Story1(StageEventState *state);
void UpdateYosyonkeB_Area3_Story1(StageEventState *state);
void YosyonkeB_DoNothing(StageEventState *state);

/* clang-format off */
/* 0x800EF4C4 */
StageAreaUpdate g_yosyonkeBAreaUpdatesStory1[] = {
    UpdateYosyonkeB_Area0_Story1,
    UpdateYosyonkeB_GeneralStore_Story1,
    UpdateYosyonkeB_Area2_Story1,
    UpdateYosyonkeB_Area3_Story1,
    YosyonkeB_DoNothing,
};
/* clang-format on */

extern StageAreaUpdate g_yosyonkeBAreaUpdatesStory2To20[];

/* clang-format off */
/* 0x800EEFFC */
SpawnTrigger *g_yosyonkeBSpawnTriggers[5] = {
    g_yosyonkeBAreas0To4SpawnTriggers,
    g_yosyonkeBAreas0To4SpawnTriggers,
    g_yosyonkeBAreas0To4SpawnTriggers,
    g_yosyonkeBAreas0To4SpawnTriggers,
    g_yosyonkeBAreas0To4SpawnTriggers,
};
/* clang-format on */

/* clang-format off */
/* 0x800EF500 */
/* 0x800EF500 in DAT/ST0AT.BIN, DAT/ST2502T.BIN and DAT/ST25T.BIN */
StageAreaUpdate *g_yosyonkeBStageAreaEvents[21] = {
    g_yosyonkeBAreaUpdatesStory0,
    g_yosyonkeBAreaUpdatesStory1,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
    g_yosyonkeBAreaUpdatesStory2To20,
};
/* clang-format on */

/* clang-format off */
/* 0x800EF388 */
PaletteFadeKey g_yosyonkeBPaletteFade0Keys[9] = {
    { 0xA0, 0x00, 5, 0 },
    { 0xE0, 0x00, 5, 0 },
    { 0xE1, 0x00, 5, 0 },
    { 0xE2, 0x00, 5, 0 },
    { 0xE3, 0x00, 5, 0 },
    { 0xE4, 0x00, 5, 0 },
    { 0xE5, 0x00, 5, 0 },
    { 0xE6, 0x00, 5, 0 },
    { 0xE7, 0x00, 5, PALETTE_FADE_JUMP | 1 },
};
/* clang-format on */

/* 0x800EF3AC */
StagePaletteFade g_yosyonkeBPaletteFades[1] = { { g_yosyonkeBPaletteFade0Keys, 0 } };

void UpdateYosyonkeBProps(Model *self);

/* 0x800EEDFC */
ModelFunc g_yosyonkeBPropsSubtypes[] = {
    0,
    UpdateYosyonkeBProps,
};

extern ModelFunc g_yosyonkeBEmptyModelSubtypes[];

/* 0x800EEE04 */
ModelFunc *g_yosyonkeBModelTypes[] = {
    g_yosyonkeBEmptyModelSubtypes,
    g_yosyonkeBPropsSubtypes,
};

void UpdateYosyonkeB_Area0_Story2To20(StageEventState *state);
void UpdateYosyonkeB_Area3_Story2To20(StageEventState *state);
void UpdateYosyonkeB_GeneralStore_Story2To20(StageEventState *state);
void UpdateYosyonkeB_Area2_Story2To20(StageEventState *state);
void UpdateYosyonkeB_Area4(StageEventState *state);

/* 0x800EF4D8 */
StageAreaUpdate g_yosyonkeBAreaUpdatesStory2To20[] = {
    UpdateYosyonkeB_Area0_Story2To20,
    UpdateYosyonkeB_GeneralStore_Story2To20,
    UpdateYosyonkeB_Area2_Story2To20,
    UpdateYosyonkeB_Area3_Story2To20,
    UpdateYosyonkeB_Area4,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
};

/* 0x800EEDF8 */
ModelFunc g_yosyonkeBEmptyModelSubtypes[1] = { 0 };

/* 0x800EEE0C */
SceneObjectFunc g_yosyonkeBObjectTypes[1] = { 0 };

/* 0x800EEEA4 */
BackgroundLayerSettings **g_yosyonkeBBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EEEB8 */
uint32_t *g_yosyonkeBBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EF118 */
AreaCamera g_yosyonkeBAreaCameras[5] = {
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EF154 */
MapTileTextures g_yosyonkeBMapTileTextures = {
    { { 0x20, 0x00, 0x3F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EF254 */
uint8_t g_yosyonkeBFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EF2D4 */
MapRenderSettings g_yosyonkeBAreaDrawSettings[5] = {
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* 0x800EF3B4 */
uint8_t g_yosyonkeBArea2MapAnimations[252] = {
    1,   0,   0,   0,   0,   11,  12,  0,   3,   40,  3,   0,   0,   8,   1,   8,   2,   8,   3,   8,   4,   8,   5,
    8,   6,   8,   7,   8,   8,   8,   9,   8,   10,  8,   11,  8,   12,  8,   13,  8,   14,  8,   15,  8,   16,  8,
    17,  8,   18,  8,   19,  8,   20,  8,   21,  8,   22,  8,   23,  8,   24,  8,   25,  8,   26,  8,   27,  8,   28,
    8,   29,  8,   30,  8,   31,  8,   32,  8,   33,  8,   34,  8,   35,  8,   36,  8,   37,  8,   38,  8,   39,  32,
    0,   0,   47,  31,  48,  0,   95,  31,  96,  0,   143, 31,  144, 0,   191, 31,  192, 0,   239, 31,  0,   32,  47,
    63,  48,  32,  95,  63,  96,  32,  143, 63,  144, 32,  191, 63,  192, 32,  239, 63,  0,   64,  47,  95,  48,  64,
    95,  95,  96,  64,  143, 95,  144, 64,  191, 95,  192, 64,  239, 95,  0,   96,  47,  127, 48,  96,  95,  127, 96,
    96,  143, 127, 144, 96,  191, 127, 192, 96,  239, 127, 0,   128, 47,  159, 48,  128, 95,  159, 96,  128, 143, 159,
    144, 128, 191, 159, 192, 128, 239, 159, 0,   160, 47,  191, 48,  160, 95,  191, 96,  160, 143, 191, 144, 160, 191,
    191, 192, 160, 239, 191, 0,   192, 47,  223, 48,  192, 95,  223, 96,  192, 143, 223, 144, 192, 191, 223, 192, 192,
    239, 223, 0,   224, 47,  255, 48,  224, 95,  255, 96,  224, 143, 255, 144, 224, 191, 255, 192, 224, 239, 255,
};

/* 0x800EF658 */
AutoNavMarker g_yosyonkeBAutoNavExits[46] = {
    { 0x861F0008, 0, 0 },          { 0x6C200009, 512, -256 },    { 0x6A200009, 512, 256 },
    { 0xA168000D, 0, 0 },          { 0x3622010B, 0, 0 },         { 0x6C1B0009, 0, 992 },
    { 0x6B250009, -388, 0 },       { 0x3822000B, 0, -640 },      { 0x8080002D, 0, 768 },
    { 0x86250008, 584, 0 },        { 0x63290047, 0, -352 },      { 0x80800104, -1504, 16 },
    { 0x80800108, 1952, 1536 },    { 0x80800009, 0, 3328 },      { 0x8080000D, 1536, -2864 },
    { 0x80800008, 0, -8448 },      { 0x8080000A, -1088, -6400 }, { 0x8080010A, -1088, -4864 },
    { 0x8080020A, -3840, -5696 },  { 0x8080030A, -2496, -6912 }, { 0x8080040A, -3136, -6912 },
    { 0x8080000B, 0, 2832 },       { 0x8080000C, 1088, -5888 },  { 0x8080010C, -3136, -768 },
    { 0x8080020C, 2624, 256 },     { 0x80800047, 2560, -3008 },  { 0x8080010D, 6144, -6912 },
    { 0x80800009, -576, -256 },    { 0x80800009, 512, 288 },     { 0x80800009, 0, -7424 },
    { 0x8080010B, 0, 1184 },       { 0x80800009, 448, 0 },       { 0x80800009, -448, 0 },
    { 0x80800008, -11008, -3840 }, { 0x8080000E, 14592, -4864 }, { 0x8080000F, 13056, -2304 },
    { 0x80800009, -1792, 5888 },   { 0x8080010E, 3840, 5888 },   { 0x8080000D, -9472, -1280 },
    { 0x8080010E, 10496, 9984 },   { 0x8080010D, -11008, 2816 }, { 0x8080000E, -30976, -8448 },
    { 0x80800009, 0, -468 },       { 0x80800147, -384, -128 },   { 0x80800247, -384, -128 },
    { 0x63260047, 0, -352 },
};

/* 0x800EF7C8 */
uint32_t g_yosyonkeBAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* 0x800EFE50 */
extern signed char g_quadrantDirections[5];

/* 0x800EFE55 - unused bytes */
#if MML2_REGION_JP
uint8_t g_yosyonkeBQuadrantDirectionsPadding = 0x43;
uint16_t g_yosyonkeBQuadrantDirectionsPadding2 = 0x4D5F;
#else
uint8_t g_yosyonkeBQuadrantDirectionsPadding = 0;
uint16_t g_yosyonkeBQuadrantDirectionsPadding2 = 0x8FBF;
#endif

/* 0x800F1790 */
TextureValueAnimation g_yosyonkeBArea2MapAnimationSequences[8] = {
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_yosyonke_b_data[] = {
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBActorTypes, sizeof(g_yosyonkeBActorTypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea0Doors, sizeof(g_yosyonkeBArea0Doors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea0Entities, sizeof(g_yosyonkeBArea0Entities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea1Doors, sizeof(g_yosyonkeBArea1Doors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea1Entities, sizeof(g_yosyonkeBArea1Entities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea2Doors, sizeof(g_yosyonkeBArea2Doors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea2Entities, sizeof(g_yosyonkeBArea2Entities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea2MapAnimationSequences, sizeof(g_yosyonkeBArea2MapAnimationSequences)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea2MapAnimations, sizeof(g_yosyonkeBArea2MapAnimations)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea3Doors, sizeof(g_yosyonkeBArea3Doors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea3StartEntities, sizeof(g_yosyonkeBArea3StartEntities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea4Doors, sizeof(g_yosyonkeBArea4Doors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBArea4StartEntities, sizeof(g_yosyonkeBArea4StartEntities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaCameras, sizeof(g_yosyonkeBAreaCameras)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaDoors, sizeof(g_yosyonkeBAreaDoors)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaDrawSettings, sizeof(g_yosyonkeBAreaDrawSettings)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaEntities, sizeof(g_yosyonkeBAreaEntities)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaUpdatesStory0, sizeof(g_yosyonkeBAreaUpdatesStory0)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaUpdatesStory1, sizeof(g_yosyonkeBAreaUpdatesStory1)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreaUpdatesStory2To20, sizeof(g_yosyonkeBAreaUpdatesStory2To20)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAreas0To4SpawnTriggers, sizeof(g_yosyonkeBAreas0To4SpawnTriggers)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAutoNavAreas, sizeof(g_yosyonkeBAutoNavAreas)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBAutoNavExits, sizeof(g_yosyonkeBAutoNavExits)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBBackdrops, sizeof(g_yosyonkeBBackdrops)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBBackgroundLayers, sizeof(g_yosyonkeBBackgroundLayers)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBEmptyModelSubtypes, sizeof(g_yosyonkeBEmptyModelSubtypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBEventScenes, sizeof(g_yosyonkeBEventScenes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBFogLevels, sizeof(g_yosyonkeBFogLevels)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBMapTileTextures, sizeof(g_yosyonkeBMapTileTextures)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBModelTypes, sizeof(g_yosyonkeBModelTypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBObjectTypes, sizeof(g_yosyonkeBObjectTypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBPaletteFade0Keys, sizeof(g_yosyonkeBPaletteFade0Keys)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBPaletteFades, sizeof(g_yosyonkeBPaletteFades)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBPropsSubtypes, sizeof(g_yosyonkeBPropsSubtypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBQuadrantDirectionsPadding, sizeof(g_yosyonkeBQuadrantDirectionsPadding)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBQuadrantDirectionsPadding2, sizeof(g_yosyonkeBQuadrantDirectionsPadding2)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBSmallTypes, sizeof(g_yosyonkeBSmallTypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBSpawnGroup0, sizeof(g_yosyonkeBSpawnGroup0)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBSpawnGroups, sizeof(g_yosyonkeBSpawnGroups)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBSpawnTriggers, sizeof(g_yosyonkeBSpawnTriggers)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBStageAreaEvents, sizeof(g_yosyonkeBStageAreaEvents)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBTownspersonSubtypes, sizeof(g_yosyonkeBTownspersonSubtypes)},
    {"DAT/ST0AT.BIN", (void *)&g_yosyonkeBUnitTypes, sizeof(g_yosyonkeBUnitTypes)},
    {"DAT/ST2502T.BIN", (void *)&g_idleAreaUpdates, sizeof(g_idleAreaUpdates)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaUpdatesStory3, sizeof(g_pokteVillageAreaUpdatesStory3)},
    {"DAT/ST2502T.BIN", (void *)&g_pokteVillageAreaUpdatesStory4To20, sizeof(g_pokteVillageAreaUpdatesStory4To20)},
    {"DAT/ST25T.BIN", (void *)&g_idleAreaUpdates, sizeof(g_idleAreaUpdates)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaUpdatesStory3, sizeof(g_pokteVillageAreaUpdatesStory3)},
    {"DAT/ST25T.BIN", (void *)&g_pokteVillageAreaUpdatesStory4To20, sizeof(g_pokteVillageAreaUpdatesStory4To20)},
    {0},
};
