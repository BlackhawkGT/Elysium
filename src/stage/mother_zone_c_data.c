#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateFlameTrail(Model *self);
void UpdateWojigaironFireBreath(Model *self);
void MotherZoneC_CheckEventSceneRequest(StageEventState *state);
void UpdateMotherZoneC_Area1(StageEventState *state);
void MotherZoneC_CheckEventSceneRequest2(StageEventState *state);
void MotherZoneC_CheckEventSceneRequest3(StageEventState *state);
void MotherZoneC_CheckEventSceneRequest4(StageEventState *state);
void MotherZoneC_CheckEventSceneRequest5(StageEventState *state);

/* 0x800F18EC */
ModelFunc g_motherZoneCModelType32Subtypes[] = {
    UpdateFlameTrail,
};

/* 0x800F18F0 */
ModelFunc g_motherZoneCModelType3CSubtypes[] = {
    UpdateWojigaironFireBreath,
};

/* 0x800F2428 */
StageAreaUpdate g_motherZoneCAreaUpdates[] = {
    MotherZoneC_CheckEventSceneRequest,  UpdateMotherZoneC_Area1,
    MotherZoneC_CheckEventSceneRequest2, MotherZoneC_CheckEventSceneRequest3,
    MotherZoneC_CheckEventSceneRequest4, MotherZoneC_CheckEventSceneRequest5,
};

extern ActorFunc g_motherZoneCEmptyActorSubtypes[];
extern ActorFunc g_motherZoneCWojigaironSubtypes[];
extern ModelFunc g_motherZoneCEmptyModelSubtypes[];
extern ModelFunc g_motherZoneBRuinsElevatorSubtypes[];
extern GroupSpawn g_motherZoneCSpawnGroup0[];

/* 0x800F1CBC */
SpawnTrigger g_motherZoneCArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F17CC */
ActorFunc *g_motherZoneCActorTypes[70] = {
    g_motherZoneCEmptyActorSubtypes,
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
    0,
    0,
    0,
    0,
    0,
    g_motherZoneCWojigaironSubtypes,
};

/* 0x800F18F4 */
ModelFunc *g_motherZoneCModelTypes[61] = {
    g_motherZoneCEmptyModelSubtypes,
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
    g_motherZoneBRuinsElevatorSubtypes,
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
    g_motherZoneCModelType32Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_motherZoneCModelType3CSubtypes,
};

/* 0x800F1CB8 */
GroupSpawn *g_motherZoneCSpawnGroups[1] = {
    g_motherZoneCSpawnGroup0,
};

/* 0x800F1CCC */
SpawnTrigger *g_motherZoneCSpawnTriggers[6] = {
    g_motherZoneCArea0SpawnTriggers, g_motherZoneCArea0SpawnTriggers, g_motherZoneCArea0SpawnTriggers,
    g_motherZoneCArea0SpawnTriggers, g_motherZoneCArea0SpawnTriggers, g_motherZoneCArea0SpawnTriggers,
};

extern PaletteFadeKey g_motherZoneCPaletteFade3Steps[];

