#include "background_layer_data.h"
#include "area_signal.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"

#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "scalar_types.h"
void UpdateSulphurBottomDock_JunkShop_Story11To13(StageEventState *state);
void UpdateSulphurBottomDock_JunkShop_Story17To18(StageEventState *state);
void UpdateSulphurBottomDock_JunkShop_Story5To10(StageEventState *state);
void UpdateTownsperson(Actor *self);
void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateFlutter(Actor *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void PlayEventScene4(EventScene *scene);
void UpdateSulphurBottomDock_FlyingShipDock(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawn(StageEventState *state);
void UpdateIcefieldA_Area1_Story2To20(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawns_SulphurBottomDock(StageEventState *state);

/* 0x800EF31C */
ActorFunc g_sulphurBottomDockTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EF320 */
ActorFunc g_sulphurBottomDockTownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800EF324 */
ActorFunc g_sulphurBottomDockFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800EF6C8 */
EventSceneStepFunc g_sulphurBottomDockEventScenes[] = {
    RunDoorScene0, 0, RunDoorScene2, 0, PlayEventScene4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF8E8 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory0To1[] = {
    DoNothing,
    DoNothing,
};

/* 0x800EF8F0 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory2To4[] = {
    UpdateSulphurBottomDock_FlyingShipDock,
    UpdateStageAreaFirstAndSecondSpawn,
};

/* 0x800EF908 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory14To16[] = {
    UpdateSulphurBottomDock_FlyingShipDock,
    UpdateStageAreaFirstAndSecondSpawns_SulphurBottomDock,
};

extern ActorFunc g_sulphurBottomDockTownspersonSubtypes[];
extern ActorFunc g_sulphurBottomDockTownspersonTalkingNpcSubtypes[];
extern ActorFunc g_sulphurBottomDockFlutterSubtypes[];

/* 0x800EF328 */
ActorFunc *g_sulphurBottomDockActorTypes[64] = {
    /* 0x00 */ g_sulphurBottomDockTownspersonSubtypes,
    g_sulphurBottomDockTownspersonTalkingNpcSubtypes,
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
    /* 0x30 */ g_sulphurBottomDockFlutterSubtypes,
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
    0
};

/* 0x800EF428 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_sulphurBottomDockEmptyModelSubtypes[1] = { 0 };

/* 0x800EF42C */
ModelFunc *g_sulphurBottomDockModelTypes[32] = {
    /* 0x00 */ g_sulphurBottomDockEmptyModelSubtypes,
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

/* 0x800EF4AC */
SceneObjectFunc g_sulphurBottomDockObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF5D4 */
GroupSpawn g_sulphurBottomDockSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EF5EC */
GroupSpawn *g_sulphurBottomDockSpawnGroups[1] = { g_sulphurBottomDockSpawnGroup0 };

/* 0x800EF5F0 */
SpawnTrigger g_sulphurBottomDockArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EF600 */
SpawnTrigger *g_sulphurBottomDockSpawnTriggers[2] = { g_sulphurBottomDockArea0SpawnTriggers,
                                                      g_sulphurBottomDockArea0SpawnTriggers };

/* 0x800EF608 */
WalkRoutePoint g_sulphurBottomDockWalkRoute0[2] = {
    { { 1, -1, -1, -1 }, -368, -80 }, /* 0 */
    { { 0, -1, -1, -1 }, 496, -32 },  /* 1 */
};

/* 0x800EF618 */
WalkRoutePoint g_sulphurBottomDockWalkRoute1[2] = {
    { { 1, -1, -1, -1 }, 128, 32 },   /* 0 */
    { { 0, -1, -1, -1 }, -368, 288 }, /* 1 */
};

/* 0x800EF628 */
WalkRoutePoint *g_sulphurBottomDockWalkRoutes[2] = { g_sulphurBottomDockWalkRoute0, g_sulphurBottomDockWalkRoute1 };

extern StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory5To10[];
extern StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory11To13[];
extern StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory17To18[];

/* 0x800EF918 */
StageAreaUpdate *g_sulphurBottomDockAreaUpdates[19] = {
    g_sulphurBottomDockAreaUpdatesStory0To1,   g_sulphurBottomDockAreaUpdatesStory0To1,
    g_sulphurBottomDockAreaUpdatesStory2To4,   g_sulphurBottomDockAreaUpdatesStory2To4,
    g_sulphurBottomDockAreaUpdatesStory2To4,   g_sulphurBottomDockAreaUpdatesStory5To10,
    g_sulphurBottomDockAreaUpdatesStory5To10,  g_sulphurBottomDockAreaUpdatesStory5To10,
    g_sulphurBottomDockAreaUpdatesStory5To10,  g_sulphurBottomDockAreaUpdatesStory5To10,
    g_sulphurBottomDockAreaUpdatesStory5To10,  g_sulphurBottomDockAreaUpdatesStory11To13,
    g_sulphurBottomDockAreaUpdatesStory11To13, g_sulphurBottomDockAreaUpdatesStory11To13,
    g_sulphurBottomDockAreaUpdatesStory14To16, g_sulphurBottomDockAreaUpdatesStory14To16,
    g_sulphurBottomDockAreaUpdatesStory14To16, g_sulphurBottomDockAreaUpdatesStory17To18,
    g_sulphurBottomDockAreaUpdatesStory17To18,
};

/* 0x800EF8F8 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory5To10[] = {
    UpdateSulphurBottomDock_FlyingShipDock,
    UpdateSulphurBottomDock_JunkShop_Story5To10,
};

/* 0x800EF910 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory17To18[] = {
    UpdateSulphurBottomDock_FlyingShipDock,
    UpdateSulphurBottomDock_JunkShop_Story17To18,
};

/* 0x800EF900 */
StageAreaUpdate g_sulphurBottomDockAreaUpdatesStory11To13[] = {
    UpdateSulphurBottomDock_FlyingShipDock,
    UpdateSulphurBottomDock_JunkShop_Story11To13,
};

/* clang-format off */
/* 0x800EF57C */
EntitySpawn g_sulphurBottomDockArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1537, 384, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* 0x800EF5A4 */
EntitySpawn g_sulphurBottomDockArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EF5CC */
EntitySpawn *g_sulphurBottomDockAreaEntities[2] = { g_sulphurBottomDockArea0Entities,
                                                    g_sulphurBottomDockArea1Entities };

/* 0x800EF630 */
AreaDoor g_sulphurBottomDockArea0Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 896, -1536, 384, 1024 }, { 192, -1, -384, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { 384, -1536, -1600, 0 }, { 0, -1, -944, 2048 } },
    { 0x00, 4, 0, 0, MESSAGE_DOOR_LOCKED, 0x3F, 1, { -1600, -1536, 1968, 1024 }, { 576, -1, 80, 1024 } },
    { LIST_END },
};

/* 0x800EF690 */
AreaDoor g_sulphurBottomDockArea1Doors[2] = {
    { 0x00, 4, 0, 0, MESSAGE_DOOR_LOCKED, 0x3F, 0, { 704, 0, 80, 3072 }, { -1472, -1537, 1968, 3072 } },
    { LIST_END },
};

/* 0x800EF6C0 */
AreaDoor *g_sulphurBottomDockAreaDoors[2] = { g_sulphurBottomDockArea0Doors, g_sulphurBottomDockArea1Doors };

/* 0x800EF4EC */
UnitFunc g_sulphurBottomDockUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF52C */
SmallEntityFunc g_sulphurBottomDockSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF56C */
BackgroundLayerSettings **g_sulphurBottomDockBackgroundLayers[] = {
    0,
    0,
};

/* 0x800EF574 */
uint32_t *g_sulphurBottomDockBackdrops[] = {
    0,
    0,
};

/* 0x800EF708 */
AreaCamera g_sulphurBottomDockAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EF720 */
MapTileTextures g_sulphurBottomDockMapTileTextures = {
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

/* 0x800EF820 */
uint8_t g_sulphurBottomDockFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EF8A0 */
MapRenderSettings g_sulphurBottomDockAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF964 */
EntitySpawn g_sulphurBottomDockStageAreaSpawnPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1408, 736, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 1632, -1536, 512, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF98C */
EntitySpawn g_sulphurBottomDockStageAreaFirstSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 21, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_OPEN_SHOP }, 512, 0, -352, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF9A0 */
EntitySpawn g_sulphurBottomDockStageAreaSecondSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_HIDING }, -512, -289, 480, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF9B4 */
EntitySpawn g_sulphurBottomDockJunkShopStory5To10Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_ALMOST_FOUND }, -512, -289, 480, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF9C8 */
EntitySpawn g_sulphurBottomDockJunkShopStory11To13Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_NEVER_RIGHT }, -512, -289, 480, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF9DC */
EntitySpawn g_stageAreaSecondSpawns[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 6, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOTS_WORKING }, -368, -1, -80, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 1, 2, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_FOUND_FRIENDS }, 128, -1, 32, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_GOOD_FOOD }, -176, -1, 416, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EFA18 */
EntitySpawn g_sulphurBottomDockJunkShopStory17To18Actors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 6, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_BIG_NOISE }, -368, -1, -80, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 1, 2, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_HELPED_WITH_FIRE }, 128, -1, 32, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_DOCK_SERVBOT_HATES_WORK }, -176, -1, 416, 0 },
};
/* clang-format on */

/* 0x800F3554 */
extern signed char g_quadrantDirections[5];

/* 0x800F3559 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800F35C4 */
extern MapSpriteEntry g_sulphurBottomFloor0MapSprites[6];

/* 0x800F35F4 */
extern MapSpriteEntry g_sulphurBottomFloor1MapSprites[7];

/* 0x800F362C */
extern MapSpriteEntry g_sulphurBottomFloor2MapSprites[2];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_sulphur_bottom_dock_data[] = {
    {"DAT/ST3FT.BIN", (void *)&g_stageAreaSecondSpawns, sizeof(g_stageAreaSecondSpawns)},
    {"DAT/ST3FT.BIN", (void *)&g_sulphurBottomDockStageAreaFirstSpawn, sizeof(g_sulphurBottomDockStageAreaFirstSpawn)},
    {"DAT/ST3FT.BIN", (void *)&g_sulphurBottomDockStageAreaSecondSpawn, sizeof(g_sulphurBottomDockStageAreaSecondSpawn)},
    {"DAT/ST3FT.BIN", (void *)&g_sulphurBottomDockStageAreaSpawnPair, sizeof(g_sulphurBottomDockStageAreaSpawnPair)},
    {0},
};
