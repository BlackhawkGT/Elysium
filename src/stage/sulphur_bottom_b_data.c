#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"
#include "walk_routes.h"

void UpdateSulphurBottomB_CrewDeck(StageEventState *state);
void UpdateStageAreaActors(StageEventState *state);
void UpdateSaulKadaDesertArea1_Story13To20(StageEventState *state);
void UpdateSulphurBottomB_StorageRoom(StageEventState *state);
void UpdateSulphurBottomB_Area3(StageEventState *state);
void UpdateSulphurBottomB_Area4(StageEventState *state);
void UpdateSulphurBottomB_Area5(StageEventState *state);
void UpdateSulphurBottomB_Area6(StageEventState *state);

/* 0x800ED524 */
StageAreaUpdate g_sulphurBottomBAreaUpdates[] = {
    UpdateSulphurBottomB_CrewDeck, UpdateStageAreaActors,      UpdateSulphurBottomB_StorageRoom,
    UpdateSulphurBottomB_Area3,    UpdateSulphurBottomB_Area4, UpdateSulphurBottomB_Area5,
    UpdateSulphurBottomB_Area6,
};

/* 0x800ECFE8 */
AreaDoor g_sulphurBottomBArea0Doors[7] = {
    { 0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 1, { 0, 0, 1088, 2048 }, { -512, -1, -832, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x3F, 0, { 0, 0, -1072, 0 }, { 384, -1537, -1344, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x3D, 0, { 432, 0, 256, 3072 }, { 304, -1, 256, 1024 } },
    { 0x00, 1, 2, 0, MESSAGE_DOOR_LOCKED, 0x3E, 3, { -448, 0, 384, 1024 }, { 576, -1, -144, 1024 } },
    { 0x00, 1, 2, 0, MESSAGE_DOOR_LOCKED, 0x3E, 4, { -448, 0, -384, 1024 }, { 576, -1, -144, 1024 } },
    { 0x00, 1, 2, 0, MESSAGE_DOOR_LOCKED, 0x3E, 5, { 448, 0, -384, 3072 }, { -576, -1, 144, 3072 } },
    { LIST_END },
};

/* 0x800ED090 */
AreaDoor g_sulphurBottomBArea1Doors[3] = {
    { 0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { -512, 0, -960, 0 }, { 0, -1, 960, 0 } },
    { 0x00, 3, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 2, { -512, 0, 960, 2048 }, { -304, -1, -704, 2048 } },
    { LIST_END },
};

/* 0x800ED0D8 */
AreaDoor g_sulphurBottomBArea2Doors[2] = {
    { 0x00, 3, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 1, { -304, 0, -832, 0 }, { -512, -1, 832, 0 } },
    { LIST_END },
};

/* 0x800ED108 */
AreaDoor g_sulphurBottomBArea3Doors[2] = {
    { 0x00, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { 704, 0, -144, 3072 }, { -320, -1, 384, 3072 } },
    { LIST_END },
};

/* 0x800ED138 */
AreaDoor g_sulphurBottomBArea4Doors[2] = {
    { 0x00, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { 704, 0, -144, 3072 }, { -320, -1, -384, 3072 } },
    { LIST_END },
};

/* 0x800ED168 */
AreaDoor g_sulphurBottomBArea5Doors[2] = {
    { 0x00, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { -704, 0, 144, 1024 }, { 320, -1, -384, 1024 } },
    { LIST_END },
};

/* 0x800ED198 */
AreaDoor g_sulphurBottomBArea6Doors[1] = {
    { LIST_END },
};

/* 0x800ED1B0 */
AreaDoor *g_sulphurBottomBAreaDoors[7] = { g_sulphurBottomBArea0Doors, g_sulphurBottomBArea1Doors,
                                           g_sulphurBottomBArea2Doors, g_sulphurBottomBArea3Doors,
                                           g_sulphurBottomBArea4Doors, g_sulphurBottomBArea5Doors,
                                           g_sulphurBottomBArea6Doors };

extern EntitySpawn g_sulphurBottomBArea0Entities[];
extern EntitySpawn g_sulphurBottomBArea1Entities[];
extern EntitySpawn g_sulphurBottomBArea2Entities[];
extern EntitySpawn g_sulphurBottomBArea3Entities[];
extern EntitySpawn g_sulphurBottomBArea4Entities[];
extern EntitySpawn g_sulphurBottomBArea5Entities[];
extern EntitySpawn g_sulphurBottomBArea6Entities[];

/* 0x800ECF3C */
EntitySpawn *g_sulphurBottomBAreaEntities[7] = {
    g_sulphurBottomBArea0Entities, g_sulphurBottomBArea1Entities, g_sulphurBottomBArea2Entities,
    g_sulphurBottomBArea3Entities, g_sulphurBottomBArea4Entities, g_sulphurBottomBArea5Entities,
    g_sulphurBottomBArea6Entities,
};

extern ActorFunc g_sulphurBottomBTownspersonSubtypes[];

/* 0x800ECBA0 */
ActorFunc *g_sulphurBottomBSulphurBottomActorTypes[] = {
    g_sulphurBottomBTownspersonSubtypes,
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

extern ModelFunc g_sulphurBottomBEmptyModelSubtypes[];
extern ModelFunc g_sulphurBottomBModelType40Subtypes[];

/* 0x800ECC28 */
ModelFunc *g_sulphurBottomBSulphurBottomModelTypes[] = {
    g_sulphurBottomBEmptyModelSubtypes,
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
    g_sulphurBottomBModelType40Subtypes,
};

extern GroupSpawn g_sulphurBottomBSpawnGroup0[];

/* 0x800ECF70 */
GroupSpawn *g_sulphurBottomBSulphurBottomSpawnGroups[] = {
    g_sulphurBottomBSpawnGroup0,
};

extern SpawnTrigger g_sulphurBottomBAreaSpawnTriggers[];

/* 0x800ECF84 */
SpawnTrigger *g_sulphurBottomBSulphurBottomSpawnTriggers[] = {
    g_sulphurBottomBAreaSpawnTriggers, g_sulphurBottomBAreaSpawnTriggers, g_sulphurBottomBAreaSpawnTriggers,
    g_sulphurBottomBAreaSpawnTriggers, g_sulphurBottomBAreaSpawnTriggers, g_sulphurBottomBAreaSpawnTriggers,
    g_sulphurBottomBAreaSpawnTriggers,
};

extern WalkRoutePoint g_sulphurBottomBWalkRoute0[];
extern WalkRoutePoint g_sulphurBottomBWalkRoute1[];

/* 0x800ECFE0 */
WalkRoutePoint *g_sulphurBottomBSulphurBottomWalkRoutes[] = {
    g_sulphurBottomBWalkRoute0,
    g_sulphurBottomBWalkRoute1,
};

/* 0x800ECC20 */
ModelFunc g_sulphurBottomBEmptyModelSubtypes[1] = { 0 };

/* 0x800ECDEC */
BackgroundLayerSettings **g_sulphurBottomBBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800ECE08 */
uint32_t *g_sulphurBottomBBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800ECE24 */
EntitySpawn g_sulphurBottomBArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECE4C */
EntitySpawn g_sulphurBottomBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECE74 */
EntitySpawn g_sulphurBottomBArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECE9C */
EntitySpawn g_sulphurBottomBArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECEC4 */
EntitySpawn g_sulphurBottomBArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECEEC */
EntitySpawn g_sulphurBottomBArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECF14 */
EntitySpawn g_sulphurBottomBArea6Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800ECF58 */
GroupSpawn g_sulphurBottomBSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800ECF74 */
SpawnTrigger g_sulphurBottomBAreaSpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800ECFA0 */
WalkRoutePoint g_sulphurBottomBWalkRoute0[4] = {
    { { 1, 3, -1, -1 }, -448, -384 },
    { { 0, 2, -1, -1 }, -192, -448 },
    { { 1, 3, -1, -1 }, -128, 448 },
    { { 0, 2, -1, -1 }, 128, 128 },
};

/* 0x800ECFC0 */
WalkRoutePoint g_sulphurBottomBWalkRoute1[4] = {
    { { 1, 3, -1, -1 }, 448, 320 },
    { { 0, 2, -1, -1 }, 320, -448 },
    { { 1, 3, -1, -1 }, 128, 320 },
    { { 0, 2, -1, -1 }, -384, -128 },
};

/* 0x800ED20C */
AreaCamera g_sulphurBottomBAreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800ED260 */
MapTileTextures g_sulphurBottomBMapTileTextures = {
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

/* 0x800ED360 */
uint8_t g_sulphurBottomBFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800ED3E0 */
MapRenderSettings g_sulphurBottomBAreaDrawSettings[7] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* 0x800ED4DC */
AreaDoor g_sulphurBottomBArea0DoorToArea1 = {
    0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 1, { 0, 0, 1088, 2048 }, { -512, -1, -832, 2048 }
};

/* 0x800ED4F4 */
AreaDoor g_sulphurBottomBArea0DoorToArea6 = {
    0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x3E, 6, { 0, 0, 1088, 2048 }, { 0, 0, -288, 2048 }
};

/* 0x800ED50C */
AreaDoor g_sulphurBottomBArea0DoorToDeck = {
    0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x4B, 0, { 0, 0, 1088, 2048 }, { 0, -1, 0, 2048 }
};

/* clang-format off */
/* 0x800ED540 */
EntitySpawn g_stageAreaActors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 10, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_B_ASK_ME_ANYTHING }, -104, 0, 128, 65408 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 20, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_B_THANKS_FOR_HELPING }, 104, 0, 96, 128 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 21, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_B_CREW_TALK }, 392, 0, 400, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ED57C */
EntitySpawn g_sulphurBottomBStorageRoomModel1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 0, 0, 0, 32 }, -304, -384, -336, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ED590 */
EntitySpawn g_sulphurBottomBStorageRoomModel2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 64, 0, 0, 32 }, -304, -384, 336, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ED5A4 */
EntitySpawn g_sulphurBottomBStorageRoomModel3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 128, 0, 0, 32 }, 304, -384, 336, 0 },
};
/* clang-format on */

