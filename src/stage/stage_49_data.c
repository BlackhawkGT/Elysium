#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "dropship_parachute.h"
#include "entity.h"
#include "entity_spawn.h"
#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateFlutter_ForbiddenIslandFlight(Actor *self);
void UpdateBirdbot(Actor *self);
void UpdateDropship_ForbiddenIslandFlight(Actor *self);
void UpdateElysiumPanels(Model *self);
void UpdateSnowstormOverlay(Unit *self);
void UpdateParachuteCord(Unit *self);

/* 0x800EB8F4 */
ActorFunc g_stage49FlutterSubtypes[] = {
    UpdateFlutter_ForbiddenIslandFlight,
};

/* 0x800EB8F8 */
ActorFunc g_stage49BirdbotSubtypes[] = {
    UpdateBirdbot,
};

/* 0x800EB8FC */
ActorFunc g_stage49DropshipSubtypes[] = {
    UpdateDropship_ForbiddenIslandFlight,
};

/* 0x800EB900 */
ActorFunc g_stage49DropshipParachuteSubtypes[] = {
    UpdateDropshipParachute,
};

/* 0x800EBACC */
ModelFunc g_stage49ModelType12Subtypes[] = {
    UpdateForbiddenIslandStorm,
};

/* 0x800EBAD0 */
ModelFunc g_stage49ModelType43Subtypes[] = {
    UpdateElysiumPanels,
};

/* 0x800EBC54 */
UnitFunc g_stage49UnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateSnowstormOverlay, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateParachuteCord,
};

/* 0x800EB8F0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage49EmptyActorSubtypes[1] = { 0 };

/* 0x800EB904 */
ActorFunc *g_stage49ActorTypes[113] = {
    /* 0x00 */ g_stage49EmptyActorSubtypes,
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
    g_stage49BirdbotSubtypes,
    0,
    0,
    0,
    /* 0x30 */ g_stage49FlutterSubtypes,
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
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x68 */ 0,
    0,
    0,
    0,
    0,
    g_stage49DropshipSubtypes,
    g_stage49DropshipParachuteSubtypes,
    0,
    /* 0x70 */ 0
};

/* 0x800EBAC8 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage49EmptyModelSubtypes[1] = { 0 };

/* 0x800EBAD4 */
ModelFunc *g_stage49ModelTypes[80] = {
    /* 0x00 */ g_stage49EmptyModelSubtypes,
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
    g_stage49ModelType12Subtypes,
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
    g_stage49ModelType43Subtypes,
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
    0
};

