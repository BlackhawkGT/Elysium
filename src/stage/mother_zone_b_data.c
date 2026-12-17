#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "mother_zone.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "callbacks.h"
#include "message_ids.h"

void UpdateRuinsElevator(Model *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void UpdateDefenseAreaA_Area0(StageEventState *state);
void UpdateDefenseAreaA_Area1(StageEventState *state);
void UpdateDefenseAreaA_Area2(StageEventState *state);
void UpdateDefenseAreaA_Area3(StageEventState *state);
void CheckEventSceneRequest2(StageEventState *state);
void UpdateDefenseAreaA_Area5(StageEventState *state);
void CheckEventSceneRequest3(StageEventState *state);
void UpdateDefenseAreaA_Area7(StageEventState *state);
void CheckEventSceneRequest4(StageEventState *state);
void CheckEventSceneRequest5(StageEventState *state);
void DefenseAreaA_CheckEventSceneRequest(StageEventState *state);
void DefenseAreaA_CheckEventSceneRequest2(StageEventState *state);
void UpdateDefenseAreaA_Area12(StageEventState *state);
void DefenseAreaA_CheckEventSceneRequest3(StageEventState *state);
void DefenseAreaA_CheckEventSceneRequest4(StageEventState *state);

/* 0x800EDE78 in DAT/ST44T.BIN */
/* 0x800F18E8 in DAT/ST45T.BIN */
ModelFunc g_motherZoneBRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800EE3A8 in DAT/ST44T.BIN */
/* 0x800F1EAC in DAT/ST45T.BIN */
EventSceneStepFunc g_motherZoneBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x80100CBC */
StageAreaUpdate g_defenseAreaAAreaScripts[] = {
    UpdateDefenseAreaA_Area0,
    UpdateDefenseAreaA_Area1,
    UpdateDefenseAreaA_Area2,
    UpdateDefenseAreaA_Area3,
    CheckEventSceneRequest2,
    UpdateDefenseAreaA_Area5,
    CheckEventSceneRequest3,
    UpdateDefenseAreaA_Area7,
    CheckEventSceneRequest4,
    CheckEventSceneRequest5,
    DefenseAreaA_CheckEventSceneRequest,
    DefenseAreaA_CheckEventSceneRequest2,
    UpdateDefenseAreaA_Area12,
    DefenseAreaA_CheckEventSceneRequest3,
    DefenseAreaA_CheckEventSceneRequest4,
};

void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMidosu(Actor *self);
void UpdateMidosu_Variant1(Actor *self);

/* 0x800EDC88 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_motherZoneBEmptyActorSubtypes[1] = { 0 };

/* 0x800EDC8C */
ActorFunc g_motherZoneBTreasureChestSubtypes[1] = { UpdateTreasureChest };

/* 0x800EDC90 */
ActorFunc g_motherZoneBMidosuSubtypes[2] = { UpdateMidosu, UpdateMidosu_Variant1 };

/* 0x800EDC98 */
ActorFunc *g_motherZoneBActorTypes[119] = {
    /* 0x00 */ g_motherZoneBEmptyActorSubtypes,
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
    g_motherZoneBTreasureChestSubtypes,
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
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_motherZoneBMidosuSubtypes
};

/* 0x800EDE74 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_motherZoneBEmptyModelSubtypes[1] = { 0 };

/* 0x800EDE7C */
ModelFunc *g_motherZoneBModelTypes[32] = {
    /* 0x00 */ g_motherZoneBEmptyModelSubtypes,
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
    g_motherZoneBRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* clang-format off */
/* 0x800EE1A4 */
GroupSpawn g_motherZoneBSpawnGroup0[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 2, { 2, 1, 0, 0 }, 768, -256, -1024, 1024, 0 }, /* Midosu */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 2, { 2, 2, 0, 6 }, 560, -256, 720, 1024, 0 }, /* Midosu */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 0, 2, { 2, 3, 0, 10 }, -512, -256, 0, 1024, 0 }, /* Midosu */
    { LIST_END },
};
/* clang-format on */

/* 0x800EE204 */
GroupSpawn *g_motherZoneBSpawnGroups[1] = { g_motherZoneBSpawnGroup0 };

