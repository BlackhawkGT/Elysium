#include "area_signal.h"
#include "background_layer_data.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_46.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "player.h"
#include "callbacks.h"
#include "area_camera.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "scalar_types.h"

void UpdateRoll_NinoArrival(Actor *self);
void UpdateFlutter_NinoArrival(Actor *self);
void UpdateLoopingAnimatedModel_Stage46(Actor *self);
void UpdateGuildmaster_NinoArrival(Actor *self);
void UpdateData_NinoArrival(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateNinoDefenseGunShell(SceneObject *self);

/* 0x800E9DFC */
ActorFunc g_stage46RollSubtypes[] = {
    UpdateRoll_NinoArrival,
};

/* 0x800E9E00 */
ActorFunc g_stage46FlutterSubtypes[] = {
    UpdateFlutter_NinoArrival,
};

/* 0x800E9E04 */
ActorFunc g_stage46LoopingAnimatedModelSubtypes[] = {
    UpdateLoopingAnimatedModel_Stage46,
};

/* 0x800E9E08 */
ActorFunc g_stage46GuildmasterSubtypes[] = {
    UpdateGuildmaster_NinoArrival,
};

/* 0x800E9E0C */
ActorFunc g_stage46DataSubtypes[] = {
    UpdateData_NinoArrival,
};

/* 0x800E9FD4 */
ModelFunc g_stage46RisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800EA058 */
SceneObjectFunc g_stage46ObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateNinoDefenseGunShell,
};