/* 0x800ED9F4 */
extern signed char g_quadrantDirections[5];

/* 0x800ED9F9 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800EDA54 */
EntitySpawn g_sulphurBottomEvent64Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDA68 */
EntitySpawn g_sulphurBottomEvent64Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDA7C */
EntitySpawn g_sulphurBottomEvent64Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};

/* 0x800EDC38 */
EntitySpawn g_sulphurBottomEvent64RepeatSlot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 2, 0, { 4, 0, 0, 255 }, 0, 0, 768, 2048 },
};

/* 0x800EDCCC */
EntitySpawn g_sulphurBottomEvent65Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDCE0 */
EntitySpawn g_sulphurBottomEvent65Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDCF4 */
EntitySpawn g_sulphurBottomEvent65Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};

/* 0x800EDDF8 */
EntitySpawn g_sulphurBottomEvent66Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDE0C */
EntitySpawn g_sulphurBottomEvent66Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDE20 */
EntitySpawn g_sulphurBottomEvent66Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};

/* 0x800EDF24 */
EntitySpawn g_sulphurBottomEvent67Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 1, 0, 0, { 4, 0, 0, 255 }, -104, 0, 128, 65408 },
};

/* 0x800EDF38 */
EntitySpawn g_sulphurBottomEvent67Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 1, 1, 0, { 4, 0, 0, 255 }, 104, 0, 96, 128 },
};

