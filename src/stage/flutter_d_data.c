#include "background_layer_data.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flutter_stages.h"
#include "player.h"
#include "scene_event_steps.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "callbacks.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"

void UpdateDropship_FlutterHangar(Actor *self);
void RunDoorScene0(EventScene *scene);
void RunEventScene9(EventScene *scene);

/* 0x800E854C */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_flutterDEmptyActorSubtypes[1] = { 0 };

/* 0x800E8550 */
ActorFunc g_flutterDDropshipSubtypes[1] = {
    UpdateDropship_FlutterHangar,
};

/* clang-format off */
/* 0x800E8554 */
ActorFunc *g_flutterDActorTypes[110] = {
    /* 0x00 */ g_flutterDEmptyActorSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x68 */ 0, 0, 0, 0, 0, g_flutterDDropshipSubtypes
};
/* clang-format on */

/* 0x800E870C */
/* Unused model type 0 has one null subtype. */
ModelFunc g_flutterDEmptyModelSubtypes[1] = { 0 };

/* 0x800E8710 */
ModelFunc *g_flutterDModelTypes[1] = {
    g_flutterDEmptyModelSubtypes, /* 0x00 */
};

/* 0x800E8738 */
EntitySpawn g_flutterDArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -768, -1, 256, 3072 },
    { LIST_END },
};

/* 0x800E8760 */
EntitySpawn g_flutterDArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E8788 */
EntitySpawn g_flutterDArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800E87B0 */
EntitySpawn *g_flutterDAreaEntities[3] = {
    g_flutterDArea0Entities,
    g_flutterDArea1Entities,
    g_flutterDArea2Entities,
};

/* 0x800E87BC */
GroupSpawn g_flutterDSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800E87D4 */
GroupSpawn *g_flutterDSpawnGroups[1] = {
    g_flutterDSpawnGroup0,
};

/* 0x800E87D8 */
SpawnTrigger g_flutterDAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800E87E8 */
SpawnTrigger *g_flutterDSpawnTriggers[3] = {
    g_flutterDAreas0To2SpawnTriggers,
    g_flutterDAreas0To2SpawnTriggers,
    g_flutterDAreas0To2SpawnTriggers,
};

/* clang-format off */
/* 0x800E87F4 */
AreaDoor g_flutterDArea0Doors[4] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x06, 0, { -864, 0, 256, 1024 }, { -640, -1, 768, 3072 } },
    { 0x0D, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x07, 2, { 256, 0, 448, 2048 },  { 0, 0, -416, 2048 } },
    { 0x0C, 1, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x07, 1, { 256, 0, -448, 0 }, { 128, 0, 704, 0 } },
    { LIST_END },
};

/* 0x800E8854 */
AreaDoor g_flutterDArea1Doors[3] = {
    { 0x0C, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x07, 0, { 128, 0, 800, 2048 },  { 256, 0, -352, 2048 } },
    { 0x06, 2, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x04, 2, { 128, 0, -448, 0 }, { 128, 0, 352, 0 } },
    { LIST_END },
};

/* 0x800E889C */
AreaDoor g_flutterDArea2Doors[2] = {
    { 0x0D, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x07, 0, { 0, 0, -512, 0 }, { 256, 0, 352, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800E88CC */
AreaDoor *g_flutterDAreaDoors[3] = {
    g_flutterDArea0Doors,
    g_flutterDArea1Doors,
    g_flutterDArea2Doors,
};

/* Scene 0 is the door scene. */
/* 0x800E88D8 */
EventSceneStepFunc g_flutterDEventScenes[10] = {
    RunDoorScene0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene9,
};

void UpdateFlutterD_Hangar(void);
void FlutterD_DoNothing(void);
void FlutterD_DoNothing2(void);

/* 0x800E8B28 */
void (*g_flutterDAreaScripts[])(void) = {
    FlutterD_DoNothing,
    UpdateFlutterD_Hangar,
    FlutterD_DoNothing2,
};

/* 0x800E8720 */
BackgroundLayerSettings **g_flutterDBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800E872C */
uint32_t *g_flutterDBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800E8900 */
AreaCamera g_flutterDAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800E8924 */
MapTileTextures g_flutterDMapTileTextures = {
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

/* 0x800E8A24 */
uint32_t g_flutterDFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E8AA4 */
MapRenderSettings g_flutterDAreaDrawSettings[3] = {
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

/* clang-format off */
/* 0x800E8B10 */
EntitySpawn g_flutterDHangarDropship = {
    ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x6D, 0, 0, 0, { 0, 0, 0, 0 }, 0, 152, 176, 1024
};
/* clang-format on */

/* 0x800E8B24 */
uint32_t g_flutterDHangarDropshipListEnd = 0xFFFFFFFF;

/* 0x800E8BD0 */
extern signed char g_quadrantDirections[5];

/* 0x800E8BD5 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;
