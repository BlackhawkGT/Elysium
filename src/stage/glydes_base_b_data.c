#include "background_layer_data.h"
#include "map_render_settings.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_trigger_controllers.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "main_disc.h"
#include "callbacks.h"
#include "message_ids.h"
void UpdateExplosionFlash(Unit *self);
void UpdateBirdbot_Variant0(Actor *self);
void UpdateBirdbot_Variant1(Actor *self);
void UpdateBirdbot_GlydesBaseB_Variant2(Actor *self);
void UpdateQuailbon(Actor *self);
void UpdateShu(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateCrate(Model *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateRollingBomb_GlydesBase(SceneObject *self);
void UpdateColorBurstUnit(Unit *unit);
void UpdateCrumbleDust(SmallEntity *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void UpdateGlydesBaseAlarm_GlydesBaseB(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene6(EventScene *scene);

/* 0x800F941C */
ActorFunc g_glydesBaseBBirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_Variant1,
    UpdateBirdbot_GlydesBaseB_Variant2,
};

/* 0x800F9428 */
ActorFunc g_glydesBaseBQuailbonSubtypes[] = {
    UpdateQuailbon,
    UpdateQuailbon,
    UpdateQuailbon,
};

/* 0x800F9434 */
ActorFunc g_glydesBaseBShuSubtypes[] = {
    UpdateShu,
};

/* 0x800F9604 */
ModelFunc g_glydesBaseBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F9608 */
ModelFunc g_glydesBaseBCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800F96A4 */
SceneObjectFunc g_glydesBaseBObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateStraightBullet,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateBazookaRocket,
    0,
    0,
    0,
    0,
    0,
    UpdateRollingBomb_GlydesBase,
};

/* 0x800F9700 */
UnitFunc g_glydesBaseBUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateExplosionFlash,
};

/* 0x800F9720 */
SmallEntityFunc g_glydesBaseBSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateCrumbleDust,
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
    WatchLinkedEntityCollision,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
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
    UpdateGlydesBaseAlarm_GlydesBaseB,
};

/* 0x800F9AA8 */
EventSceneStepFunc g_glydesBaseBEventScenes[] = {
    RunDoorScene0, 0, 0, 0, 0, 0, RunDoorScene6,
};

void UpdateGlydesBaseB_Area0(StageEventState *state);
void UpdateGlydesBaseB_Area1(StageEventState *state);

/* 0x800F9E3C */
StageAreaUpdate g_glydesBaseBAreaUpdates[] = {
    UpdateGlydesBaseB_Area0,
    UpdateGlydesBaseB_Area1,
};

/* 0x800F9E44 */
uint8_t g_glydesBaseFirstHintShown = 0;

/* 0x800F9E45 */
uint8_t g_glydesBaseSecondHintShown = 0;

/* 0x800F9E48 */
uint8_t g_quailbonGridStart[52] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1, 0,
    1, 0, 0, 0, 0, 0, 0, 1, 0, 3, 3, 0, 3, 0, 1, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9418 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_glydesBaseBEmptyActorSubtypes[1] = { 0 };

/* 0x800F9438 */
ActorFunc *g_glydesBaseBActorTypes[114] = {
    g_glydesBaseBEmptyActorSubtypes, /* 0x00 */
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
    0,                            /* 0x01..0x2C */
    g_glydesBaseBBirdbotSubtypes, /* 0x2D */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                             /* 0x2E..0x37 */
    g_glydesBaseBQuailbonSubtypes, /* 0x38 */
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
    0,                       /* 0x39..0x70 */
    g_glydesBaseBShuSubtypes /* 0x71 */
};

/* 0x800F9600 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_glydesBaseBEmptyModelSubtypes[1] = { 0 };

/* 0x800F960C */
ModelFunc *g_glydesBaseBModelTypes[38] = {
    g_glydesBaseBEmptyModelSubtypes, /* 0x00 */
    0,
    0,                                /* 0x01..0x02 */
    g_glydesBaseBRisingSmokeSubtypes, /* 0x03 */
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
    0,                         /* 0x04..0x24 */
    g_glydesBaseBCrateSubtypes /* 0x25 */
};

/* clang-format off */
/* 0x800F99F4 */
GroupSpawn g_glydesBaseBSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800F9A0C */
GroupSpawn *g_glydesBaseBSpawnGroups[1] = { g_glydesBaseBSpawnGroup0 };

/* 0x800F9A10 */
SpawnTrigger g_glydesBaseBAreas0To1SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x800F9A20 */
SpawnTrigger *g_glydesBaseBSpawnTriggers[2] = { g_glydesBaseBAreas0To1SpawnTriggers,
                                                g_glydesBaseBAreas0To1SpawnTriggers };

