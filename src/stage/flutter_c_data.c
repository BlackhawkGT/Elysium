#include "background_layer_data.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flutter_stages.h"
#include "player.h"
#include "scene_event_steps.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "handler_tables.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"

void UpdateFlutterLivingAreaProps(Model *self);
void RunDoorScene0(EventScene *scene);
void RunEventScene9(EventScene *scene);

/* 0x800E89C0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_flutterCEmptyActorSubtypes[1] = { 0 };

/* 0x800E89C4 */
ActorFunc *g_flutterCActorTypes[1] = {
    g_flutterCEmptyActorSubtypes, /* 0x00 */
};

/* 0x800E89C8 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_flutterCEmptyModelSubtypes[1] = { 0 };

/* 0x800E89CC */
ModelFunc g_flutterCFlutterLivingAreaPropsSubtypes[1] = {
    UpdateFlutterLivingAreaProps,
};

/* 0x800E89D0 */
ModelFunc *g_flutterCModelTypes[2] = {
    g_flutterCEmptyModelSubtypes,             /* 0x00 */
    g_flutterCFlutterLivingAreaPropsSubtypes, /* 0x01 */
};

/* 0x800E8A14 */
EntitySpawn g_flutterCArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 768, -1, 768, 1024 },
    { LIST_END },
};

/* 0x800E8A3C */
EntitySpawn g_flutterCArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1, 0, 2048 },
    { LIST_END },
};

/* 0x800E8A64 */
EntitySpawn g_flutterCArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 256, 1024 },
    { LIST_END },
};

/* 0x800E8A8C */
EntitySpawn g_flutterCArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1, 256, 0 },
    { LIST_END },
};

/* 0x800E8AB4 */
EntitySpawn g_flutterCArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1, 512, 0 },
    { LIST_END },
};

/* 0x800E8ADC */
EntitySpawn g_flutterCArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 256, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E8B04 */
EntitySpawn *g_flutterCAreaEntities[6] = {
    g_flutterCArea0Entities, g_flutterCArea1Entities, g_flutterCArea2Entities,
    g_flutterCArea3Entities, g_flutterCArea4Entities, g_flutterCArea5Entities,
};

/* 0x800E8B1C */
GroupSpawn g_flutterCSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800E8B34 */
GroupSpawn *g_flutterCSpawnGroups[1] = {
    g_flutterCSpawnGroup0,
};

/* 0x800E8B38 */
SpawnTrigger g_flutterCAreas0To5SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800E8B48 */
SpawnTrigger *g_flutterCSpawnTriggers[6] = {
    g_flutterCAreas0To5SpawnTriggers, g_flutterCAreas0To5SpawnTriggers, g_flutterCAreas0To5SpawnTriggers,
    g_flutterCAreas0To5SpawnTriggers, g_flutterCAreas0To5SpawnTriggers, g_flutterCAreas0To5SpawnTriggers,
};

/* clang-format off */
/* 0x800E8B60 */
AreaDoor g_flutterCArea0Doors[6] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 856, 0, 768, 3072 },   { 64, -1, 952, 0 } },
    { 0x00, 0, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x07, 0, { -848, 0, 768, 1024 },  { -768, -1, 256, 3072 } },
    { 0x08, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 1, { -256, 0, 960, 2048 },  { 256, -1, -128, 2048 } },
    { 0x09, 3, 0x00, 0, MESSAGE_FLUTTER_C_LIVING_ROOM_DAMAGED, 0x06, 2, { -448, 0, 128, 1024 },  { 128, -1, 256, 1024 } },
    { 0x07, 1, 0x00, 0, MESSAGE_FLUTTER_C_LIVING_ROOM_DAMAGED, 0x06, 3, { -256, 0, -448, 0 }, { -112, -1, 320, 0 } },
    { LIST_END },
};

/* 0x800E8BF0 */
AreaDoor g_flutterCArea1Doors[2] = {
    { 0x08, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 0, { 256, 0, -256, 0 }, { -256, -1, 832, 0 } },
    { LIST_END },
};

/* 0x800E8C20 */
AreaDoor g_flutterCArea2Doors[2] = {
    { 0x09, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 0, { 256, 0, 256, 3072 }, { -320, -1, 128, 3072 } },
    { LIST_END },
};

/* 0x800E8C50 */
AreaDoor g_flutterCArea3Doors[4] = {
    { 0x07, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 0, { -112, 0, 448, 2048 },  { -256, -1, -320, 2048 } },
    { 0x0A, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 4, { -112, 0, -448, 0 }, { 128, -1, 704, 0 } },
    { 0x0B, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 5, { 272, 0, -448, 0 },  { 256, -1, 128, 0 } },
    { LIST_END },
};

/* 0x800E8CB0 */
AreaDoor g_flutterCArea4Doors[2] = {
    { 0x0A, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 3, { 128, 0, 832, 2048 }, { -112, -1, -320, 2048 } },
    { LIST_END },
};

