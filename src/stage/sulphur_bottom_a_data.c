#include "background_layer_data.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "player.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"

void UpdateTownsperson(Actor *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void UpdateStageAreaSpawn(StageEventState *state);
void UpdateStageAreaSpawn_YosyonkeD(StageEventState *state);
void UpdateStageAreaSpawn_SulphurBottomA(StageEventState *state);
void UpdateStageAreaSpawn_PoktePlains(StageEventState *state);
void UpdateStageAreaSpawn_IcefieldC(StageEventState *state);
void UpdateStageAreaSpawn_CalincaTundraA(StageEventState *state);
void UpdateStageAreaSpawnPair(StageEventState *state);
void UpdateSulphurBottomDock_FlyingShipDock(StageEventState *state);
void UpdateSulphurBottomA_Area1_Story14To16(StageEventState *state);
void SulphurBottomA_DoNothing(StageEventState *state);
void SulphurBottomA_DoNothing2(StageEventState *state);
void UpdateTownsperson_SulphurBottomVariant1(Actor *self);
void UpdateBobbingRuinsItem(Model *self);

/* 0x800EA8B4 */
ActorFunc g_sulphurBottomATownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EAD00 in DAT/ST3DT.BIN */
EventSceneStepFunc g_sulphurBottomAEventScenes[] = {
    RunDoorScene0, 0, RunDoorScene2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAF80 */
StageAreaUpdate g_emptyFourAreaUpdates[] = {
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
};

/* 0x800EAFC0 */
StageAreaUpdate g_sulphurBottomAAreaUpdatesStory14To16[] = {
    UpdateStageAreaSpawn_SulphurBottomA,
    UpdateSulphurBottomA_Area1_Story14To16,
    SulphurBottomA_DoNothing,
    SulphurBottomA_DoNothing2,
};

/* 0x800ECB98 */
ActorFunc g_sulphurBottomBTownspersonSubtypes[] = {
    UpdateTownsperson,
    UpdateTownsperson_SulphurBottomVariant1,
};

/* 0x800ECC24 */
ModelFunc g_sulphurBottomBModelType40Subtypes[] = {
    UpdateBobbingRuinsItem,
};

void SulphurBottomA_UpdateGuestDeck_Story2To4(StageEventState *state);
void UpdateSulphurBottomA_Area3_Story5To10(StageEventState *state);

void SulphurBottomA_UpdateGuestDeck_Story2To4_3(StageEventState *state);
void UpdateSulphurBottomA_Area3_Story2To4(StageEventState *state);
void SulphurBottomA_UpdateGuestDeck_Story2To4_5(StageEventState *state);
void UpdateSulphurBottomA_Area2(StageEventState *state);
void UpdateSulphurBottomA_Area1_Story2To4(StageEventState *state);
void UpdateSulphurBottomA_Area1_Story11To13(StageEventState *state);
void SulphurBottomA_DoNothing4(StageEventState *state);
void SulphurBottomA_DoNothing5(StageEventState *state);
void SulphurBottomA_DoNothing6(StageEventState *state);
void SulphurBottomA_DoNothing7(StageEventState *state);
void SulphurBottomA_DoNothing8(StageEventState *state);
void SulphurBottomA_DoNothing9(StageEventState *state);

/* 0x800EAF90 */
StageAreaUpdate g_sulphurBottomAAreaUpdatesStory2To4[] = {
    SulphurBottomA_UpdateGuestDeck_Story2To4_3,
    UpdateSulphurBottomA_Area1_Story2To4,
    SulphurBottomA_DoNothing4,
    UpdateSulphurBottomA_Area3_Story2To4,
};

/* 0x800EA8B8 in DAT/ST3DT.BIN */
ActorFunc *g_sulphurBottomActorTypes[32] = {
    /* 0x00 */ g_sulphurBottomATownspersonSubtypes,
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

/* 0x800EA938 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_sulphurBottomAEmptyModelSubtypes[1] = { 0 };

/* 0x800EA93C in DAT/ST3DT.BIN */
ModelFunc *g_sulphurBottomModelTypes[32] = {
    /* 0x00 */ g_sulphurBottomAEmptyModelSubtypes,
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

/* 0x800EA9BC in DAT/ST3DT.BIN, 0x800ECD2C in DAT/ST3ET.BIN */
SceneObjectFunc g_sulphurBottomAObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAA9C */
EntitySpawn g_sulphurBottomAArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EAAC4 */
EntitySpawn g_sulphurBottomAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EAAEC */
EntitySpawn g_sulphurBottomAArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EAB14 */
EntitySpawn g_sulphurBottomAArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EAB3C in DAT/ST3DT.BIN */
EntitySpawn *g_sulphurBottomAAreaEntities[4] = { g_sulphurBottomAArea0Entities, g_sulphurBottomAArea1Entities,
                                                 g_sulphurBottomAArea2Entities, g_sulphurBottomAArea3Entities };

/* 0x800EAB4C */
GroupSpawn g_sulphurBottomASpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EAB64 in DAT/ST3DT.BIN */
GroupSpawn *g_sulphurBottomSpawnGroups[1] = { g_sulphurBottomASpawnGroup0 };

/* 0x800EAB68 */
SpawnTrigger g_sulphurBottomAArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EAB78 in DAT/ST3DT.BIN */
SpawnTrigger *g_sulphurBottomSpawnTriggers[4] = { g_sulphurBottomAArea0SpawnTriggers,
                                                  g_sulphurBottomAArea0SpawnTriggers,
                                                  g_sulphurBottomAArea0SpawnTriggers,
                                                  g_sulphurBottomAArea0SpawnTriggers };

/* 0x800EAB88 */
WalkRoutePoint g_sulphurBottomAWalkRoute0[4] = {
    { { 1, 3, -1, -1 }, -448, -384 }, /* 0 */
    { { 0, 2, -1, -1 }, -192, -448 }, /* 1 */
    { { 1, 3, -1, -1 }, -128, 448 },  /* 2 */
    { { 0, 2, -1, -1 }, 128, 128 },   /* 3 */
};

/* 0x800EABA8 */
WalkRoutePoint g_sulphurBottomAWalkRoute1[4] = {
    { { 1, 3, -1, -1 }, 448, 320 },   /* 0 */
    { { 0, 2, -1, -1 }, 320, -448 },  /* 1 */
    { { 1, 3, -1, -1 }, 128, 320 },   /* 2 */
    { { 0, 2, -1, -1 }, -384, -128 }, /* 3 */
};

/* 0x800EABC8 in DAT/ST3DT.BIN */
WalkRoutePoint *g_sulphurBottomWalkRoutes[2] = { g_sulphurBottomAWalkRoute0, g_sulphurBottomAWalkRoute1 };

/* clang-format off */
/* 0x800EABD0 */
AreaDoor g_sulphurBottomAArea0Doors[6] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x3E, 0, { 432, 0, 256, 3072 },   { 304, -1, 256, 1024 } },
    { 0x01, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x3D, 1, { -448, 0, 384, 1024 },  { 576, -1, -144, 1024 } },
    { 0x00, 1, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x3D, 2, { -448, 0, -384, 1024 }, { 576, -1, -144, 1024 } },
    { 0x00, 1, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x3D, 3, { 448, 0, -384, 3072 },  { -576, -1, 144, 3072 } },
    { 0x02, 0, 0x00, 0, MESSAGE_SULPHUR_BOTTOM_A_EMERGENCY_ELEVATOR, 0x3E, 0, { 0, 0, -1072, 0 },   { 304, -1, 256, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EAC60 */
AreaDoor g_sulphurBottomAArea1Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x3D, 0, { 704, 0, -144, 3072 }, { -320, -1, 384, 3072 } },
    { LIST_END },
};

/* 0x800EAC90 */
AreaDoor g_sulphurBottomAArea2Doors[2] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x3D, 0, { 704, 0, -144, 3072 }, { -320, -1, -384, 3072 } },
    { LIST_END },
};

/* 0x800EACC0 */
AreaDoor g_sulphurBottomAArea3Doors[2] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x3D, 0, { -704, 0, 144, 1024 }, { 320, -1, -384, 1024 } },
    { LIST_END },
};