/* 0x800EE208 */
SpawnTrigger g_motherZoneBArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EE218 */
SpawnTrigger *g_motherZoneBSpawnTriggers[5] = { g_motherZoneBArea0SpawnTriggers, g_motherZoneBArea0SpawnTriggers,
                                                g_motherZoneBArea0SpawnTriggers, g_motherZoneBArea0SpawnTriggers,
                                                g_motherZoneBArea0SpawnTriggers };

void UpdateEnergyBallBurst(Unit *self);
void UpdateMotherZoneB_Area2(StageEventState *state);

/* 0x800EDF8C */
UnitFunc g_motherZoneUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, UpdateEnergyBallBurst, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EE8F4 */
StageAreaUpdate g_motherZoneBAreaUpdates[] = {
    CheckEventSceneRequest2, CheckEventSceneRequest3, UpdateMotherZoneB_Area2,
    CheckEventSceneRequest4, CheckEventSceneRequest5,
};

extern PaletteFadeKey g_motherZoneBPaletteFade3Steps[];

/* 0x800EE654 */
PaletteFadeKey g_motherZoneBPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE65C */
PaletteFadeKey g_motherZoneBPaletteFade1Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE664 */
PaletteFadeKey g_motherZoneBPaletteFade2Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE674 */
PaletteFadeKey g_motherZoneBPaletteFade4Steps[2] = {
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE67C */
PaletteFadeKey g_motherZoneBPaletteFade5Steps[2] = {
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE684 */
PaletteFadeKey g_motherZoneBPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE68C */
PaletteFadeKey g_motherZoneBPaletteFade7Steps[2] = {
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE694 */
PaletteFadeKey g_motherZoneBPaletteFade8Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE69C */
PaletteFadeKey g_motherZoneBPaletteFade9Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE6A4 */
PaletteFadeKey g_motherZoneBPaletteFade10Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE6AC */
PaletteFadeKey g_motherZoneBPaletteFade11Steps[8] = {
    { 0xD0, 0x00, 2, 0 }, { 0xD1, 0x00, 2, 0 }, { 0xD2, 0x00, 2, 0 }, { 0xD3, 0x00, 2, 0 },
    { 0xD4, 0x00, 2, 0 }, { 0xD5, 0x00, 2, 0 }, { 0xD6, 0x00, 2, 0 }, { 0xD7, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE6CC */
PaletteFadeKey g_motherZoneBPaletteFade12Steps[8] = {
    { 0xA8, 0x00, 2, 0 }, { 0xA9, 0x00, 2, 0 }, { 0xAA, 0x00, 2, 0 }, { 0xAB, 0x00, 2, 0 },
    { 0xAC, 0x00, 2, 0 }, { 0xAD, 0x00, 2, 0 }, { 0xAE, 0x00, 2, 0 }, { 0xAF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE6EC */
PaletteFadeKey g_motherZoneBPaletteFade13Steps[8] = {
    { 0xC8, 0x00, 2, 0 }, { 0xC9, 0x00, 2, 0 }, { 0xCA, 0x00, 2, 0 }, { 0xCB, 0x00, 2, 0 },
    { 0xCC, 0x00, 2, 0 }, { 0xCD, 0x00, 2, 0 }, { 0xCE, 0x00, 2, 0 }, { 0xCF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE70C */
PaletteFadeKey g_motherZoneBPaletteFade14Steps[9] = {
    { 0xB0, 0x00, 30, 0 }, { 0xB1, 0x00, 1, 0 }, { 0xB2, 0x00, 1, 0 },
    { 0xB3, 0x00, 1, 0 },  { 0xB4, 0x00, 1, 0 }, { 0xB5, 0x00, 1, 0 },
    { 0xB6, 0x00, 1, 0 },  { 0xB7, 0x00, 1, 0 }, { 0xB0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EE730 */
PaletteFadeKey g_motherZoneBPaletteFade15Steps[9] = {
    { 0xC0, 0x00, 1, 0 }, { 0xC1, 0x00, 1, 0 }, { 0xC2, 0x00, 1, 0 }, { 0xC3, 0x00, 1, 0 },
    { 0xC4, 0x00, 1, 0 }, { 0xC5, 0x00, 1, 0 }, { 0xC6, 0x00, 1, 0 }, { 0xC7, 0x00, 1, PALETTE_FADE_JUMP | 0 },
    { 0xC7, 0x00, 1, 0 },
};

/* 0x800EE754 */
StagePaletteFade g_motherZoneBPaletteFades[16] = {
    { g_motherZoneBPaletteFade0Steps, 0 },  { g_motherZoneBPaletteFade1Steps, 0 },
    { g_motherZoneBPaletteFade2Steps, 0 },  { g_motherZoneBPaletteFade3Steps, 0 },
    { g_motherZoneBPaletteFade4Steps, 0 },  { g_motherZoneBPaletteFade5Steps, 0 },
    { g_motherZoneBPaletteFade6Steps, 0 },  { g_motherZoneBPaletteFade7Steps, 0 },
    { g_motherZoneBPaletteFade8Steps, 0 },  { g_motherZoneBPaletteFade9Steps, 0 },
    { g_motherZoneBPaletteFade10Steps, 0 }, { g_motherZoneBPaletteFade11Steps, 0 },
    { g_motherZoneBPaletteFade12Steps, 0 }, { g_motherZoneBPaletteFade13Steps, 0 },
    { g_motherZoneBPaletteFade14Steps, 0 }, { g_motherZoneBPaletteFade15Steps, 0 },
};

/* clang-format off */
/* 0x800EE064 */
EntitySpawn g_motherZoneBArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, -1536, 0, 0, 3072 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE0A0 */
EntitySpawn g_motherZoneBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE0DC */
EntitySpawn g_motherZoneBArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 0, 3072 },                                                                      /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE118 */
EntitySpawn g_motherZoneBArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 74, 0, { 0, 0, 0, 0 }, 0, 0, 0, 1024 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE154 */
EntitySpawn g_motherZoneBArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 3584, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 2, 1, 0, 0 }, 2560, 0, -3584, 1024 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800EE190 */
EntitySpawn *g_motherZoneBAreaEntities[5] = { g_motherZoneBArea0Entities, g_motherZoneBArea1Entities,
                                              g_motherZoneBArea2Entities, g_motherZoneBArea3Entities,
                                              g_motherZoneBArea4Entities };

/* clang-format off */
/* 0x800EE22C */
AreaDoor g_motherZoneBArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 1, { 1000, 0, 0, 3072 },  { -2536, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x58, 4, { -1536, 0, 0, 3072 }, { -1536, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800EE274 */
AreaDoor g_motherZoneBArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 0, { -2536, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 2, { 2536, 0, 0, 3072 },  { -2536, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800EE2BC */
AreaDoor g_motherZoneBArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 1, { -2536, 0, 0, 1024 }, { 2536, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 3, { 2536, 0, 0, 3072 },  { -1000, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800EE304 */
AreaDoor g_motherZoneBArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 2, { -1000, 0, 0, 1024 }, { 2536, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 4, { 1000, 0, 0, 3072 },  { -2024, 0, 3584, 3072 } },
    { LIST_END },
};

/* 0x800EE34C */
AreaDoor g_motherZoneBArea4Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x44, 3, { -2024, 0, 3584, 1024 }, { 1000, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x45, 0, { 2560, 0, -3584, 1024 }, { 2048, 0, -2048, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EE394 */
AreaDoor *g_motherZoneBAreaDoors[5] = { g_motherZoneBArea0Doors, g_motherZoneBArea1Doors, g_motherZoneBArea2Doors,
                                        g_motherZoneBArea3Doors, g_motherZoneBArea4Doors };

/* 0x800EE908 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800EEB68 */
extern const TreasureChestContents *g_treasureChestContents[1];

void UpdateHomingEnergyBall(SceneObject *self);

/* 0x800EDEFC */
SceneObjectFunc g_motherZoneObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateHomingEnergyBall,
};

void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateMessageTrigger(SmallEntity *trigger);

/* 0x800EDFCC */
SmallEntityFunc g_motherZoneSmallTypes[] = {
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, 0,
    0, UpdateLockedDoorPaletteFades,
    0, 0,
    0, 0,
    0, UpdateMessageTrigger,
};

/* 0x800EE03C */
BackgroundLayerSettings **g_motherZoneBBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EE050 */
uint32_t *g_motherZoneBBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EE3E4 */
AreaCamera g_motherZoneBAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EE420 */
MapTileTextures g_motherZoneBMapTileTextures = {
    { { 0, 224, 31, 224 },  { 32, 224, 63, 224 },  { 32, 192, 63, 192 },  { 0, 192, 31, 192 }, { 64, 224, 95, 224 },
      { 64, 192, 95, 192 }, { 96, 192, 127, 192 }, { 96, 224, 127, 224 }, { 0, 160, 31, 160 }, { 32, 160, 63, 160 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },     { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 } },
    { { 0, 1, 8, 9 },   { 2, 3, 10, 11 },   { 16, 17, 10, 11 }, { 4, 5, 12, 13 },   { 22, 23, 30, 31 },
      { 6, 7, 14, 15 }, { 20, 21, 28, 29 }, { 18, 19, 26, 27 }, { 34, 35, 42, 43 }, { 24, 25, 32, 33 },
      { 0, 0, 0, 0 },   { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },   { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },   { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },   { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },   { 0, 0, 0, 0 } }
};

/* 0x800EE520 */
uint32_t g_motherZoneBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EE5A0 */
MapRenderSettings g_motherZoneBAreaDrawSettings[5] = {
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
};

/* 0x800EE66C */
PaletteFadeKey g_motherZoneBPaletteFade3Steps[2] = {
    { 0xEA, 0x00, 1, 0 },
    { 0xEB, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800EE7D4 */
MainDiscSegment g_motherZoneVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800EE7DC */
MainDiscSegment g_motherZoneVoiceClipsHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 736 } } },    { 19, 0, 0, { { 0x81, 0, 1345 } } },  { 19, 0, 0, { { 0x82, 0, 1410 } } },
    { 19, 0, 0, { { 0x83, 0, 1347 } } },   { 19, 0, 0, { { 0x84, 0, 932 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 648 } } },
    { 19, 0, 0, { { 0x89, 0, 1033 } } },   { 19, 0, 0, { { 0x8A, 0, 1066 } } },  { 19, 0, 0, { { 0x8B, 0, 523 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 749 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 591 } } },    { 19, 0, 0, { { 0x90, 0, 1232 } } },  { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1266 } } },   { 19, 0, 0, { { 0x93, 0, 979 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 405 } } },    { 19, 0, 0, { { 0x96, 0, 1334 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 505 } } },    { 19, 0, 480, { { 0x99, 0, 793 } } }, { 19, 0, 0, { { 0x9A, 0, 698 } } },
    { 19, 0, 672, { { 0x9A, 0, 1306 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 1051 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 893 } } },
};
#else
/* 0x800EE7DC */
MainDiscSegment g_motherZoneVoiceClipsHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 704 } } },    { 19, 0, 0, { { 0x81, 0, 929 } } },   { 19, 0, 0, { { 0x82, 0, 1282 } } },
    { 19, 0, 0, { { 0x83, 0, 1571 } } },   { 19, 0, 0, { { 0x84, 0, 740 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 456 } } },
    { 19, 0, 0, { { 0x89, 0, 617 } } },    { 19, 0, 0, { { 0x8A, 0, 1034 } } },  { 19, 0, 0, { { 0x8B, 0, 395 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 685 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 399 } } },    { 19, 0, 0, { { 0x90, 0, 688 } } },   { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1234 } } },   { 19, 0, 0, { { 0x93, 0, 947 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 533 } } },    { 19, 0, 0, { { 0x96, 0, 1238 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 377 } } },    { 19, 0, 352, { { 0x99, 0, 697 } } }, { 19, 0, 0, { { 0x9A, 0, 602 } } },
    { 19, 0, 576, { { 0x9A, 0, 1178 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 987 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 701 } } },
};
#endif

/* 0x800EED48 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800EED68 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800EED90 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800EEDB8 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800EEDE0 */
extern SceneWord g_eventScene14CameraScript3[10];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_mother_zone_b_data[] = {
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaAAreaScripts, sizeof(g_defenseAreaAAreaScripts)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBActorTypes, sizeof(g_motherZoneBActorTypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea0Doors, sizeof(g_motherZoneBArea0Doors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea0Entities, sizeof(g_motherZoneBArea0Entities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea0SpawnTriggers, sizeof(g_motherZoneBArea0SpawnTriggers)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea1Doors, sizeof(g_motherZoneBArea1Doors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea1Entities, sizeof(g_motherZoneBArea1Entities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea2Doors, sizeof(g_motherZoneBArea2Doors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea2Entities, sizeof(g_motherZoneBArea2Entities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea3Doors, sizeof(g_motherZoneBArea3Doors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea3Entities, sizeof(g_motherZoneBArea3Entities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea4Doors, sizeof(g_motherZoneBArea4Doors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBArea4Entities, sizeof(g_motherZoneBArea4Entities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBAreaCameras, sizeof(g_motherZoneBAreaCameras)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBAreaDoors, sizeof(g_motherZoneBAreaDoors)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBAreaDrawSettings, sizeof(g_motherZoneBAreaDrawSettings)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBAreaEntities, sizeof(g_motherZoneBAreaEntities)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBAreaUpdates, sizeof(g_motherZoneBAreaUpdates)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBBackdrops, sizeof(g_motherZoneBBackdrops)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBBackgroundLayers, sizeof(g_motherZoneBBackgroundLayers)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBEmptyActorSubtypes, sizeof(g_motherZoneBEmptyActorSubtypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBEmptyModelSubtypes, sizeof(g_motherZoneBEmptyModelSubtypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBEventScenes, sizeof(g_motherZoneBEventScenes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBFogLevels, sizeof(g_motherZoneBFogLevels)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBMapTileTextures, sizeof(g_motherZoneBMapTileTextures)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBMidosuSubtypes, sizeof(g_motherZoneBMidosuSubtypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBModelTypes, sizeof(g_motherZoneBModelTypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade0Steps, sizeof(g_motherZoneBPaletteFade0Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade10Steps, sizeof(g_motherZoneBPaletteFade10Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade11Steps, sizeof(g_motherZoneBPaletteFade11Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade12Steps, sizeof(g_motherZoneBPaletteFade12Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade13Steps, sizeof(g_motherZoneBPaletteFade13Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade14Steps, sizeof(g_motherZoneBPaletteFade14Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade15Steps, sizeof(g_motherZoneBPaletteFade15Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade1Steps, sizeof(g_motherZoneBPaletteFade1Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade2Steps, sizeof(g_motherZoneBPaletteFade2Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade3Steps, sizeof(g_motherZoneBPaletteFade3Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade4Steps, sizeof(g_motherZoneBPaletteFade4Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade5Steps, sizeof(g_motherZoneBPaletteFade5Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade6Steps, sizeof(g_motherZoneBPaletteFade6Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade7Steps, sizeof(g_motherZoneBPaletteFade7Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade8Steps, sizeof(g_motherZoneBPaletteFade8Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFade9Steps, sizeof(g_motherZoneBPaletteFade9Steps)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBPaletteFades, sizeof(g_motherZoneBPaletteFades)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBRuinsElevatorSubtypes, sizeof(g_motherZoneBRuinsElevatorSubtypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBSpawnGroup0, sizeof(g_motherZoneBSpawnGroup0)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBSpawnGroups, sizeof(g_motherZoneBSpawnGroups)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBSpawnTriggers, sizeof(g_motherZoneBSpawnTriggers)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneBTreasureChestSubtypes, sizeof(g_motherZoneBTreasureChestSubtypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneObjectTypes, sizeof(g_motherZoneObjectTypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneSmallTypes, sizeof(g_motherZoneSmallTypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneUnitTypes, sizeof(g_motherZoneUnitTypes)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneVoiceClips, sizeof(g_motherZoneVoiceClips)},
    {"DAT/ST44T.BIN", (void *)&g_motherZoneVoiceClipsHigh, sizeof(g_motherZoneVoiceClipsHigh)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneBEventScenes, sizeof(g_motherZoneBEventScenes)},
    {"DAT/ST45T.BIN", (void *)&g_motherZoneBRuinsElevatorSubtypes, sizeof(g_motherZoneBRuinsElevatorSubtypes)},
    {0},
};