/* 0x800E8CE0 */
AreaDoor g_flutterCArea5Doors[2] = {
    { 0x0B, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x06, 3, { 256, 0, 256, 2048 }, { 272, -1, -320, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800E8D10 */
AreaDoor *g_flutterCAreaDoors[6] = {
    g_flutterCArea0Doors, g_flutterCArea1Doors, g_flutterCArea2Doors,
    g_flutterCArea3Doors, g_flutterCArea4Doors, g_flutterCArea5Doors,
};

/* Scene 0 is the door scene. */
/* 0x800E8D28 */
EventSceneStepFunc g_flutterCEventScenes[10] = {
    RunDoorScene0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene9,
};

void FlutterC_CheckEventSceneRequest(StageEventState *state);
void FlutterC_CheckEventSceneRequest2(StageEventState *state);
void FlutterC_CheckEventSceneRequest3(StageEventState *state);
void UpdateFlutterC_LivingRoom(void);
void UpdateFlutterC_Kitchen(void);
void UpdateFlutterC_Bathroom(void);

/* 0x800E8FF0 */
Handler g_flutterCAreaScripts[] = {
    FlutterC_CheckEventSceneRequest, FlutterC_CheckEventSceneRequest2, FlutterC_CheckEventSceneRequest3,
    UpdateFlutterC_LivingRoom,       UpdateFlutterC_Kitchen,           UpdateFlutterC_Bathroom,
};

/* 0x800E89D8 in DAT/ST06T.BIN */
SceneObjectFunc g_flutterCObjectTypes[] = {
    0,
};

/* 0x800E89DC in DAT/ST06T.BIN */
UnitFunc g_flutterCUnitTypes[] = {
    0,
};

/* 0x800E89E0 in DAT/ST06T.BIN */
SmallEntityFunc g_flutterCSmallTypes[] = {
    0,
};

/* 0x800E89E4 */
BackgroundLayerSettings **g_flutterCBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800E89FC */
uint32_t *g_flutterCBackdrops[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800E8D50 */
AreaCamera g_flutterCAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800E8D98 */
MapTileTextures g_flutterCMapTileTextures = {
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

/* 0x800E8E98 */
uint32_t g_flutterCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E8F18 */
MapRenderSettings g_flutterCAreaDrawSettings[6] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
      2,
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
      0,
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
      0,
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
      0,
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
      0,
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

/* 0x800E910C */
extern signed char g_quadrantDirections[5];

/* 0x800E9111 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_flutter_c_data[] = {
    {"DAT/ST06T.BIN", (void *)&g_flutterCActorTypes, sizeof(g_flutterCActorTypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea0Doors, sizeof(g_flutterCArea0Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea0Entities, sizeof(g_flutterCArea0Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea1Doors, sizeof(g_flutterCArea1Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea1Entities, sizeof(g_flutterCArea1Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea2Doors, sizeof(g_flutterCArea2Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea2Entities, sizeof(g_flutterCArea2Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea3Doors, sizeof(g_flutterCArea3Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea3Entities, sizeof(g_flutterCArea3Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea4Doors, sizeof(g_flutterCArea4Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea4Entities, sizeof(g_flutterCArea4Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea5Doors, sizeof(g_flutterCArea5Doors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCArea5Entities, sizeof(g_flutterCArea5Entities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreaCameras, sizeof(g_flutterCAreaCameras)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreaDoors, sizeof(g_flutterCAreaDoors)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreaDrawSettings, sizeof(g_flutterCAreaDrawSettings)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreaEntities, sizeof(g_flutterCAreaEntities)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreaScripts, sizeof(g_flutterCAreaScripts)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCAreas0To5SpawnTriggers, sizeof(g_flutterCAreas0To5SpawnTriggers)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCBackdrops, sizeof(g_flutterCBackdrops)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCBackgroundLayers, sizeof(g_flutterCBackgroundLayers)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCEmptyActorSubtypes, sizeof(g_flutterCEmptyActorSubtypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCEmptyModelSubtypes, sizeof(g_flutterCEmptyModelSubtypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCEventScenes, sizeof(g_flutterCEventScenes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCFlutterLivingAreaPropsSubtypes, sizeof(g_flutterCFlutterLivingAreaPropsSubtypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCFogLevels, sizeof(g_flutterCFogLevels)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCMapTileTextures, sizeof(g_flutterCMapTileTextures)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCModelTypes, sizeof(g_flutterCModelTypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCObjectTypes, sizeof(g_flutterCObjectTypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCSmallTypes, sizeof(g_flutterCSmallTypes)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCSpawnGroup0, sizeof(g_flutterCSpawnGroup0)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCSpawnGroups, sizeof(g_flutterCSpawnGroups)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCSpawnTriggers, sizeof(g_flutterCSpawnTriggers)},
    {"DAT/ST06T.BIN", (void *)&g_flutterCUnitTypes, sizeof(g_flutterCUnitTypes)},
    {"DAT/ST07T.BIN", (void *)&g_flutterCObjectTypes, sizeof(g_flutterCObjectTypes)},
    {"DAT/ST07T.BIN", (void *)&g_flutterCSmallTypes, sizeof(g_flutterCSmallTypes)},
    {"DAT/ST07T.BIN", (void *)&g_flutterCUnitTypes, sizeof(g_flutterCUnitTypes)},
    {0},
};
