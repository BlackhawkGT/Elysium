#include "background_layer_data.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_trigger_controllers.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "scalar_types.h"
#include "stage_palette_fades.h"

#include "player.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "main_disc.h"
#include "callbacks.h"
#include "message_ids.h"
void UpdateAttachedGlow(Unit *state);
void UpdateMessageTrigger(SmallEntity *trigger);
void UpdateGalgalfummiArenaController(SmallEntity *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateGalgalfummi(Actor *self);
void UpdateBalfura(Actor *self);
void UpdateSpinningPlatform_Variant1(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateGalgalfummiTongue(Model *self);
void UpdateOtomarn(Model *self);
void UpdateExplosionBlast_MotherZoneA(SceneObject *self);
void UpdateGasCloud(SceneObject *self);
void UpdateGalgalfummiBubble(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void UpdateCalbaniaPlainsASpawner(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800F34E8 */
ActorFunc g_motherZoneATreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800F34EC */
ActorFunc g_motherZoneAGalgalfummiSubtypes[] = {
    UpdateGalgalfummi,
};

/* 0x800F34F0 */
ActorFunc g_motherZoneABalfuraSubtypes[] = {
    UpdateBalfura,
};

/* 0x800F35F4 */
ModelFunc g_motherZoneASpinningPlatformVariant1Subtypes[] = {
    UpdateSpinningPlatform_Variant1,
};

/* 0x800F35F8 */
ModelFunc g_motherZoneARuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800F35FC */
ModelFunc g_motherZoneAGalgalfummiTongueSubtypes[] = {
    UpdateGalgalfummiTongue,
};

/* 0x800F3600 */
ModelFunc g_motherZoneAOtomarnSubtypes[] = {
    UpdateOtomarn,
};

/* 0x800F36DC */
SceneObjectFunc g_motherZoneAObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_MotherZoneA, 0, 0, 0, 0, 0, 0, 0, UpdateGasCloud, 0, 0, 0, 0, 0, 0, UpdateGalgalfummiBubble,
};

/* 0x800F3728 */
UnitFunc g_motherZoneAUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F3768 */
SmallEntityFunc g_motherZoneASmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateGalgalfummiArenaController,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
};

/* 0x800F3AFC */
EventSceneStepFunc g_motherZoneAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateMotherZoneA_Area0(StageEventState *state);
void MotherZoneA_CheckEventSceneRequest(StageEventState *state);
void UpdateMotherZoneA_Area2(StageEventState *state);
void MotherZoneA_CheckEventSceneRequest2(StageEventState *state);
void MotherZoneA_CheckEventSceneRequest3(StageEventState *state);

/* 0x800F4048 */
StageAreaUpdate g_motherZoneAAreaUpdates[] = {
    UpdateMotherZoneA_Area0,
    MotherZoneA_CheckEventSceneRequest,
    UpdateMotherZoneA_Area2,
    MotherZoneA_CheckEventSceneRequest2,
    MotherZoneA_CheckEventSceneRequest3,
};

extern ActorFunc g_motherZoneATreasureChestSubtypes[];
extern ActorFunc g_motherZoneAGalgalfummiSubtypes[];
extern ActorFunc g_motherZoneABalfuraSubtypes[];
extern ModelFunc g_motherZoneASpinningPlatformVariant1Subtypes[];
extern ModelFunc g_motherZoneARuinsElevatorSubtypes[];
extern ModelFunc g_motherZoneAGalgalfummiTongueSubtypes[];
extern ModelFunc g_motherZoneAOtomarnSubtypes[];

/* 0x800F34E4 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_motherZoneAEmptyActorSubtypes[1] = { 0 };

/* 0x800F34F4 */
ActorFunc *g_motherZoneAActorTypes[63] = {
    /* 0x00 */ g_motherZoneAEmptyActorSubtypes,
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
    g_motherZoneATreasureChestSubtypes,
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
    g_motherZoneAGalgalfummiSubtypes,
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
    g_motherZoneABalfuraSubtypes
};

/* 0x800F35F0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_motherZoneAEmptyModelSubtypes[1] = { 0 };

/* 0x800F3604 */
ModelFunc *g_motherZoneAModelTypes[54] = {
    /* 0x00 */ g_motherZoneAEmptyModelSubtypes,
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
    g_motherZoneASpinningPlatformVariant1Subtypes,
    /* 0x18 */ 0,
    g_motherZoneARuinsElevatorSubtypes,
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
    g_motherZoneAGalgalfummiTongueSubtypes,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    g_motherZoneAOtomarnSubtypes
};

/* 0x800F3940 */
GroupSpawn g_motherZoneASpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F3958 */
GroupSpawn *g_motherZoneASpawnGroups[1] = { g_motherZoneASpawnGroup0 };

/* 0x800F395C */
SpawnTrigger g_motherZoneAArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F396C */
SpawnTrigger *g_motherZoneASpawnTriggers[5] = { g_motherZoneAArea0SpawnTriggers, g_motherZoneAArea0SpawnTriggers,
                                                g_motherZoneAArea0SpawnTriggers, g_motherZoneAArea0SpawnTriggers,
                                                g_motherZoneAArea0SpawnTriggers };

extern PaletteFadeKey g_motherZoneAPaletteFade3Steps[];

/* 0x800F3DA8 */
PaletteFadeKey g_motherZoneAPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DB0 */
PaletteFadeKey g_motherZoneAPaletteFade1Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DB8 */
PaletteFadeKey g_motherZoneAPaletteFade2Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DC8 */
PaletteFadeKey g_motherZoneAPaletteFade4Steps[2] = {
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DD0 */
PaletteFadeKey g_motherZoneAPaletteFade5Steps[2] = {
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DD8 */
PaletteFadeKey g_motherZoneAPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DE0 */
PaletteFadeKey g_motherZoneAPaletteFade7Steps[2] = {
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DE8 */
PaletteFadeKey g_motherZoneAPaletteFade8Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DF0 */
PaletteFadeKey g_motherZoneAPaletteFade9Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3DF8 */
PaletteFadeKey g_motherZoneAPaletteFade10Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3E00 */
PaletteFadeKey g_motherZoneAPaletteFade11Steps[8] = {
    { 0xD0, 0x00, 2, 0 }, { 0xD1, 0x00, 2, 0 }, { 0xD2, 0x00, 2, 0 }, { 0xD3, 0x00, 2, 0 },
    { 0xD4, 0x00, 2, 0 }, { 0xD5, 0x00, 2, 0 }, { 0xD6, 0x00, 2, 0 }, { 0xD7, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3E20 */
PaletteFadeKey g_motherZoneAPaletteFade12Steps[8] = {
    { 0xA8, 0x00, 2, 0 }, { 0xA9, 0x00, 2, 0 }, { 0xAA, 0x00, 2, 0 }, { 0xAB, 0x00, 2, 0 },
    { 0xAC, 0x00, 2, 0 }, { 0xAD, 0x00, 2, 0 }, { 0xAE, 0x00, 2, 0 }, { 0xAF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3E40 */
PaletteFadeKey g_motherZoneAPaletteFade13Steps[8] = {
    { 0xC8, 0x00, 2, 0 }, { 0xC9, 0x00, 2, 0 }, { 0xCA, 0x00, 2, 0 }, { 0xCB, 0x00, 2, 0 },
    { 0xCC, 0x00, 2, 0 }, { 0xCD, 0x00, 2, 0 }, { 0xCE, 0x00, 2, 0 }, { 0xCF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3E60 */
PaletteFadeKey g_motherZoneAPaletteFade14Steps[9] = {
    { 0xB0, 0x00, 30, 0 }, { 0xB1, 0x00, 1, 0 }, { 0xB2, 0x00, 1, 0 },
    { 0xB3, 0x00, 1, 0 },  { 0xB4, 0x00, 1, 0 }, { 0xB5, 0x00, 1, 0 },
    { 0xB6, 0x00, 1, 0 },  { 0xB7, 0x00, 1, 0 }, { 0xB0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F3E84 */
PaletteFadeKey g_motherZoneAPaletteFade15Steps[9] = {
    { 0xC0, 0x00, 1, 0 }, { 0xC1, 0x00, 1, 0 }, { 0xC2, 0x00, 1, 0 }, { 0xC3, 0x00, 1, 0 },
    { 0xC4, 0x00, 1, 0 }, { 0xC5, 0x00, 1, 0 }, { 0xC6, 0x00, 1, 0 }, { 0xC7, 0x00, 1, PALETTE_FADE_JUMP | 0 },
    { 0xC7, 0x00, 1, 0 },
};

/* 0x800F3EA8 */
StagePaletteFade g_motherZoneAPaletteFades[16] = {
    { g_motherZoneAPaletteFade0Steps, 0 },  { g_motherZoneAPaletteFade1Steps, 0 },
    { g_motherZoneAPaletteFade2Steps, 0 },  { g_motherZoneAPaletteFade3Steps, 0 },
    { g_motherZoneAPaletteFade4Steps, 0 },  { g_motherZoneAPaletteFade5Steps, 0 },
    { g_motherZoneAPaletteFade6Steps, 0 },  { g_motherZoneAPaletteFade7Steps, 0 },
    { g_motherZoneAPaletteFade8Steps, 0 },  { g_motherZoneAPaletteFade9Steps, 0 },
    { g_motherZoneAPaletteFade10Steps, 0 }, { g_motherZoneAPaletteFade11Steps, 0 },
    { g_motherZoneAPaletteFade12Steps, 0 }, { g_motherZoneAPaletteFade13Steps, 0 },
    { g_motherZoneAPaletteFade14Steps, 0 }, { g_motherZoneAPaletteFade15Steps, 0 },
};

/* clang-format off */
/* 0x800F3800 */
EntitySpawn g_motherZoneAArea0StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 1, 0, { 1, 0, 0, 0 }, 0, 0, 512, 0 }, /* ruins elevator */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F3850 */
EntitySpawn g_motherZoneAArea1StartEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 1024, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F3878 */
EntitySpawn g_motherZoneAArea2StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -257, 0, 3072 },                                                                      /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }, /* palette fades for locked doors */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F38B4 */
EntitySpawn g_motherZoneAArea3StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 73, 0, { 0, 0, 0, 0 }, 0, 0, 0, 1024 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F38F0 */
EntitySpawn g_motherZoneAArea4StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 0, 3072 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 2, 1, 0, 0 }, 2560, 0, 0, 1024 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800F392C */
EntitySpawn *g_motherZoneAAreaEntities[5] = { g_motherZoneAArea0StartEntities, g_motherZoneAArea1StartEntities,
                                              g_motherZoneAArea2StartEntities, g_motherZoneAArea3StartEntities,
                                              g_motherZoneAArea4StartEntities };

/* 0x800F3980 */
AreaDoor g_motherZoneAArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 1, { 0, 0, -2024, 0 }, { -1536, 0, 1512, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x56, 0, { 0, 0, 512, 2048 }, { 0, -161, 512, 0 } },
    { LIST_END },
};

/* 0x800F39C8 */
AreaDoor g_motherZoneAArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 0, { -1536, 0, 1512, 2048 }, { 0, 0, -2024, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 2, { 1000, 0, -2048, 3072 }, { -2024, -192, 0, 3072 } },
    { LIST_END },
};

/* 0x800F3A10 */
AreaDoor g_motherZoneAArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 1, { -2024, -192, 0, 1024 }, { 1000, 0, -2048, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 3, { 3048, -192, 0, 3072 }, { -1000, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F3A58 */
AreaDoor g_motherZoneAArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 2, { -1000, 0, 0, 1024 }, { 3048, -192, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 4, { 1000, 0, 0, 3072 }, { -2024, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F3AA0 */
AreaDoor g_motherZoneAArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x43, 3, { -2024, 0, 0, 1024 }, { 1000, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x58, 0, { 2560, 0, 0, 1024 }, { 2560, 0, -1024, 1024 } },
    { LIST_END },
};

/* 0x800F3AE8 */
AreaDoor *g_motherZoneAAreaDoors[5] = { g_motherZoneAArea0Doors, g_motherZoneAArea1Doors, g_motherZoneAArea2Doors,
                                        g_motherZoneAArea3Doors, g_motherZoneAArea4Doors };

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x800F4320 */
extern const TreasureChestContents *g_treasureChestContents[1];

/* 0x800F37D8 */
BackgroundLayerSettings **g_motherZoneABackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800F37EC */
uint32_t *g_motherZoneABackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800F3B38 */
AreaCamera g_motherZoneAAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F3B74 */
MapTileTextures g_motherZoneAMapTileTextures = {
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

/* 0x800F3C74 */
uint32_t g_motherZoneAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F3CF4 */
MapRenderSettings g_motherZoneAAreaDrawSettings[5] = {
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

/* 0x800F3DC0 */
PaletteFadeKey g_motherZoneAPaletteFade3Steps[2] = {
    { 0xEA, 0x00, 1, 0 },
    { 0xEB, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800F3F28 */
MainDiscSegment g_motherZoneAVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800F3F30 */
MainDiscSegment g_motherZoneAVoiceClipsHigh[35] = {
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
/* 0x800F3F30 */
MainDiscSegment g_motherZoneAVoiceClipsHigh[35] = {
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

/* 0x800F405C */
EntitySpawn g_motherZoneAArea2Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x0A, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, 2560, -193, -1856, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x0A, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, -1344, -193, -2048, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, -1536, -193, 1856, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, 0x0A, 0x17, 0, 2, 0, { 0, 0, 0, 0 }, 2368, -193, 2048, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x00, 0x0C, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800F40C0 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x800F47C4 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F47E4 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800F480C */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800F4834 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800F485C */
extern SceneWord g_eventScene14CameraScript3[10];