/* 0x800F9C5C */
MapRenderSettings g_glydesBaseBAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3104, 1536, 768 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1536, 1536, 2304, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};

/* 0x800F97D4 */
uint32_t g_glydesBaseBArea0Sky[97] = {
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F8F8EC, 0x00F8F8EC, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048,
    0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0x00305048, 0xFFFFFFFF
};

/* 0x800F9958 */
uint32_t *g_glydesBaseBBackdrops[2] = { g_glydesBaseBArea0Sky, 0 };

/* 0x800F9960 */
EntitySpawn g_glydesBaseBArea0Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1,    0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  256,  0, 1280, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 },  768,  0, 1280, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x2D, 1, 0, 0, { 0, 0, 0, 0 }, 1280,  0, 1280, 2048 },
    { LIST_END }
};

/* 0x800F99C4 */
EntitySpawn g_glydesBaseBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800F99EC */
EntitySpawn *g_glydesBaseBAreaEntities[2] = { g_glydesBaseBArea0Entities, g_glydesBaseBArea1Entities };

/* 0x800F9A28 */
AreaDoor g_glydesBaseBArea0Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x30, 2, { -2992, 0, 0, 1024 },       { 1456, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x31, 1, { -1088, -800, 3152, 1024 }, { 992, -800, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x31, 1, { -2480, -800, 1600, 2048 }, { 0, -800, -992, 2048 } },
    { LIST_END }
};

/* 0x800F9A88 */
AreaDoor g_glydesBaseBNoDoors[1] = {
    { LIST_END }
};

/* 0x800F9AA0 */
AreaDoor *g_glydesBaseBAreaDoors[2] = { g_glydesBaseBArea0Doors, g_glydesBaseBNoDoors };

/* clang-format on */

void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);

/* 0x800F9EFC */
extern ActorFunc g_birdbotPilotSteps[6];

/* 0x800F9F14 in DAT/ST31T.BIN */
extern uint8_t g_unusedBirdbotWanderTimes[16];

void BazookaRocket_Init(SceneObject *self);
void BazookaRocket_FlyAndHit(struct SceneObject *self);

/* 0x800FA34C */
extern SceneObjectFunc g_bazookaRocketStates[];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800FA49C */
extern SmallEntityFunc g_crumbleDustVariants[];

void Birdbot_InitVariant0(Actor *self);
void BirdbotPilot_RunStepUntilLifted(Actor *self);
void Birdbot_RunVariant0State(Actor *self);

/* 0x800F9EEC */
extern ActorFunc g_birdbotVariant0States[];

/* 0x800F9EF8 in DAT/ST31T.BIN */
extern uint8_t g_unusedBirdbotBytes[4];

/* 0x800F97CC */
BackgroundLayerSettings **g_glydesBaseBBackgroundLayers[] = {
    0,
    0,
};

/* 0x800F9AC4 */
AreaCamera g_glydesBaseBAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F9ADC */
MapTileTextures g_glydesBaseBMapTileTextures = {
    { { 32, 224, 63, 224 },   { 0, 192, 31, 192 },    { 32, 192, 63, 192 },   { 0, 224, 31, 224 },
      { 128, 32, 159, 32 },   { 224, 32, 255, 32 },   { 192, 32, 223, 32 },   { 160, 64, 191, 64 },
      { 128, 64, 159, 64 },   { 32, 128, 63, 128 },   { 64, 96, 95, 96 },     { 96, 96, 127, 96 },
      { 224, 96, 255, 96 },   { 192, 96, 223, 96 },   { 192, 64, 223, 64 },   { 224, 64, 255, 64 },
      { 192, 128, 223, 128 }, { 160, 160, 191, 160 }, { 64, 128, 95, 128 },   { 96, 128, 127, 128 },
      { 192, 128, 223, 128 }, { 224, 128, 255, 128 }, { 32, 224, 63, 224 },   { 64, 224, 95, 224 },
      { 96, 224, 127, 224 },  { 128, 224, 159, 224 }, { 160, 224, 191, 224 }, { 192, 224, 223, 224 },
      { 224, 224, 255, 224 }, { 192, 160, 223, 160 }, { 224, 160, 255, 160 }, { 160, 128, 191, 128 } },
    { { 118, 247, 126, 255 }, { 32, 33, 40, 41 },   { 36, 37, 44, 45 }, { 38, 39, 46, 47 }, { 6, 70, 134, 198 },
      { 0, 136, 130, 129 },   { 13, 77, 205, 141 }, { 17, 32, 18, 19 }, { 16, 16, 17, 32 }, { 17, 32, 32, 17 },
      { 0, 24, 24, 25 },      { 25, 17, 32, 17 },   { 28, 29, 29, 0 },  { 32, 17, 17, 28 }, { 25, 17, 18, 19 },
      { 17, 89, 18, 19 },     { 38, 38, 38, 38 },   { 88, 8, 43, 44 },  { 130, 129, 1, 2 }, { 130, 197, 1, 5 },
      { 34, 34, 34, 35 },     { 34, 36, 34, 35 },   { 17, 17, 51, 51 }, { 52, 52, 53, 53 }, { 17, 17, 17, 48 },
      { 48, 49, 49, 50 },     { 50, 53, 53, 53 },   { 53, 56, 53, 53 }, { 17, 17, 54, 17 }, { 55, 54, 56, 55 },
      { 53, 53, 53, 53 },     { 36, 100, 228, 164 } }
};

