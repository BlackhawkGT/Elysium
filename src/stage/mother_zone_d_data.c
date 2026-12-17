#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "sera_circling_orb.h"
#include "sera_exploding_shot.h"
#include "sera_first_form_states.h"
#include "sera_homing_shot_update.h"
#include "sera_scene_update.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "callbacks.h"
#include "message_ids.h"

void UpdateFogFader(Unit *self);
void UpdateMessageTrigger(SmallEntity *trigger);
void UpdateGrayParticleBurst(SmallEntity *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateSeraFirstForm_Variant2(Actor *self);
void UpdateGroundShockwave(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateMotherZoneKey(Model *self);
void UpdateElectricBall_Variant1(Model *self);
void UpdateSeraBeamFloorSparks(Model *self);
void UpdateHitSparks(Model *self);
void UpdateExplosionBlast_MotherZoneD(SceneObject *self);
void UpdateSeraDashOrb(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateSeraTeleportFlash_MotherZoneD(Unit *self);
void UpdateSeraChargeSparkle_MotherZoneD(Unit *self);
void UpdateElysiumLightEffect(Unit *self);
void UpdateSeraFirstFormSparkle_MotherZoneD(Unit *self);
void UpdateMotherZoneDUnit(Unit *self);
void UpdateCalbaniaPlainsASpawner(SmallEntity *self);
void AnimateMotherZoneTexture(SmallEntity *animator);
void UpdateColorBurstUnit(Unit *unit);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800F9BD4 */
ActorFunc g_motherZoneDTownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x800F9BD8 */
ActorFunc g_motherZoneDSeraFirstFormSubtypes[] = {
    UpdateSeraFirstForm,
    UpdateSeraFirstForm_Variant1,
    UpdateSeraFirstForm_Variant2,
};

/* 0x800F9DE8 */
ModelFunc g_motherZoneDModelType11Subtypes[] = {
    UpdateGroundShockwave,
};

/* 0x800F9DEC */
ModelFunc g_motherZoneDRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800F9DF0 */
ModelFunc g_motherZoneDModelType40Subtypes[] = {
    UpdateMotherZoneKey,
};

/* 0x800F9FA4 */
SceneObjectFunc g_motherZoneDObjectTypes[] = {
    0,
    0,
    0,
    UpdateExplosionBlast_MotherZoneD,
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
    UpdateSeraCirclingOrb,
    0,
    UpdateSeraHomingShot,
    0,
    0,
    0,
    0,
    UpdateSeraExplodingShot,
    UpdateSeraDashOrb,
    0,
    0,
};

/* 0x800FA064 */
UnitFunc g_motherZoneDUnitTypes[] = {
    0,
    0,
    0,
    UpdateBlastRing,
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
    UpdateSeraTeleportFlash_MotherZoneD,
    0,
    0,
    UpdateSeraChargeSparkle_MotherZoneD,
    UpdateElysiumLightEffect,
    0,
    0,
    0,
    UpdateSeraFirstFormSparkle_MotherZoneD,
    UpdateMotherZoneDUnit,
};

/* 0x800FA0F4 */
Handler g_motherZoneDSmallTypes[] = {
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
    UpdateGrayParticleBurst,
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
    AnimateMotherZoneTexture,
    UpdateMessageTrigger,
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
    UpdateFogFader,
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

/* 0x800FA54C */
EventSceneStepFunc g_motherZoneDEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateSeraShotChargeGlow(Model *self);
void UpdateSeraLightTrail(Model *self);
void UpdateSeraFirstFormSpark(Model *self);
void MotherZoneD_CheckEventSceneRequest(StageEventState *state);
void MotherZoneD_CheckEventSceneRequest2(StageEventState *state);
void MotherZoneD_CheckEventSceneRequest3(StageEventState *state);
void UpdateMotherZoneD_Area3(StageEventState *state);
void UpdateMotherZoneD_Library(StageEventState *state);

/* 0x800F9DF8 */
ModelFunc g_motherZoneDModelType55Subtypes[] = {
    UpdateSeraShotChargeGlow,
};

/* 0x800F9E00 */
ModelFunc g_motherZoneDModelType5FSubtypes[] = {
    UpdateSeraLightTrail,
};

/* 0x800F9E04 */
ModelFunc g_motherZoneDModelType63Subtypes[] = {
    UpdateSeraFirstFormSpark,
};

/* 0x800FAAD0 */
StageAreaUpdate g_motherZoneDAreaUpdates[] = {
    MotherZoneD_CheckEventSceneRequest,  MotherZoneD_CheckEventSceneRequest2,
    MotherZoneD_CheckEventSceneRequest3, UpdateMotherZoneD_Area3,
    UpdateMotherZoneD_Library,
};

/* 0x800F9BD0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_motherZoneDEmptyActorSubtypes[1] = { 0 };

/* 0x800F9BE4 */
ActorFunc *g_motherZoneDActorTypes[128] = {
    /* 0x00 */ g_motherZoneDEmptyActorSubtypes,
    g_motherZoneDTownspersonSubtypes,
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
    0,
    0,
    /* 0x78 */ 0,
    0,
    0,
    0,
    0,
    g_motherZoneDSeraFirstFormSubtypes,
    0,
    0
};

/* 0x800FA3A8 */
GroupSpawn g_motherZoneDSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800FA3C0 */
GroupSpawn *g_motherZoneDSpawnGroups[1] = { g_motherZoneDSpawnGroup0 };

/* 0x800FA3C4 */
SpawnTrigger g_motherZoneDArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FA3D4 */
SpawnTrigger *g_motherZoneDSpawnTriggers[5] = {
    g_motherZoneDArea0SpawnTriggers, g_motherZoneDArea0SpawnTriggers, g_motherZoneDArea0SpawnTriggers,
    g_motherZoneDArea0SpawnTriggers, g_motherZoneDArea0SpawnTriggers,
};

/* clang-format off */
/* 0x800FA3E8 */
AreaDoor g_motherZoneDArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 1, { 4072, 0, 0, 3072 }, { -2024, 0, 512, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x45, 5, { -4608, 0, 0, 3072 }, { -1536, 0, 0, 3072 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FA430 */
AreaDoor g_motherZoneDArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 0, { -2024, 0, 512, 1024 }, { 4072, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 2, { 512, 0, -2024, 0 }, { 0, 0, 2536, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FA478 */
AreaDoor g_motherZoneDArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 1, { 0, 0, 2536, 2048 }, { 512, 0, -2024, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 3, { 0, 0, -2536, 0 }, { 0, 0, 1512, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FA4C0 */
AreaDoor g_motherZoneDArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4C, 2, { 0, 0, 1512, 2048 }, { 0, 0, -2536, 2048 } },
    { 0x01, 1, 32, 0, MESSAGE_MOTHER_ZONE_D_REACHED_LIBRARY, 0x4C, 4, { 0, 0, -1472, 0 }, { 0, 0, 1984, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FA508 */
AreaDoor g_motherZoneDArea4Doors[2] = {
    { 0x00, 1, 32, 0, MESSAGE_DOOR_LOCKED, 0x4C, 3, { 0, 0, 1984, 2048 }, { 0, 0, -1472, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* 0x800FA538 */
AreaDoor *g_motherZoneDAreaDoors[5] = {
    g_motherZoneDArea0Doors, g_motherZoneDArea1Doors, g_motherZoneDArea2Doors,
    g_motherZoneDArea3Doors, g_motherZoneDArea4Doors,
};

extern PaletteFadeKey g_motherZoneDPaletteFade3Steps[];

/* 0x800FA7F8 */
PaletteFadeKey g_motherZoneDPaletteFade0Steps[2] = {
    { 0xF8, 0x00, 30, 0 },
    { 0xF9, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA800 */
PaletteFadeKey g_motherZoneDPaletteFade1Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA808 */
PaletteFadeKey g_motherZoneDPaletteFade2Steps[2] = {
    { 0xFC, 0x00, 30, 0 },
    { 0xFD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA818 */
PaletteFadeKey g_motherZoneDPaletteFade4Steps[2] = {
    { 0x88, 0x00, 30, 0 },
    { 0x89, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA820 */
PaletteFadeKey g_motherZoneDPaletteFade5Steps[2] = {
    { 0xBC, 0x00, 30, 0 },
    { 0xBD, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA828 */
PaletteFadeKey g_motherZoneDPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA830 */
PaletteFadeKey g_motherZoneDPaletteFade7Steps[2] = {
    { 0xFE, 0x00, 30, 0 },
    { 0xFF, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA838 */
PaletteFadeKey g_motherZoneDPaletteFade8Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA840 */
PaletteFadeKey g_motherZoneDPaletteFade9Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA848 */
PaletteFadeKey g_motherZoneDPaletteFade10Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA850 */
PaletteFadeKey g_motherZoneDPaletteFade11Steps[8] = {
    { 0xD0, 0x00, 2, 0 }, { 0xD1, 0x00, 2, 0 }, { 0xD2, 0x00, 2, 0 }, { 0xD3, 0x00, 2, 0 },
    { 0xD4, 0x00, 2, 0 }, { 0xD5, 0x00, 2, 0 }, { 0xD6, 0x00, 2, 0 }, { 0xD7, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA870 */
PaletteFadeKey g_motherZoneDPaletteFade12Steps[8] = {
    { 0xA8, 0x00, 2, 0 }, { 0xA9, 0x00, 2, 0 }, { 0xAA, 0x00, 2, 0 }, { 0xAB, 0x00, 2, 0 },
    { 0xAC, 0x00, 2, 0 }, { 0xAD, 0x00, 2, 0 }, { 0xAE, 0x00, 2, 0 }, { 0xAF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA890 */
PaletteFadeKey g_motherZoneDPaletteFade13Steps[8] = {
    { 0xC8, 0x00, 2, 0 }, { 0xC9, 0x00, 2, 0 }, { 0xCA, 0x00, 2, 0 }, { 0xCB, 0x00, 2, 0 },
    { 0xCC, 0x00, 2, 0 }, { 0xCD, 0x00, 2, 0 }, { 0xCE, 0x00, 2, 0 }, { 0xCF, 0x00, 2, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA8B0 */
PaletteFadeKey g_motherZoneDPaletteFade14Steps[9] = {
    { 0xB0, 0x00, 30, 0 }, { 0xB1, 0x00, 1, 0 }, { 0xB2, 0x00, 1, 0 },
    { 0xB3, 0x00, 1, 0 },  { 0xB4, 0x00, 1, 0 }, { 0xB5, 0x00, 1, 0 },
    { 0xB6, 0x00, 1, 0 },  { 0xB7, 0x00, 1, 0 }, { 0xB0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA8D4 */
PaletteFadeKey g_motherZoneDPaletteFade15Steps[9] = {
    { 0xC0, 0x00, 1, 0 }, { 0xC1, 0x00, 1, 0 }, { 0xC2, 0x00, 1, 0 }, { 0xC3, 0x00, 1, 0 },
    { 0xC4, 0x00, 1, 0 }, { 0xC5, 0x00, 1, 0 }, { 0xC6, 0x00, 1, 0 }, { 0xC7, 0x00, 1, PALETTE_FADE_JUMP | 0 },
    { 0xC7, 0x00, 1, 0 },
};

/* 0x800FA8F8 */
StagePaletteFade g_motherZoneDPaletteFades[16] = {
    { g_motherZoneDPaletteFade0Steps, 0 },  { g_motherZoneDPaletteFade1Steps, 0 },
    { g_motherZoneDPaletteFade2Steps, 0 },  { g_motherZoneDPaletteFade3Steps, 0 },
    { g_motherZoneDPaletteFade4Steps, 0 },  { g_motherZoneDPaletteFade5Steps, 0 },
    { g_motherZoneDPaletteFade6Steps, 0 },  { g_motherZoneDPaletteFade7Steps, 0 },
    { g_motherZoneDPaletteFade8Steps, 0 },  { g_motherZoneDPaletteFade9Steps, 0 },
    { g_motherZoneDPaletteFade10Steps, 0 }, { g_motherZoneDPaletteFade11Steps, 0 },
    { g_motherZoneDPaletteFade12Steps, 0 }, { g_motherZoneDPaletteFade13Steps, 0 },
    { g_motherZoneDPaletteFade14Steps, 0 }, { g_motherZoneDPaletteFade15Steps, 0 },
};

void UpdateSeraSparkRing(Model *self);

/* 0x800F9E08 */
ModelFunc g_motherZoneDSeraSparkRingSubtypes[] = {
    UpdateSeraSparkRing,
};

extern EntitySpawn g_motherZoneDArea0StartEntities[];
extern EntitySpawn g_motherZoneDArea1StartEntities[];
extern EntitySpawn g_motherZoneDArea2StartEntities[];
extern EntitySpawn g_motherZoneDArea3StartEntities[];
extern EntitySpawn g_motherZoneDArea4StartEntities[];

/* 0x800FA394 */
EntitySpawn *g_motherZoneDAreaEntities[] = {
    g_motherZoneDArea0StartEntities, g_motherZoneDArea1StartEntities, g_motherZoneDArea2StartEntities,
    g_motherZoneDArea3StartEntities, g_motherZoneDArea4StartEntities,
};

/* 0x800F9DE4 */
ModelFunc g_motherZoneDEmptyModelSubtypes[1] = { 0 };

void UpdateSeraTeleportSparkles(Model *self);

/* 0x800F9DF4 */
ModelFunc g_motherZoneDModelType54Subtypes[] = {
    UpdateSeraTeleportSparkles,
};

void UpdateSeraDashSparks(Model *self);

/* 0x800F9DFC */
ModelFunc g_motherZoneDModelType57Subtypes[] = {
    UpdateSeraDashSparks,
};

/* 0x800F9E0C */
ModelFunc *g_motherZoneDModelTypes[] = {
    g_motherZoneDEmptyModelSubtypes,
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
    g_motherZoneDModelType11Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_motherZoneDRuinsElevatorSubtypes,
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
    g_motherZoneDModelType40Subtypes,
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
    g_motherZoneDModelType54Subtypes,
    g_motherZoneDModelType55Subtypes,
    0,
    g_motherZoneDModelType57Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_motherZoneDModelType5FSubtypes,
    0,
    0,
    0,
    g_motherZoneDModelType63Subtypes,
    0,
    g_motherZoneDSeraSparkRingSubtypes,
};

/* 0x800FA5C4 */
MapTileTextures g_motherZoneDMapTileTextures = {
    { { 0x00, 0x20, 0x1F, 0x20 }, { 0x20, 0x00, 0x3F, 0x00 }, { 0x20, 0x20, 0x3F, 0x20 }, { 0x00, 0x80, 0x1F, 0x80 },
      { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0xA0, 0x1F, 0xA0 }, { 0x20, 0xA0, 0x3F, 0xA0 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x08, 0x09, 0x08, 0x09 }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x04, 0x05, 0x0C, 0x0D },
      { 0x06, 0x07, 0x0E, 0x0F }, { 0x00, 0x00, 0x00, 0x80 }, { 0x14, 0x15, 0x1C, 0x1D }, { 0x16, 0x17, 0x1E, 0x1F },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800FA1B4 */
BackgroundLayerSettings **g_motherZoneDBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800FA1C8 */
uint32_t *g_motherZoneDBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800FA1DC */
EntitySpawn g_motherZoneDArea0StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3584, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 8, 0, 0, 0 }, -4608, 0, 0, 3072 },
    { LIST_END },
};

/* 0x800FA218 */
EntitySpawn g_motherZoneDArea1StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 512, 3072 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 6, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FA254 */
EntitySpawn g_motherZoneDArea2StartEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 2048, 0 },
    { LIST_END },
};

/* 0x800FA27C */
EntitySpawn g_motherZoneDArea3StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 2, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FA2CC */
EntitySpawn g_motherZoneDArea4StartEntities[10] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 1024, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 5, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 12, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 13, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 14, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 15, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 2, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FA588 */
AreaCamera g_motherZoneDAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FA6C4 */
uint32_t g_motherZoneDFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FA744 */
MapRenderSettings g_motherZoneDAreaDrawSettings[5] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800FA810 */
PaletteFadeKey g_motherZoneDPaletteFade3Steps[2] = {
    { 0xEA, 0x00, 1, 0 },
    { 0xEB, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FA978 */
MainDiscSegment g_motherZoneDVoiceClips[8] = {
    { 18, 0, 0, { { 0, 0, 4984 } } },   { 18, 0, 0, { { 0x1, 0, 11393 } } }, { 18, 0, 0, { { 0x2, 0, 7234 } } },
    { 18, 0, 0, { { 0x3, 0, 4459 } } }, { 18, 0, 0, { { 0x4, 0, 7108 } } },  { 18, 0, 0, { { 0x5, 0, 13437 } } },
    { 18, 0, 0, { { 0x6, 0, 4254 } } }, { 18, 0, 0, { { 0x7, 0, 31439 } } },
};

#if MML2_REGION_JP
/* 0x800FA9B8 */
MainDiscSegment g_motherZoneDVoiceClipsHigh[35] = {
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
/* 0x800FA9B8 */
MainDiscSegment g_motherZoneDVoiceClipsHigh[35] = {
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

/* 0x800FB788 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FB7A8 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FB7D0 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FB7F8 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FB820 */
extern SceneWord g_eventScene14CameraScript3[10];