/* 0x800EBD04 */
uint32_t g_stage49Area2Sky[97] = {
    0x00C040A0, 0x00C040A0, /* band 0 */
    0x00C040A0, 0x00C040A0, /* band 1 */
    0x00C040A0, 0x00C040A0, /* band 2 */
    0x00C040A0, 0x00C040A0, /* band 3 */
    0x00C040A0, 0x00C040A0, /* band 4 */
    0x00C040A0, 0x00C040A0, /* band 5 */
    0x00C040A0, 0x00C040A0, /* band 6 */
    0x00C040A0, 0x00C040A0, /* band 7 */
    0x00C040A0, 0x00C040A0, /* band 8 */
    0x00C040A0, 0x00C040A0, /* band 9 */
    0x00C040A0, 0x00C040A0, /* band 10 */
    0x00C040A0, 0x00C040A0, /* band 11 */
    0x00C040A0, 0x00C040A0, /* band 12 */
    0x00C040A0, 0x00C040A0, /* band 13 */
    0x00C040A0, 0x00C040A0, /* band 14 */
    0x00C040A0, 0x00C040A0, /* band 15 */
    0x00C040A0, 0x00B84894, /* band 16 */
    0x00B84894, 0x00B05088, /* band 17 */
    0x00B05088, 0x00A45878, /* band 18 */
    0x00A45878, 0x00986068, /* band 19 */
    0x00986068, 0x00986068, /* band 20 */
    0x00986068, 0x00986068, /* band 21 */
    0x00986068, 0x00986068, /* band 22 */
    0x00986068, 0x00986068, /* band 23 */
    0x00986068, 0x00986068, /* band 24 */
    0x00986068, 0x00986068, /* band 25 */
    0x00986068, 0x00986068, /* band 26 */
    0x00986068, 0x00986068, /* band 27 */
    0x00986068, 0x00986068, /* band 28 */
    0x00986068, 0x00986068, /* band 29 */
    0x00986068, 0x00986068, /* band 30 */
    0x00986068, 0x00986068, /* band 31 */
    0x00986068, 0x00986068, /* band 32 */
    0x00986068, 0x00986068, /* band 33 */
    0x00986068, 0x00986068, /* band 34 */
    0x00986068, 0x00986068, /* band 35 */
    0x00986068, 0x00986068, /* band 36 */
    0x00986068, 0x00986068, /* band 37 */
    0x00986068, 0x00986068, /* band 38 */
    0x00986068, 0x00986068, /* band 39 */
    0x00986068, 0x00986068, /* band 40 */
    0x00986068, 0x00986068, /* band 41 */
    0x00986068, 0x00986068, /* band 42 */
    0x00986068, 0x00986068, /* band 43 */
    0x00986068, 0x00986068, /* band 44 */
    0x00986068, 0x00986068, /* band 45 */
    0x00986068, 0x00986068, /* band 46 */
    0x00986068, 0x00986068, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800EBE88 in DAT/ST49T.BIN */
uint32_t *g_stage49Backdrops[4] = { 0, 0, g_stage49Area2Sky, g_stage49Area2Sky };

/* 0x800EBE98 */
EntitySpawn g_stage49Area0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EBEC0 */
EntitySpawn g_stage49Area1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EBEE8 */
EntitySpawn g_stage49Area2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* clang-format off */
/* 0x800EBF10 */
EntitySpawn g_stage49Area3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, -13312, 2048 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* 0x800EBF38 in DAT/ST49T.BIN */
EntitySpawn *g_stage49AreaEntities[4] = { g_stage49Area0Entities, g_stage49Area1Entities, g_stage49Area2Entities,
                                          g_stage49Area3Entities };

/* 0x800EBF48 */
GroupSpawn g_stage49SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EBF60 */
GroupSpawn *g_stage49SpawnGroups[1] = { g_stage49SpawnGroup0 };

/* 0x800EBF64 */
SpawnTrigger g_stage49Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EBF74 */
SpawnTrigger *g_stage49SpawnTriggers[4] = { g_stage49Area0SpawnTriggers, g_stage49Area0SpawnTriggers,
                                            g_stage49Area0SpawnTriggers, g_stage49Area0SpawnTriggers };

/* 0x800EBF84 in DAT/ST49T.BIN */
AreaDoor g_stage49Area0Doors[1] = {
    { LIST_END },
};

/* 0x800EBF9C in DAT/ST49T.BIN */
AreaDoor g_stage49Area1Doors[1] = {
    { LIST_END },
};

/* 0x800EBFB4 in DAT/ST49T.BIN */
AreaDoor g_stage49Area2Doors[1] = {
    { LIST_END },
};

/* 0x800EBFCC in DAT/ST49T.BIN */
AreaDoor g_stage49Area3Doors[1] = {
    { LIST_END },
};

/* 0x800EBFE4 in DAT/ST49T.BIN */
AreaDoor *g_stage49AreaDoors[4] = { g_stage49Area0Doors, g_stage49Area1Doors, g_stage49Area2Doors,
                                    g_stage49Area3Doors };

/* 0x800EC064 */
MapTileTextures g_stage49MapTileTextures = {
    { { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
      { 0xC0, 0x20, 0xDF, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xE0, 0x40, 0xFF, 0x40 }, { 0xE0, 0x60, 0xFF, 0x60 },
      { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x40, 0x7F, 0x40 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 },
      { 0x60, 0x80, 0x7F, 0x80 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0x00, 0xE0, 0x1F, 0xE0 } },
    { { 0x00, 0x09, 0x08, 0x09 }, { 0x09, 0x09, 0x89, 0x89 }, { 0x06, 0x07, 0x01, 0x02 }, { 0x04, 0x05, 0x03, 0x09 },
      { 0xC7, 0x47, 0x07, 0x04 }, { 0x87, 0x86, 0xC7, 0x07 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x10, 0x11, 0x1A, 0x1B },
      { 0x10, 0x14, 0x1A, 0x1C }, { 0x10, 0x15, 0x1D, 0x09 }, { 0x16, 0x11, 0x09, 0x1E }, { 0x12, 0xDE, 0x1D, 0x09 },
      { 0x26, 0x27, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x66, 0x26, 0x26 },
      { 0x23, 0x23, 0x23, 0x23 }, { 0x68, 0x28, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x10, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x10, 0x11, 0x18, 0x30 }, { 0x35, 0x36, 0x3D, 0x3E }, { 0x34, 0x34, 0x34, 0x34 }, { 0x29, 0x2A, 0x2C, 0x2D },
      { 0x34, 0x32, 0x6D, 0x34 }, { 0x31, 0x34, 0xAD, 0x34 }, { 0x2B, 0x11, 0x32, 0x33 }, { 0x10, 0x28, 0x30, 0x31 } }
};

extern BackgroundLayerSettings *g_stageLayerList[];
extern BackgroundLayerSettings *g_motherZoneFStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsBStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsAStageLayerList[];

/* 0x800F540C in DAT/ST1902T.BIN and DAT/ST19T.BIN */
BackgroundLayerSettings **g_defensePlatformCBackgroundLayers[4] = {
    0,
    0,
    g_stageLayerList,
    g_stageLayerList,
};

/* 0x800EBC14 */
SceneObjectFunc g_stage49EmptyObjectTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EBCB4 */
SmallEntityFunc g_stage49EmptySmallTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EBCF4 */
BackgroundLayerSettings **g_stage49BackgroundLayers[] = {
    0,
    0,
    0,
    0,
};

/* 0x800EBFF4 */
EventSceneStepFunc g_stage49EmptyEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EC034 */
AreaCamera g_stage49AreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EC164 */
uint32_t g_stage49AreaFogLevels[4][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
};

/* clang-format off */
/* 0x800EC364 */
MapRenderSettings g_stage49AreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800EC3F4 */
MainDiscSegment g_stage49StageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13545 } } },  { 2, 0, 13544, { { 0x1, 1, 6953 } } },
    { 2, 1, 6952, { { 0x1, 1, 20305 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11107 } } },
    { 2, 0, 11104, { { 0x3, 0, 20291 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3527 } } },   { 2, 0, 3520, { { 0x7, 0, 4799 } } },
    { 2, 0, 4792, { { 0x7, 0, 8351 } } },   { 2, 0, 8344, { { 0x7, 0, 39255 } } },
    { 2, 0, 39248, { { 0x7, 0, 55871 } } }, { 2, 0, 55864, { { 0x7, 0, 58199 } } },
    { 2, 0, 58192, { { 0x7, 0, 61591 } } }, { 2, 0, 61584, { { 0x7, 0, 63759 } } },
};
#else
/* 0x800EC3F4 */
MainDiscSegment g_stage49StageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13721 } } },  { 2, 0, 13720, { { 0x1, 1, 7129 } } },
    { 2, 1, 7128, { { 0x1, 1, 20481 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11099 } } },
    { 2, 0, 11096, { { 0x3, 0, 20283 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3607 } } },   { 2, 0, 3600, { { 0x7, 0, 4919 } } },
    { 2, 0, 4912, { { 0x7, 0, 8471 } } },   { 2, 0, 8464, { { 0x7, 0, 39375 } } },
    { 2, 0, 39368, { { 0x7, 0, 55991 } } }, { 2, 0, 55984, { { 0x7, 0, 58319 } } },
    { 2, 0, 58312, { { 0x7, 0, 61711 } } }, { 2, 0, 61704, { { 0x7, 0, 63143 } } },
};
#endif