/* 0x800EACF0 in DAT/ST3DT.BIN */
AreaDoor *g_sulphurBottomAAreaDoors[4] = { g_sulphurBottomAArea0Doors, g_sulphurBottomAArea1Doors,
                                           g_sulphurBottomAArea2Doors, g_sulphurBottomAArea3Doors };

void UpdateSulphurBottomA_Area1_Story5To10(StageEventState *state);
void SulphurBottomA_DoNothing3(StageEventState *state);

/* 0x800EAFA0 */
StageAreaUpdate g_sulphurBottomAAreaUpdatesStory5To10[] = {
    SulphurBottomA_UpdateGuestDeck_Story2To4,
    UpdateSulphurBottomA_Area1_Story5To10,
    SulphurBottomA_DoNothing3,
    UpdateSulphurBottomA_Area3_Story5To10,
};

/* 0x800EAFB0 */
StageAreaUpdate g_sulphurBottomAAreaUpdatesStory11To13[] = {
    SulphurBottomA_UpdateGuestDeck_Story2To4_5,
    UpdateSulphurBottomA_Area1_Story11To13,
    UpdateSulphurBottomA_Area2,
    SulphurBottomA_DoNothing5,
};

/* 0x800EAFD0 */
StageAreaUpdate g_sulphurBottomAAreaUpdatesStory17To20[] = {
    SulphurBottomA_DoNothing6,
    SulphurBottomA_DoNothing7,
    SulphurBottomA_DoNothing8,
    SulphurBottomA_DoNothing9,
};

