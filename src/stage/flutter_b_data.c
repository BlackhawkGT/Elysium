#include "background_layer_data.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flutter_stages.h"
#include "game_globals.h"
#include "player.h"
#include "scene_event_steps.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "menu_data.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "stage_data.h"

void UpdateRoll_FlutterRooms(Actor *self);
void UpdateFlutterBedroomProps(Model *self);
void RunDoorScene0(EventScene *scene);
void UpdateFlutterB_MegaMansRoom(void);
void UpdateFlutterB_RollsRoom(void);
void UpdateFlutterB_BarrellsRoom(void);

/* 0x800E98FC */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_flutterBEmptyActorSubtypes[1] = { 0 };

/* 0x800E9900 */
ActorFunc g_flutterBRollFlutterRoomsSubtypes[1] = {
    UpdateRoll_FlutterRooms,
};

/* clang-format off */
/* 0x800E9904 */
ActorFunc *g_flutterBActorTypes[32] = {
    /* 0x00 */ g_flutterBEmptyActorSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, g_flutterBRollFlutterRoomsSubtypes
};
/* clang-format on */

/* 0x800E9984 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_flutterBEmptyModelSubtypes[1] = { 0 };

/* 0x800E9988 */
ModelFunc g_flutterBFlutterBedroomPropsSubtypes[1] = {
    UpdateFlutterBedroomProps,
};

/* 0x800E998C */
ModelFunc *g_flutterBModelTypes[2] = {
    g_flutterBEmptyModelSubtypes,          /* 0x00 */
    g_flutterBFlutterBedroomPropsSubtypes, /* 0x01 */
};

/* 0x800E99B8 */
EntitySpawn g_flutterBArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E99E0 */
EntitySpawn g_flutterBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E9A08 */
EntitySpawn g_flutterBArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E9A30 */
EntitySpawn *g_flutterBAreaEntities[3] = {
    g_flutterBArea0Entities,
    g_flutterBArea1Entities,
    g_flutterBArea2Entities,
};

/* 0x800E9A3C */
GroupSpawn g_flutterBSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800E9A54 */
GroupSpawn *g_flutterBSpawnGroups[1] = {
    g_flutterBSpawnGroup0,
};

/* 0x800E9A58 */
SpawnTrigger g_flutterBAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800E9A68 */
SpawnTrigger *g_flutterBSpawnTriggers[3] = {
    g_flutterBAreas0To2SpawnTriggers,
    g_flutterBAreas0To2SpawnTriggers,
    g_flutterBAreas0To2SpawnTriggers,
};

/* clang-format off */
/* 0x800E9A74 */
AreaDoor g_flutterBArea0Doors[2] = {
    { 0x02, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 448, 0, -128, 3072 }, { 32, 0, -256, 3072 } },
    { LIST_END },
};

/* 0x800E9AA4 */
AreaDoor g_flutterBArea1Doors[2] = {
    { 0x03, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 448, 0, -128, 3072 }, { 32, 0, 256, 3072 } },
    { LIST_END },
};

/* 0x800E9AD4 */
AreaDoor g_flutterBArea2Doors[2] = {
    { 0x04, 2, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 448, 0, -128, 3072 }, { 32, 0, 768, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800E9B04 */
AreaDoor *g_flutterBAreaDoors[3] = {
    g_flutterBArea0Doors,
    g_flutterBArea1Doors,
    g_flutterBArea2Doors,
};

/* Scene 0 is the door scene. */
/* 0x800E9B10 */
EventSceneStepFunc g_flutterBEventScenes[1] = {
    RunDoorScene0,
};

/* 0x800E9DFC */
void (*g_flutterBAreaScripts[3])(void) = {
    UpdateFlutterB_MegaMansRoom,
    UpdateFlutterB_RollsRoom,
    UpdateFlutterB_BarrellsRoom,
};

/* 0x800E9994 */
SceneObjectFunc g_flutterBObjectTypes[] = {
    0,
};

/* 0x800E9998 */
UnitFunc g_flutterBUnitTypes[] = {
    0,
};

/* 0x800E999C */
SmallEntityFunc g_flutterBSmallTypes[] = {
    0,
};

/* 0x800E99A0 */
BackgroundLayerSettings **g_flutterBBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800E99AC */
uint32_t *g_flutterBBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800E9B14 */
AreaCamera g_flutterBAreaCameras[3] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800E9B38 */
MapTileTextures g_flutterBMapTileTextures = {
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

/* 0x800E9C38 */
uint32_t g_flutterBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E9CB8 */
MapRenderSettings g_flutterBAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 },
      1,
      13107,
      0,
      66,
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
      1,
      13107,
      0,
      66,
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
      1,
      13107,
      0,
      66,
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

/* 0x800E9D24 */
FlutterRollsRoomSpawns g_flutterRollsRoomSpawns = {
    { { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, -136, -64, -464, 2048 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, -208, 0, -256, 3072 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, -158, -336, -179, 2056 } },
        0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, -280, 0, -96, 3072 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 4, 0, { 0, 0, 0, 0 }, -256, -64, 48, 0 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 5, 0, { 0, 0, 0, 0 }, 344, -112, -440, 2048 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 6, 0, { 0, 0, 0, 0 }, -96, -144, 256, 0 } }, 0xFFFFFFFF },
      { { { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 7, 0, { 0, 0, 0, 0 }, -64, 0, -480, 3072 } }, 0xFFFFFFFF } },
    { { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x1F, 0, 0, 0, { 0, 128, 0, 0 }, -304, 0, 128, 2048 } }
};

/* 0x800E9DF8 */
/* The list end after Roll's record, as after each prop record. */
uint32_t g_flutterRollsRoomRollListEnd = 0xFFFFFFFF;

/* 0x800EB7F0 */
extern signed char g_quadrantDirections[5];

/* 0x800EB7F5 - unused bytes */
#if MML2_REGION_JP
extern uint8_t g_quadrantDirectionsPadding;
uint16_t g_flutterBQuadrantDirectionsPadding2 = 0;
#else
extern uint8_t g_quadrantDirectionsPadding;
uint16_t g_flutterBQuadrantDirectionsPadding2 = 0x9222;
#endif

/* 0x800EB8E8 */
DiaryMenuStateWord g_diaryMenu = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0 }, 0, { 0, 0 } } };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_flutter_b_data[] = {
    {"DAT/ST05T.BIN", (void *)&g_flutterBQuadrantDirectionsPadding2, sizeof(g_flutterBQuadrantDirectionsPadding2)},
    {0},
};