/* 0x800EC4E4 */
MainDiscSegment g_stage49EmptyVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* 0x800EC4EC */
EntitySpawn g_stage49EventFlutter[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 1, 0, { 0, 0, 0, 0 }, 1536, 1152, 4352, 1920 },
};

/* 0x800EC528 */
EntitySpawn g_stage49EventStormBackdrop[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_MODEL, 0x08, 0x12, 0, 3, 0, { 0, 0, 0, 5 }, 0, 0, 5000, 0 },
};

/* 0x800EC53C */
EntitySpawn g_stage49EventStormRings[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_MODEL, 0x0C, 0x12, 0, 2, 0, { 0, 0, 0, 3 }, -368, 3904, 8288, 0 },
};

/* 0x800EC578 */
EntitySpawn g_stage49EventCue1Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 0, 0, 0, 0 }, 0, 152, 176, 1024 },
};

/* 0x800EC58C */
EntitySpawn g_stage49EventCue3Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 1, 0, 0, 0 }, 0, 176, 24, 0 },
};

/* 0x800EC5A0 */
EntitySpawn g_stage49EventCue4Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 2, 0, 0, 0 }, -368, 448, 8288, 0 },
};

/* 0x800EC5B4 */
EntitySpawn g_stage49EventCue6Dropship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x00, 0x6D, 0, 0, 0, { 3, 0, 0, 0 }, 2304, -992, -13568, 2048 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_49_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_defensePlatformCBackgroundLayers, sizeof(g_defensePlatformCBackgroundLayers)},
    {"DAT/ST19T.BIN", (void *)&g_defensePlatformCBackgroundLayers, sizeof(g_defensePlatformCBackgroundLayers)},
    {"DAT/ST49T.BIN", (void *)&g_stage49ActorTypes, sizeof(g_stage49ActorTypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area0Doors, sizeof(g_stage49Area0Doors)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area0Entities, sizeof(g_stage49Area0Entities)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area0SpawnTriggers, sizeof(g_stage49Area0SpawnTriggers)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area1Doors, sizeof(g_stage49Area1Doors)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area1Entities, sizeof(g_stage49Area1Entities)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area2Doors, sizeof(g_stage49Area2Doors)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area2Entities, sizeof(g_stage49Area2Entities)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area2Sky, sizeof(g_stage49Area2Sky)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area3Doors, sizeof(g_stage49Area3Doors)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Area3Entities, sizeof(g_stage49Area3Entities)},
    {"DAT/ST49T.BIN", (void *)&g_stage49AreaCameras, sizeof(g_stage49AreaCameras)},
    {"DAT/ST49T.BIN", (void *)&g_stage49AreaDoors, sizeof(g_stage49AreaDoors)},
    {"DAT/ST49T.BIN", (void *)&g_stage49AreaDrawSettings, sizeof(g_stage49AreaDrawSettings)},
    {"DAT/ST49T.BIN", (void *)&g_stage49AreaEntities, sizeof(g_stage49AreaEntities)},
    {"DAT/ST49T.BIN", (void *)&g_stage49AreaFogLevels, sizeof(g_stage49AreaFogLevels)},
    {"DAT/ST49T.BIN", (void *)&g_stage49Backdrops, sizeof(g_stage49Backdrops)},
    {"DAT/ST49T.BIN", (void *)&g_stage49BackgroundLayers, sizeof(g_stage49BackgroundLayers)},
    {"DAT/ST49T.BIN", (void *)&g_stage49BirdbotSubtypes, sizeof(g_stage49BirdbotSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49DropshipParachuteSubtypes, sizeof(g_stage49DropshipParachuteSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49DropshipSubtypes, sizeof(g_stage49DropshipSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptyActorSubtypes, sizeof(g_stage49EmptyActorSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptyEventScenes, sizeof(g_stage49EmptyEventScenes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptyModelSubtypes, sizeof(g_stage49EmptyModelSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptyObjectTypes, sizeof(g_stage49EmptyObjectTypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptySmallTypes, sizeof(g_stage49EmptySmallTypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EmptyVoiceClipsHigh, sizeof(g_stage49EmptyVoiceClipsHigh)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventCue1Dropship, sizeof(g_stage49EventCue1Dropship)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventCue3Dropship, sizeof(g_stage49EventCue3Dropship)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventCue4Dropship, sizeof(g_stage49EventCue4Dropship)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventCue6Dropship, sizeof(g_stage49EventCue6Dropship)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventFlutter, sizeof(g_stage49EventFlutter)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventStormBackdrop, sizeof(g_stage49EventStormBackdrop)},
    {"DAT/ST49T.BIN", (void *)&g_stage49EventStormRings, sizeof(g_stage49EventStormRings)},
    {"DAT/ST49T.BIN", (void *)&g_stage49FlutterSubtypes, sizeof(g_stage49FlutterSubtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49MapTileTextures, sizeof(g_stage49MapTileTextures)},
    {"DAT/ST49T.BIN", (void *)&g_stage49ModelType12Subtypes, sizeof(g_stage49ModelType12Subtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49ModelType43Subtypes, sizeof(g_stage49ModelType43Subtypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49ModelTypes, sizeof(g_stage49ModelTypes)},
    {"DAT/ST49T.BIN", (void *)&g_stage49SpawnGroup0, sizeof(g_stage49SpawnGroup0)},
    {"DAT/ST49T.BIN", (void *)&g_stage49SpawnGroups, sizeof(g_stage49SpawnGroups)},
    {"DAT/ST49T.BIN", (void *)&g_stage49SpawnTriggers, sizeof(g_stage49SpawnTriggers)},
    {"DAT/ST49T.BIN", (void *)&g_stage49StageVoiceClipList, sizeof(g_stage49StageVoiceClipList)},
    {"DAT/ST49T.BIN", (void *)&g_stage49UnitTypes, sizeof(g_stage49UnitTypes)},
    {"DAT/ST52T.BIN", (void *)&g_stage49Area0Doors, sizeof(g_stage49Area0Doors)},
    {"DAT/ST52T.BIN", (void *)&g_stage49Area1Doors, sizeof(g_stage49Area1Doors)},
    {"DAT/ST52T.BIN", (void *)&g_stage49Area2Doors, sizeof(g_stage49Area2Doors)},
    {"DAT/ST52T.BIN", (void *)&g_stage49Area3Doors, sizeof(g_stage49Area3Doors)},
    {"DAT/ST52T.BIN", (void *)&g_stage49AreaDoors, sizeof(g_stage49AreaDoors)},
    {0},
};