/* 0x800F2188 */
PaletteFadeKey g_motherZoneCPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2190 */
PaletteFadeKey g_motherZoneCPaletteFade1Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2198 */
PaletteFadeKey g_motherZoneCPaletteFade2Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21A8 */
PaletteFadeKey g_motherZoneCPaletteFade4Steps[2] = {
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21B0 */
PaletteFadeKey g_motherZoneCPaletteFade5Steps[2] = {
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21B8 */
PaletteFadeKey g_motherZoneCPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21C0 */
PaletteFadeKey g_motherZoneCPaletteFade7Steps[2] = {
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21C8 */
PaletteFadeKey g_motherZoneCPaletteFade8Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21D0 */
PaletteFadeKey g_motherZoneCPaletteFade9Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21D8 */
PaletteFadeKey g_motherZoneCPaletteFade10Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F21E0 */
PaletteFadeKey g_motherZoneCPaletteFade11Steps[8] = {
    { 0xD0, 0x00, 2, 0 }, { 0xD1, 0x00, 2, 0 }, { 0xD2, 0x00, 2, 0 }, { 0xD3, 0x00, 2, 0 },
    { 0xD4, 0x00, 2, 0 }, { 0xD5, 0x00, 2, 0 }, { 0xD6, 0x00, 2, 0 }, { 0xD7, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2200 */
PaletteFadeKey g_motherZoneCPaletteFade12Steps[8] = {
    { 0xA8, 0x00, 2, 0 }, { 0xA9, 0x00, 2, 0 }, { 0xAA, 0x00, 2, 0 }, { 0xAB, 0x00, 2, 0 },
    { 0xAC, 0x00, 2, 0 }, { 0xAD, 0x00, 2, 0 }, { 0xAE, 0x00, 2, 0 }, { 0xAF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2220 */
PaletteFadeKey g_motherZoneCPaletteFade13Steps[8] = {
    { 0xC8, 0x00, 2, 0 }, { 0xC9, 0x00, 2, 0 }, { 0xCA, 0x00, 2, 0 }, { 0xCB, 0x00, 2, 0 },
    { 0xCC, 0x00, 2, 0 }, { 0xCD, 0x00, 2, 0 }, { 0xCE, 0x00, 2, 0 }, { 0xCF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2240 */
PaletteFadeKey g_motherZoneCPaletteFade14Steps[9] = {
    { 0xB0, 0x00, 30, 0 }, { 0xB1, 0x00, 1, 0 }, { 0xB2, 0x00, 1, 0 },
    { 0xB3, 0x00, 1, 0 },  { 0xB4, 0x00, 1, 0 }, { 0xB5, 0x00, 1, 0 },
    { 0xB6, 0x00, 1, 0 },  { 0xB7, 0x00, 1, 0 }, { 0xB0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F2264 */
PaletteFadeKey g_motherZoneCPaletteFade15Steps[9] = {
    { 0xC0, 0x00, 1, 0 }, { 0xC1, 0x00, 1, 0 }, { 0xC2, 0x00, 1, 0 }, { 0xC3, 0x00, 1, 0 },
    { 0xC4, 0x00, 1, 0 }, { 0xC5, 0x00, 1, 0 }, { 0xC6, 0x00, 1, 0 }, { 0xC7, 0x00, 1, PALETTE_FADE_JUMP | 0 },
    { 0xC7, 0x00, 1, 0 },
};

/* 0x800F2288 */
StagePaletteFade g_motherZoneCPaletteFades[16] = {
    { g_motherZoneCPaletteFade0Steps, 0 },  { g_motherZoneCPaletteFade1Steps, 0 },
    { g_motherZoneCPaletteFade2Steps, 0 },  { g_motherZoneCPaletteFade3Steps, 0 },
    { g_motherZoneCPaletteFade4Steps, 0 },  { g_motherZoneCPaletteFade5Steps, 0 },
    { g_motherZoneCPaletteFade6Steps, 0 },  { g_motherZoneCPaletteFade7Steps, 0 },
    { g_motherZoneCPaletteFade8Steps, 0 },  { g_motherZoneCPaletteFade9Steps, 0 },
    { g_motherZoneCPaletteFade10Steps, 0 }, { g_motherZoneCPaletteFade11Steps, 0 },
    { g_motherZoneCPaletteFade12Steps, 0 }, { g_motherZoneCPaletteFade13Steps, 0 },
    { g_motherZoneCPaletteFade14Steps, 0 }, { g_motherZoneCPaletteFade15Steps, 0 },
};

/* clang-format off */
/* 0x800F1B1C */
EntitySpawn g_motherZoneCArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, -2048, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 2048, 0, -2048, 1024 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1B58 */
EntitySpawn g_motherZoneCArea1Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 3584, -1, -2048, 1024 },                                                                      /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* fade trigger */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1BA8 */
EntitySpawn g_motherZoneCArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1BE4 */
EntitySpawn g_motherZoneCArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1, 0, 1024 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1C0C */
EntitySpawn g_motherZoneCArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1, 0, 1024 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1C34 */
EntitySpawn g_motherZoneCArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1, 0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 2, 1, 0, 0 }, -1536, 0, 0, 3072 },
    { LIST_END },
};
/* clang-format on */

/* 0x800F1C70 */
EntitySpawn *g_motherZoneCAreaEntities[6] = {
    g_motherZoneCArea0Entities, g_motherZoneCArea1Entities, g_motherZoneCArea2Entities,
    g_motherZoneCArea3Entities, g_motherZoneCArea4Entities, g_motherZoneCArea5Entities,
};

/* 0x800F1CE4 */
AreaDoor g_motherZoneCArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 1, { -1512, 0, 2048, 1024 }, { 4584, 0, -2048, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x44, 4, { 2048, 0, -2048, 1024 }, { 2560, 0, -3584, 1024 } },
    { LIST_END },
};

/* 0x800F1D2C */
AreaDoor g_motherZoneCArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 0, { 4584, 0, -2048, 3072 }, { -1512, 0, 2048, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 2, { -4584, 0, 1024, 1024 }, { 2536, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F1D74 */
AreaDoor g_motherZoneCArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 1, { 2536, 0, 0, 3072 }, { -4584, 0, 1024, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 3, { -2536, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F1DBC */
AreaDoor g_motherZoneCArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 2, { 1000, 0, 0, 3072 }, { -2536, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 4, { -1000, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F1E04 */
AreaDoor g_motherZoneCArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 3, { 1000, 0, 0, 3072 }, { -1000, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 5, { -1000, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F1E4C */
AreaDoor g_motherZoneCArea5Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 4, { 1000, 0, 0, 3072 }, { -1000, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 0, { -1536, 0, 0, 3072 }, { -4608, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F1E94 */
AreaDoor *g_motherZoneCAreaDoors[6] = { g_motherZoneCArea0Doors, g_motherZoneCArea1Doors, g_motherZoneCArea2Doors,
                                        g_motherZoneCArea3Doors, g_motherZoneCArea4Doors, g_motherZoneCArea5Doors };

void UpdateWojigairon(Actor *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateWojigaironShot(SceneObject *self);
void UpdateWojigaironHomingOrb(SceneObject *self);
void UpdateMotherZoneCFadeTrigger(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);

/* 0x800F17C8 */
ActorFunc g_motherZoneCWojigaironSubtypes[] = {
    UpdateWojigairon,
};

/* 0x800F19E8 */
SceneObjectFunc g_motherZoneCMotherZoneObjectTypes[] = {
    0, 0, 0, 0, 0, UpdateFlameSpray,          0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateWojigaironShot, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, UpdateWojigaironHomingOrb,
};

/* 0x800F1A94 */
SmallEntityFunc g_motherZoneCMotherZoneSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateMotherZoneCFadeTrigger,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateLockedDoorPaletteFades,
};

/* 0x800F17C4 */
ActorFunc g_motherZoneCEmptyActorSubtypes[1] = { 0 };

/* 0x800F18E4 */
ModelFunc g_motherZoneCEmptyModelSubtypes[1] = { 0 };

/* 0x800F1A54 */
UnitFunc g_motherZoneCMotherZoneUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F1AEC */
BackgroundLayerSettings **g_motherZoneCBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F1B04 */
uint32_t *g_motherZoneCBackdrops[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F1C88 */
GroupSpawn g_motherZoneCSpawnGroup0[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x45, 0, 0, 2, { 0, 0, 0, 0 }, 512, 0, 512, 1024, 0 },
    { LIST_END },
};

/* 0x800F1EE8 */
AreaCamera g_motherZoneCAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F1F30 */
MapTileTextures g_motherZoneCMapTileTextures = {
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

/* 0x800F2030 */
uint32_t g_motherZoneCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F20B0 */
MapRenderSettings g_motherZoneCAreaDrawSettings[6] = {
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

/* 0x800F21A0 */
PaletteFadeKey g_motherZoneCPaletteFade3Steps[2] = {
    { 0xEA, 0x00, 1, 0 },
    { 0xEB, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800F2308 */
MainDiscSegment g_motherZoneCMotherZoneVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800F2310 */
MainDiscSegment g_motherZoneCMotherZoneVoiceClipsHigh[35] = {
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
/* 0x800F2310 */
MainDiscSegment g_motherZoneCMotherZoneVoiceClipsHigh[35] = {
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

/* 0x800F2708 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F2728 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800F2750 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800F2778 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800F27A0 */
extern SceneWord g_eventScene14CameraScript3[10];

void Spawner_DoNothing(SmallEntity *self);
void MotherZoneC_WhiteOutAfterWojigairon(SmallEntity *self);
void Spawner_DoNothing2(SmallEntity *self);
void Spawner_DoNothing3(SmallEntity *self);
void Spawner_DoNothing4(SmallEntity *self);
void Spawner_DoNothing5(SmallEntity *self);

/* 0x800F2694 */
SmallEntityFunc g_motherZoneCSpawnerVariants[] = {
    Spawner_DoNothing,  MotherZoneC_WhiteOutAfterWojigairon, Spawner_DoNothing2, Spawner_DoNothing3, Spawner_DoNothing4,
    Spawner_DoNothing5,
};

void ResetSpawnerAndStart(SmallEntity *spawner);
void MotherZoneC_RunSpawnerKind(SmallEntity *self);

/* 0x800F268C */
SmallEntityFunc g_motherZoneCFadeTriggerStates[] = {
    ResetSpawnerAndStart,
    MotherZoneC_RunSpawnerKind,
};
