#include "background_layer_data.h"
#include "area_signal.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "scene_script.h"
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateRuinsElevator(Model *self);

/* 0x800EADF8 */
ActorFunc g_elysiumMastersRoomTownspersonSubtypes[1] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x800EAE80 */
ModelFunc g_elysiumMastersRoomRuinsElevatorSubtypes[1] = {
    UpdateRuinsElevator,
};

void RunDoorScene2(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800EB088 */
EventSceneStepFunc g_elysiumMastersRoomEventScenes[] = {
    0, 0, RunDoorScene2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x800EADF4 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_elysiumMastersRoomEmptyActorSubtypes[1] = { 0 };

/* 0x800EADFC */
ActorFunc *g_elysiumMastersRoomActorTypes[32] = {
    /* 0x00 */ g_elysiumMastersRoomEmptyActorSubtypes,
    g_elysiumMastersRoomTownspersonSubtypes,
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

/* 0x800EAE7C */
/* Unused model type 0 has one null subtype. */
ModelFunc g_elysiumMastersRoomEmptyModelSubtypes[1] = { 0 };

/* 0x800EAE84 */
ModelFunc *g_elysiumMastersRoomModelTypes[32] = {
    /* 0x00 */ g_elysiumMastersRoomEmptyModelSubtypes,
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
    g_elysiumMastersRoomRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800EB00C */
GroupSpawn g_elysiumMastersRoomSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EB024 */
GroupSpawn *g_elysiumMastersRoomSpawnGroups[1] = { g_elysiumMastersRoomSpawnGroup0 };

/* 0x800EB028 */
SpawnTrigger g_elysiumMastersRoomArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EB038 */
SpawnTrigger *g_elysiumMastersRoomSpawnTriggers[1] = {
    g_elysiumMastersRoomArea0SpawnTriggers,
};

/* clang-format off */
/* 0x800EAFCC */
EntitySpawn g_elysiumMastersRoomArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -161, -1024, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 1, 1, 0, 0 }, 0, -160,   512,    0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800EB008 */
EntitySpawn *g_elysiumMastersRoomAreaEntities[1] = { g_elysiumMastersRoomArea0Entities };

/* 0x800EB03C */
AreaDoor g_elysiumMastersRoomArea0Doors[3] = {
    { 0x00, 0, 16, 0, MESSAGE_DOOR_LOCKED, 0x40, 0, { 0, -160, -1112, 0 }, { 0, -1024, -1408, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 0, { 0, -160, 512, 2048 }, { 0, -1, 512, 0 } },
    { LIST_END },
};

/* 0x800EB084 */
AreaDoor *g_elysiumMastersRoomAreaDoors[1] = { g_elysiumMastersRoomArea0Doors };

/* 0x800EAF04 */
SceneObjectFunc g_elysiumMastersRoomObjectTypes[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAF44 */
UnitFunc g_elysiumMastersRoomUnitTypes[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAF84 */
SmallEntityFunc g_elysiumMastersRoomSmallTypes[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAFC4 */
BackgroundLayerSettings **g_elysiumMastersRoomBackgroundLayers[] = {
    0,
};

/* 0x800EAFC8 */
uint32_t *g_elysiumMastersRoomBackdrops[] = {
    0,
};

/* 0x800EB0C4 */
AreaCamera g_elysiumMastersRoomAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EB0D0 */
MapTileTextures g_elysiumMastersRoomMapTileTextures = {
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

/* 0x800EB1D0 */
uint32_t g_elysiumMastersRoomFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800EB250 */
MapRenderSettings g_elysiumMastersRoomAreaDrawSettings[1] = {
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

/* 0x800EB830 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800EB858 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800EB880 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800EB8A8 */
extern SceneWord g_eventScene14CameraScript3[10];