/* 0x800EAFE0 */
StageAreaUpdate *g_sulphurBottomAAreaUpdates[] = {
    g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
    g_sulphurBottomAAreaUpdatesStory2To4,
    g_sulphurBottomAAreaUpdatesStory2To4,
    g_sulphurBottomAAreaUpdatesStory2To4,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory5To10,
    g_sulphurBottomAAreaUpdatesStory11To13,
    g_sulphurBottomAAreaUpdatesStory11To13,
    g_sulphurBottomAAreaUpdatesStory11To13,
    g_sulphurBottomAAreaUpdatesStory14To16,
    g_sulphurBottomAAreaUpdatesStory14To16,
    g_sulphurBottomAAreaUpdatesStory14To16,
    g_sulphurBottomAAreaUpdatesStory17To20,
    g_sulphurBottomAAreaUpdatesStory17To20,
    g_sulphurBottomAAreaUpdatesStory17To20,
    g_sulphurBottomAAreaUpdatesStory17To20,
};

/* 0x800EA9FC in DAT/ST3DT.BIN */
UnitFunc g_sulphurBottomAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAA3C in DAT/ST3DT.BIN */
SmallEntityFunc g_sulphurBottomASmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAA7C */
BackgroundLayerSettings **g_sulphurBottomABackgroundLayers[] = {
    0,
    0,
    0,
    0,
};

/* 0x800EAA8C */
uint32_t *g_sulphurBottomABackdrops[] = {
    0,
    0,
    0,
    0,
};

/* 0x800EAD40 */
AreaCamera g_sulphurBottomAAreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EAD70 */
MapTileTextures g_sulphurBottomAMapTileTextures = {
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

/* 0x800EAE70 */
uint8_t g_sulphurBottomAFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EAEF0 */
MapRenderSettings g_sulphurBottomAAreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 2, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EB034 */
EntitySpawn g_sulphurBottomAStageAreaSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 21, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_A_ROOM_SEALED }, -192, 0, 640, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EB048 */
EntitySpawn g_sulphurBottomAStageAreaSpawnPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 42, 0, { 0, 128, 0, MESSAGE_SULPHUR_BOTTOM_A_ONE_KEY_LEFT }, -256, -1, -128, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 50, 0, { 0, 202, 0, MESSAGE_SULPHUR_BOTTOM_A_SHE_IS_ASLEEP }, -464, -1, -448, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EB070 */
EntitySpawn g_sulphurBottomAArea3Story2To4Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 2, 0, MESSAGE_SULPHUR_BOTTOM_A_SERVBOT_LEFT_BEHIND }, 64, -1, 448, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EB084 */
EntitySpawn g_sulphurBottomAArea3Story5To10Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 0, 2, 0, MESSAGE_SULPHUR_BOTTOM_A_SERVBOT_HUNGRY }, 64, -1, 448, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EB098 */
EntitySpawn g_sulphurBottomAArea2Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 9, 0, { 1, 2, 0, MESSAGE_SULPHUR_BOTTOM_A_SERVBOT_UKULELE }, 40, -1, -40, 3072 },
};
/* clang-format on */

/* 0x800EB44C */
extern signed char g_quadrantDirections[5];

/* 0x800EB451 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800EB4AC */
MapSpriteEntry g_sulphurBottomFloor0MapSprites[6] = {
    { -16, 12, 0, 8232 },      { -16, 44, 0x2000, 12320 }, { -40, 16, 0x6800, 6168 },
    { -40, 40, 0x5000, 6168 }, { 16, 48, 0x5018, 6168 },   { -1, -1, 0, 0 },
};

/* 0x800EB4DC */
MapSpriteEntry g_sulphurBottomFloor1MapSprites[7] = {
    { -16, 12, 0x28, 8232 },  { -16, 44, 0x2000, 12320 },   { -40, 16, 0x5000, 6168 }, { -40, 40, 0x5000, 6168 },
    { 16, 48, 0x5018, 6168 }, { -16, -100, 0x9000, 28736 }, { -1, -1, 0, 0 },
};

/* 0x800EB514 */
MapSpriteEntry g_sulphurBottomFloor2MapSprites[2] = {
    { -92, -52, 0x58, 37024 },
    { -1, -1, 0, 0 },
};