/* 0x800E9DF8 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage46EmptyActorSubtypes[1] = { 0 };

/* clang-format off */
/* 0x800E9E10 */
ActorFunc *g_stage46ActorTypes[112] = {
    /* 0x00 */ g_stage46EmptyActorSubtypes, 0, g_stage46RollSubtypes, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ g_stage46FlutterSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, g_stage46LoopingAnimatedModelSubtypes,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, g_stage46GuildmasterSubtypes, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, g_stage46DataSubtypes, 0, 0, 0, 0,
    /* 0x68 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800E9FD0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage46EmptyModelSubtypes[1] = { 0 };

/* clang-format off */
/* 0x800E9FD8 */
ModelFunc *g_stage46ModelTypes[32] = {
    /* 0x00 */ g_stage46EmptyModelSubtypes, 0, 0, g_stage46RisingSmokeSubtypes, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800EA374 */
GroupSpawn g_stage46SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EA38C */
GroupSpawn *g_stage46SpawnGroups[1] = { g_stage46SpawnGroup0 };

/* 0x800EA390 */
SpawnTrigger g_stage46Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EA3A0 */
SpawnTrigger *g_stage46SpawnTriggers[4] = { g_stage46Area0SpawnTriggers, g_stage46Area0SpawnTriggers,
                                            g_stage46Area0SpawnTriggers, g_stage46Area0SpawnTriggers };

extern BackgroundLayerSettings *g_stageLayerList[];
extern BackgroundLayerSettings *g_motherZoneFStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsBStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsAStageLayerList[];

/* 0x800EA120 */
BackgroundLayerSettings **g_stage46BackgroundLayers[4] = { g_stageLayerList, g_stageLayerList, g_stageLayerList,
                                                           g_stageLayerList };

/* 0x800EA2C4 */
EntitySpawn g_stage46Area0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EA2EC */
EntitySpawn g_stage46Area1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EA314 */
EntitySpawn g_stage46Area2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EA33C */
EntitySpawn g_stage46Area3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EA364 */
EntitySpawn *g_stage46AreaEntities[4] = { g_stage46Area0Entities, g_stage46Area1Entities, g_stage46Area2Entities,
                                          g_stage46Area3Entities };

/* 0x800EA3B0 */
AreaDoor g_stage46Area0Doors[1] = {
    { LIST_END },
};

/* 0x800EA3C8 */
AreaDoor g_stage46Area1Doors[1] = {
    { LIST_END },
};

/* 0x800EA3E0 */
AreaDoor g_stage46Area2Doors[1] = {
    { LIST_END },
};

/* 0x800EA3F8 */
AreaDoor g_stage46Area3Doors[1] = {
    { LIST_END },
};

/* 0x800EA410 */
AreaDoor *g_stage46AreaDoors[4] = { g_stage46Area0Doors, g_stage46Area1Doors, g_stage46Area2Doors,
                                    g_stage46Area3Doors };

/* 0x800EA130 */
uint32_t g_stage46Area0Sky[97] = {
    0x00FFA878, 0x00FFA878, /* band 0 */
    0x00FFA878, 0x00FFA878, /* band 1 */
    0x00FFA878, 0x00FFA878, /* band 2 */
    0x00FFA878, 0x00FFA878, /* band 3 */
    0x00FFA878, 0x00FFA878, /* band 4 */
    0x00FFA878, 0x00FFA878, /* band 5 */
    0x00FFA878, 0x00FFA878, /* band 6 */
    0x00FFA878, 0x00FFA878, /* band 7 */
    0x00FFA878, 0x00FFA878, /* band 8 */
    0x00FFA878, 0x00FFA878, /* band 9 */
    0x00FFA878, 0x00FFB080, /* band 10 */
    0x00FFB080, 0x00FFB882, /* band 11 */
    0x00FFB882, 0x00FFC088, /* band 12 */
    0x00FFC088, 0x00FFC88E, /* band 13 */
    0x00FFC88E, 0x00FFD097, /* band 14 */
    0x00FFD097, 0x00FFD8A0, /* band 15 */
    0x00FFD8A0, 0x00FFD8A0, /* band 16 */
    0x00FFD8A0, 0x00FFD8A0, /* band 17 */
    0x00FFD8A0, 0x00FFD8A0, /* band 18 */
    0x00FFD8A0, 0x00FFD8A0, /* band 19 */
    0x00FFD8A0, 0x00FFD8A0, /* band 20 */
    0x00FFD8A0, 0x00FFD8A0, /* band 21 */
    0x00FFD8A0, 0x00FFD8A0, /* band 22 */
    0x00FFD8A0, 0x00FFD8A0, /* band 23 */
    0x00FFD8A0, 0x00FFD8A0, /* band 24 */
    0x00FFD8A0, 0x00FFD8A0, /* band 25 */
    0x00FFD8A0, 0x00FFD8A0, /* band 26 */
    0x00FFD8A0, 0x00FFD8A0, /* band 27 */
    0x00FFD8A0, 0x00FFD8A0, /* band 28 */
    0x00FFD8A0, 0x00FFD8A0, /* band 29 */
    0x00FFD8A0, 0x00FFD8A0, /* band 30 */
    0x00FFD8A0, 0x00FFD8A0, /* band 31 */
    0x00FFD8A0, 0x00FFD8A0, /* band 32 */
    0x00FFD8A0, 0x00FFD8A0, /* band 33 */
    0x00FFD8A0, 0x00FFD8A0, /* band 34 */
    0x00FFD8A0, 0x00FFD8A0, /* band 35 */
    0x00FFD8A0, 0x00FFD8A0, /* band 36 */
    0x00FFD8A0, 0x00FFD8A0, /* band 37 */
    0x00FFD8A0, 0x00FFD8A0, /* band 38 */
    0x00FFD8A0, 0x00FFD8A0, /* band 39 */
    0x00FFD8A0, 0x00FFD8A0, /* band 40 */
    0x00FFD8A0, 0x00FFD8A0, /* band 41 */
    0x00FFD8A0, 0x00FFD8A0, /* band 42 */
    0x00FFD8A0, 0x00FFD8A0, /* band 43 */
    0x00FFD8A0, 0x00FFD8A0, /* band 44 */
    0x00FFD8A0, 0x00FFD8A0, /* band 45 */
    0x00FFD8A0, 0x00FFD8A0, /* band 46 */
    0x00FFD8A0, 0x00FFD8A0, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800EA2B4 */
uint32_t *g_stage46Backdrops[4] = {
    g_stage46Area0Sky,
    g_stage46Area0Sky,
    g_stage46Area0Sky,
    g_stage46Area0Sky,
};

extern StageAreaUpdate g_emptyFourAreaUpdates[];
extern StageAreaUpdate g_stage46AreaUpdatesStory5To9[];

/* 0x800EA8E0 */
StageAreaUpdate *g_stage46StageAreaEvents[] = {
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,        g_stage46AreaUpdatesStory5To9,
    g_stage46AreaUpdatesStory5To9, g_stage46AreaUpdatesStory5To9, g_stage46AreaUpdatesStory5To9,
    g_stage46AreaUpdatesStory5To9, g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates,
};

extern BackgroundLayer80x48 g_defensePlatformLayer0;
extern BackgroundLayer80x48 g_defensePlatformLayer1;

/* 0x800F2174 */
extern BackgroundLayerSettings *g_stageLayerList[16];

/* 0x800F21B4 */
EntitySpawn g_stage46Event31Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* 0x800EA0A0 */
UnitFunc g_stage46UnitTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EA0E0 */
SmallEntityFunc g_stage46SmallTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EA420 */
EventSceneStepFunc g_stage46EventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EA460 */
AreaCamera g_stage46AreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EA490 */
MapTileTextures g_stage46MapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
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

/* 0x800EA590 */
uint32_t g_stage46FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800EA610 */
MapRenderSettings g_stage46AreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

#if MML2_REGION_JP
/* 0x800EA6A0 */
MainDiscSegment g_stage46VoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5523 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10303 } } },  { 5, 0, 10296, { { 0x7, 0, 11287 } } },
    { 5, 0, 11280, { { 0x7, 0, 13943 } } },
};
#else
/* 0x800EA6A0 */
MainDiscSegment g_stage46VoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5563 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10383 } } },  { 5, 0, 10376, { { 0x7, 0, 11367 } } },
    { 5, 0, 11360, { { 0x7, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800EA738 */
MainDiscSegment g_stage46VoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1600 } } },    { 6, 0, 1600, { { 0x80, 0, 2592 } } }, { 6, 0, 0, { { 0x81, 0, 705 } } },
    { 6, 0, 704, { { 0x81, 0, 1089 } } },  { 6, 0, 0, { { 0x82, 0, 770 } } },     { 6, 0, 768, { { 0x82, 0, 1090 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 484 } } },
    { 6, 0, 480, { { 0x84, 0, 740 } } },   { 6, 0, 0, { { 0x85, 0, 229 } } },     { 6, 0, 224, { { 0x85, 0, 453 } } },
    { 6, 0, 0, { { 0x86, 0, 198 } } },     { 6, 0, 192, { { 0x86, 0, 806 } } },   { 6, 0, 0, { { 0x87, 0, 839 } } },
    { 6, 0, 832, { { 0x87, 0, 1127 } } },  { 6, 0, 0, { { 0x88, 0, 680 } } },     { 6, 0, 672, { { 0x88, 0, 1224 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1449 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 844 } } },     { 6, 0, 832, { { 0x8C, 0, 1644 } } },  { 6, 0, 0, { { 0x8D, 0, 589 } } },
    { 6, 0, 576, { { 0x8D, 0, 1613 } } },  { 6, 0, 0, { { 0x8E, 0, 1518 } } },    { 6, 0, 1504, { { 0x8E, 0, 2062 } } },
    { 6, 0, 0, { { 0x8F, 0, 1039 } } },    { 6, 0, 1024, { { 0x8F, 0, 2863 } } }, { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 658 } } },     { 6, 0, 640, { { 0x92, 0, 1202 } } },  { 6, 0, 0, { { 0x93, 0, 1107 } } },
    { 6, 0, 1088, { { 0x93, 0, 2099 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 3092 } } },
    { 6, 0, 0, { { 0x95, 0, 501 } } },     { 6, 0, 480, { { 0x95, 0, 1749 } } },  { 6, 0, 0, { { 0x96, 0, 1686 } } },
    { 6, 0, 1664, { { 0x96, 0, 2262 } } }, { 6, 0, 0, { { 0x97, 0, 919 } } },     { 6, 0, 896, { { 0x97, 0, 2135 } } },
    { 6, 0, 0, { { 0x98, 0, 632 } } },
};
#else
/* 0x800EA738 */
MainDiscSegment g_stage46VoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1376 } } },    { 6, 0, 1376, { { 0x80, 0, 2240 } } }, { 6, 0, 0, { { 0x81, 0, 641 } } },
    { 6, 0, 640, { { 0x81, 0, 897 } } },   { 6, 0, 0, { { 0x82, 0, 738 } } },     { 6, 0, 736, { { 0x82, 0, 962 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 356 } } },
    { 6, 0, 352, { { 0x84, 0, 612 } } },   { 6, 0, 0, { { 0x85, 0, 197 } } },     { 6, 0, 192, { { 0x85, 0, 421 } } },
    { 6, 0, 0, { { 0x86, 0, 166 } } },     { 6, 0, 160, { { 0x86, 0, 774 } } },   { 6, 0, 0, { { 0x87, 0, 679 } } },
    { 6, 0, 672, { { 0x87, 0, 967 } } },   { 6, 0, 0, { { 0x88, 0, 456 } } },     { 6, 0, 448, { { 0x88, 0, 872 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1353 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 748 } } },     { 6, 0, 736, { { 0x8C, 0, 1388 } } },  { 6, 0, 0, { { 0x8D, 0, 525 } } },
    { 6, 0, 512, { { 0x8D, 0, 1453 } } },  { 6, 0, 0, { { 0x8E, 0, 1166 } } },    { 6, 0, 1152, { { 0x8E, 0, 1614 } } },
    { 6, 0, 0, { { 0x8F, 0, 719 } } },     { 6, 0, 704, { { 0x8F, 0, 2191 } } },  { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 594 } } },     { 6, 0, 576, { { 0x92, 0, 1042 } } },  { 6, 0, 0, { { 0x93, 0, 1043 } } },
    { 6, 0, 1024, { { 0x93, 0, 1811 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 2516 } } },
    { 6, 0, 0, { { 0x95, 0, 469 } } },     { 6, 0, 448, { { 0x95, 0, 1301 } } },  { 6, 0, 0, { { 0x96, 0, 1206 } } },
    { 6, 0, 1184, { { 0x96, 0, 1782 } } }, { 6, 0, 0, { { 0x97, 0, 631 } } },     { 6, 0, 608, { { 0x97, 0, 1687 } } },
    { 6, 0, 0, { { 0x98, 0, 504 } } },
};
#endif

/* clang-format off */
/* 0x800EA934 */
extern BackgroundLayer80x48 g_defensePlatformLayer0;
/* clang-format on */

/* clang-format off */
/* 0x800EE554 */
extern BackgroundLayer80x48 g_defensePlatformLayer1;
/* clang-format on */

/* 0x800F2494 */
EntitySpawn g_stage46Event3CGuildmaster[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x5B, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0, 256, 3072 },
};

/* 0x800F2664 */
CollisionShape g_stage46LoopingAnimatedModelCollisionShape = {
    -32, 32, -32, 32, -32, 32,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_46_data[] = {
    {"DAT/ST46T.BIN", (void *)&g_stage46LoopingAnimatedModelCollisionShape, sizeof(g_stage46LoopingAnimatedModelCollisionShape)},
    {"DAT/ST46T.BIN", (void *)&g_stage46StageAreaEvents, sizeof(g_stage46StageAreaEvents)},
    {0},
};