/* 0x800F9BDC */
uint32_t g_glydesBaseBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

#if MML2_REGION_JP
/* 0x800F9CA4 */
MainDiscSegment g_glydesBaseBVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5720 } } },        { 4, 0, 5720, { { 0, 0, 16864 } } },
    { 4, 0, 0, { { 0x1, 0, 2129 } } },      { 4, 0, 2128, { { 0x1, 0, 4297 } } },
    { 4, 0, 4296, { { 0x1, 0, 5937 } } },   { 4, 0, 5936, { { 0x1, 0, 10713 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4178 } } },
    { 4, 0, 4176, { { 0x2, 0, 8346 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#else
/* 0x800F9CA4 */
MainDiscSegment g_glydesBaseBVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5920 } } },        { 4, 0, 5920, { { 0, 0, 17064 } } },
    { 4, 0, 0, { { 0x1, 0, 2209 } } },      { 4, 0, 2208, { { 0x1, 0, 4417 } } },
    { 4, 0, 4416, { { 0x1, 0, 6057 } } },   { 4, 0, 6056, { { 0x1, 0, 10833 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4010 } } },
    { 4, 0, 4008, { { 0x2, 0, 8178 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F9D74 */
MainDiscSegment g_glydesBaseBVoiceClipsHigh[23] = {
    { 3, 0, 0, { { 0x80, 0, 800 } } },  { 3, 0, 0, { { 0x81, 0, 289 } } },  { 3, 0, 0, { { 0x82, 0, 962 } } },
    { 3, 0, 0, { { 0x83, 0, 1251 } } }, { 3, 0, 0, { { 0x84, 0, 1092 } } }, { 3, 0, 0, { { 0x85, 0, 677 } } },
    { 3, 0, 0, { { 0x86, 0, 1382 } } }, { 3, 0, 0, { { 0x87, 0, 455 } } },  { 3, 0, 0, { { 0x88, 0, 648 } } },
    { 3, 0, 0, { { 0x89, 0, 1097 } } }, { 3, 0, 0, { { 0x8A, 0, 682 } } },  { 3, 0, 0, { { 0x8B, 0, 459 } } },
    { 3, 0, 0, { { 0x8D, 0, 621 } } },  { 3, 0, 0, { { 0x8E, 0, 846 } } },  { 3, 0, 0, { { 0x8F, 0, 303 } } },
    { 3, 0, 0, { { 0x90, 0, 688 } } },  { 3, 0, 0, { { 0x91, 0, 561 } } },  { 3, 0, 0, { { 0x92, 0, 818 } } },
    { 3, 0, 0, { { 0x93, 0, 659 } } },  { 3, 0, 0, { { 0x94, 0, 148 } } },  { 3, 0, 0, { { 0x95, 0, 149 } } },
    { 3, 0, 0, { { 0x96, 0, 182 } } },  { 3, 0, 0, { { 0x97, 0, 183 } } },
};
#else
/* 0x800F9D74 */
MainDiscSegment g_glydesBaseBVoiceClipsHigh[23] = {
    { 3, 0, 0, { { 0x80, 0, 640 } } },  { 3, 0, 0, { { 0x81, 0, 257 } } }, { 3, 0, 0, { { 0x82, 0, 802 } } },
    { 3, 0, 0, { { 0x83, 0, 1155 } } }, { 3, 0, 0, { { 0x84, 0, 836 } } }, { 3, 0, 0, { { 0x85, 0, 677 } } },
    { 3, 0, 0, { { 0x86, 0, 1254 } } }, { 3, 0, 0, { { 0x87, 0, 423 } } }, { 3, 0, 0, { { 0x88, 0, 520 } } },
    { 3, 0, 0, { { 0x89, 0, 969 } } },  { 3, 0, 0, { { 0x8A, 0, 458 } } }, { 3, 0, 0, { { 0x8B, 0, 363 } } },
    { 3, 0, 0, { { 0x8D, 0, 621 } } },  { 3, 0, 0, { { 0x8E, 0, 686 } } }, { 3, 0, 0, { { 0x8F, 0, 303 } } },
    { 3, 0, 0, { { 0x90, 0, 464 } } },  { 3, 0, 0, { { 0x91, 0, 433 } } }, { 3, 0, 0, { { 0x92, 0, 818 } } },
    { 3, 0, 0, { { 0x93, 0, 563 } } },  { 3, 0, 0, { { 0x94, 0, 148 } } }, { 3, 0, 0, { { 0x95, 0, 149 } } },
    { 3, 0, 0, { { 0x96, 0, 182 } } },  { 3, 0, 0, { { 0x97, 0, 183 } } },
};
#endif

/* 0x800F9E2C */
AreaSignal g_glydesBaseBAreaSignals[2] = {
    { 0x12D0020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F9E7C */
uint8_t g_quailbonGridBlockCells[24] = {
    60, 59, 8, 64, 59, 10, 65, 63, 24, 67, 60, 11, 68, 60, 12, 68, 63, 26, 68, 66, 33, 68, 68, 40,
};

/* 0x800F9E94 */
uint8_t g_quailbonTargetVariants[4] = {
    2,
    2,
    1,
    1,
};

/* 0x800F9E98 */
int16_t g_quailbonTargetSpots[8] = {
    768, -2304, -512, -1024, -1280, 256, 2816, 1792,
};

/* 0x800F9EA8 */
uint8_t g_quailbonVariants[4] = {
    0,
    0,
    1,
    0,
};

/* 0x800F9EAC */
int16_t g_quailbonSpots[9] = {
    -1536, 1024, 3072, 3584, -1024, 1024, -512, 1024, 0,
};

/* 0x800F9EBE */
uint8_t g_glydesBaseArea1Visited = 0;

/* 0x800F9EC0 */
int16_t g_glydesBasePilotSpots[10] = {
    -260, 102, 536, 200, 124, 2880, -35, -85, 2048, 0,
};

/* clang-format off */
/* 0x800FA770 */
EntitySpawn g_calbaniaEvent23Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, 236, 0, 70, 248 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA784 */
EntitySpawn g_calbaniaEvent23Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, -424, 0, 436, 2880 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA798 */
EntitySpawn g_calbaniaEvent23Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, -35, 0, -85, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA7AC */
EntitySpawn g_calbaniaEvent23Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x71, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* 0x800FAA58 */
Actor *g_quailbons[3] = {
    0,
    0,
    0,
};

/* 0x800FAA64 - Padding so the next variable starts on an 8-byte boundary */
uint32_t g_quailbonsPadding = 0;

/* 0x800FAA68 */
Actor *g_glydesBasePilots[3] = {
    0,
    0,
    0,
};

/* 0x800FAA74 */
uint32_t g_glydesBaseAreaTimer = 0;

/* 0x800FAA78 */
uint8_t g_quailbonGrid[56] = {
    0,
};

/* 0x800FAAB0 */
Model *g_quailbonTargets[4] = {
    0,
    0,
    0,
    0,
};

/* 0x800FA6EC */
extern signed char g_quadrantDirections[5];

/* 0x800FA6F1 - unused bytes */
#if MML2_REGION_JP
uint8_t g_glydesBaseBQuadrantDirectionsPadding = 0x08;
uint16_t g_glydesBaseBQuadrantDirectionsPadding2 = 0xFF08;
#else
uint8_t g_glydesBaseBQuadrantDirectionsPadding = 0x30;
uint16_t g_glydesBaseBQuadrantDirectionsPadding2 = 0x0046;
#endif

/* 0x800FA750 */
extern signed char g_areaTransitionSceneDirections[8];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_glydes_base_b_data[] = {
    {"DAT/ST31T.BIN", &g_glydesBaseArea1Visited, sizeof(g_glydesBaseArea1Visited)},
    {"DAT/ST31T.BIN", &g_glydesBaseAreaTimer, sizeof(g_glydesBaseAreaTimer)},
    {"DAT/ST31T.BIN", &g_glydesBaseBAreaSignals, sizeof(g_glydesBaseBAreaSignals)},
    {"DAT/ST31T.BIN", &g_glydesBaseFirstHintShown, sizeof(g_glydesBaseFirstHintShown)},
    {"DAT/ST31T.BIN", &g_glydesBasePilots, sizeof(g_glydesBasePilots)},
    {"DAT/ST31T.BIN", &g_glydesBaseSecondHintShown, sizeof(g_glydesBaseSecondHintShown)},
    {"DAT/ST31T.BIN", &g_quailbonGrid, sizeof(g_quailbonGrid)},
    {"DAT/ST31T.BIN", &g_quailbonTargets, sizeof(g_quailbonTargets)},
    {"DAT/ST31T.BIN", &g_quailbons, sizeof(g_quailbons)},
    {0},
};