/* 0x800EDF4C */
EntitySpawn g_sulphurBottomEvent67Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x00, 1, 3, 0, { 4, 0, 0, 127 }, 392, 0, 400, 0 },
};

/* 0x800EE050 */
extern MapSpriteEntry g_sulphurBottomFloor0MapSprites[6];

/* 0x800EE080 */
extern MapSpriteEntry g_sulphurBottomFloor1MapSprites[7];

/* 0x800EE0B8 */
extern MapSpriteEntry g_sulphurBottomFloor2MapSprites[2];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_sulphur_bottom_b_data[] = {
    {"DAT/ST3ET.BIN", (void *)&g_stageAreaActors, sizeof(g_stageAreaActors)},
    {"DAT/ST3ET.BIN", (void *)&g_sulphurBottomBSulphurBottomActorTypes, sizeof(g_sulphurBottomBSulphurBottomActorTypes)},
    {"DAT/ST3ET.BIN", (void *)&g_sulphurBottomBSulphurBottomModelTypes, sizeof(g_sulphurBottomBSulphurBottomModelTypes)},
    {"DAT/ST3ET.BIN", (void *)&g_sulphurBottomBSulphurBottomSpawnGroups, sizeof(g_sulphurBottomBSulphurBottomSpawnGroups)},
    {"DAT/ST3ET.BIN", (void *)&g_sulphurBottomBSulphurBottomSpawnTriggers, sizeof(g_sulphurBottomBSulphurBottomSpawnTriggers)},
    {"DAT/ST3ET.BIN", (void *)&g_sulphurBottomBSulphurBottomWalkRoutes, sizeof(g_sulphurBottomBSulphurBottomWalkRoutes)},
    {0},
};
