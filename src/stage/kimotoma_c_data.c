#include "area_camera.h"
#include "area_door.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_c.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "saul_kada_group_triggers.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateKimotomaHostage(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateMachineGunCannon(Actor *self);
void UpdateMatrixBattery(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateItemPickup(Model *self);
void UpdateExplosionBlast(SceneObject *self);
void UpdateExplosionBlast_SulphurBottomDeck(SceneObject *self);
void UpdateExplosionBlast_PokteVillage(SceneObject *self);
void UpdateExplosionBlast_PokteCavernsB(SceneObject *self);
void UpdateExplosionBlast_MotherZoneF(SceneObject *self);
void UpdateExplosionBlast_MotherZoneD(SceneObject *self);
void UpdateExplosionBlast_MotherZoneA(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsC(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsA(SceneObject *self);
void UpdateExplosionBlast_KimotomaE(SceneObject *self);
void UpdateExplosionBlast_KimotomaC(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaB(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaA(SceneObject *self);
void UpdateExplosionBlast_AbandonedMine(SceneObject *self);
void UpdateMatrixBatteryShell(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateExplosionFlash(Unit *self);
void UpdateCrumbleDust(SmallEntity *self);
void UpdateKimotomaCSpawner(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);

/* 0x800F2D50 */
ActorFunc g_kimotomaCHostageSubtypes[] = {
    UpdateKimotomaHostage,
};

/* 0x800F2D54 */
ActorFunc g_kimotomaCServbotSubtypes[] = {
    UpdateServbot_Common,
};

/* 0x800F2D58 */
ActorFunc g_kimotomaCMachineGunCannonSubtypes[] = {
    UpdateMachineGunCannon,
};

/* 0x800F2D5C */
ActorFunc g_kimotomaCMatrixBatterySubtypes[] = {
    UpdateMatrixBattery,
};

/* 0x800F2DE8 */
ModelFunc g_kimotomaCRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F2DEC */
ModelFunc g_kimotomaCModelType08Subtypes[] = {
    UpdateItemPickup,
};

/* 0x800F2E30 */
SceneObjectFunc g_kimotomaCObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_KimotomaC, 0, 0, 0, 0, UpdateMatrixBatteryShell, UpdateStraightBullet,
};

/* 0x800F2E58 */
UnitFunc g_kimotomaCUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, 0, UpdateExplosionFlash,
};

/* 0x800F2E78 */
SmallEntityFunc g_kimotomaCSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateCrumbleDust,
    UpdateKimotomaCSpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
};

/* 0x800F3418 */
EventSceneStepFunc g_kimotomaCEventScenes[] = {
    RunDoorScene0,
    RunDoorScene1,
};

void UpdateKimotomaCProps(Model *self);

/* 0x800F2DE4 */
ModelFunc g_kimotomaCPropsSubtypes[] = {
    UpdateKimotomaCProps,
};

/* clang-format off */
/* 0x800F35D0 */
MapRenderSettings g_kimotomaCAreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4,   0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0,  66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4,   0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

uint32_t g_kimotomaCAreaDrawSettingsPadding[2] = { 0, 0 };

/* 0x800F32A0 */
SpawnTrigger g_kimotomaCNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800F32A8 */
SpawnTrigger *g_kimotomaCSpawnTriggers[4] = {
    g_kimotomaCNoSpawnTriggers,
    g_kimotomaCNoSpawnTriggers,
    g_kimotomaCNoSpawnTriggers,
    g_kimotomaCNoSpawnTriggers,
};

/* 0x800F2D60 */
ActorFunc *g_kimotomaCActorTypes[32] = {
    g_kimotomaCHostageSubtypes, /* 0x00 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                          /* 0x01..0x0A */
    g_kimotomaCServbotSubtypes, /* 0x0B */
    0,
    0,
    0,                                   /* 0x0C..0x0E */
    g_kimotomaCMachineGunCannonSubtypes, /* 0x0F */
    0,
    0,
    0,
    0,                                /* 0x10..0x13 */
    g_kimotomaCMatrixBatterySubtypes, /* 0x14 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0 /* 0x15..0x1F */
};

/* Unused model type 0 has one null subtype. */
ModelFunc g_kimotomaCEmptyModelSubtypes[1] = { 0 };

/* 0x800F2DF0 */
ModelFunc *g_kimotomaCModelTypes[16] = {
    g_kimotomaCEmptyModelSubtypes,  /* 0x00 */
    g_kimotomaCPropsSubtypes,       /* 0x01 */
    0,                              /* 0x02 */
    g_kimotomaCRisingSmokeSubtypes, /* 0x03 */
    0,
    0,
    0,
    0,                              /* 0x04..0x07 */
    g_kimotomaCModelType08Subtypes, /* 0x08 */
    0,
    0,
    0,
    0,
    0,
    0,
    0 /* 0x09..0x0F */
};

uint32_t g_kimotomaCAreas0To1Sky[97] = {
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870,
    0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F89870, 0x00F8F8EC, 0x00F8F8EC, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878,
    0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0x00506878, 0xFFFFFFFF
};

/* 0x800F308C */
uint32_t *g_kimotomaCBackdrops[4] = { g_kimotomaCAreas0To1Sky, g_kimotomaCAreas0To1Sky, 0, 0 };

/* clang-format off */
EntitySpawn g_kimotomaCArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -608, -1, 96, 2048 },
    { LIST_END }
};

EntitySpawn g_kimotomaCArea1Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0,   -1,    0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 4639,    0, -768, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 4639, -128, -768, 1024 },
    { LIST_END }
};

EntitySpawn g_kimotomaCArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 },
    { LIST_END }
};

EntitySpawn g_kimotomaCArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 3072 },
    { LIST_END }
};

/* 0x800F3164 */
EntitySpawn *g_kimotomaCAreaEntities[4] = { g_kimotomaCArea0Entities, g_kimotomaCArea1Entities,
                                            g_kimotomaCArea2Entities, g_kimotomaCArea3Entities };

GroupSpawn g_kimotomaCSpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 }, 2304, 0, -1280, 1024, STAGE_FLAG_KIMOTOMA_C_CANNON_1_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 }, 2304, 0,  -256, 1024, STAGE_FLAG_KIMOTOMA_C_CANNON_2_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0F, 0, 0, 0, { 0, 0, 0, 0 }, 1792, 0,  -768, 1024, STAGE_FLAG_KIMOTOMA_C_CANNON_3_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x14, 0, 0, 0, { 0, 0, 0, 0 }, 3200, 0,  -768, 1024, STAGE_FLAG_KIMOTOMA_C_MATRIX_BATTERY_DESTROYED },
    { LIST_END }
};

GroupSpawn g_kimotomaCSpawnGroup1[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 4480,    0,  768, 720, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 4576, -384, 1280, 848, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 4352, -896,  768, 976, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, 4480,    0,  256,   0, STAGE_FLAG_KIMOTOMA_C_PROP_1_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, 4352,    0,  384,   0, STAGE_FLAG_KIMOTOMA_C_PROP_2_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, 4288,    0,  184,   0, STAGE_FLAG_KIMOTOMA_C_PROP_3_DESTROYED },
    { LIST_END }
};

/* 0x800F3294 */
GroupSpawn *g_kimotomaCSpawnGroups[3] = {
    g_kimotomaCSpawnGroup0,
    g_kimotomaCSpawnGroup1,
    &g_kimotomaCSpawnGroup1[3],
};

AreaDoor g_kimotomaCArea0Doors[3] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x29, 1, { -512, 0, -608, 0 }, { 1536, -385, 3968, 0 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2B, 1, { 96, 0, 256, 3072 }, { -3424, -1, -1024, 3072 } },
    { LIST_END }
};

AreaDoor g_kimotomaCArea1Doors[5] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2B, 0, { -3648, 0, -1024, 1024 }, { -128, -1, 256, 1024 } },
    { 0x01, 1, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2C, 0, { 4672, 0, -768, 3072 },   { -352, -1, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 2, { -2480, 0, 768, 3072 },   { -256, 7, 256, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 3, { 2456, 0, 1280, 1024 },   { 768, -1, 256, 1024 } },
    { LIST_END }
};

AreaDoor g_kimotomaCArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 3, { 464, 0, 636, 3072 },  { -848, -1, 256, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 1, { -464, 0, 256, 1024 }, { -2800, -1, 768, 1024 } },
    { LIST_END }
};

AreaDoor g_kimotomaCArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 2, { -1488, 0, 256, 1024 }, { 112, 7, 640, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2B, 1, { 1488, 0, 256, 3072 },  { 2816, -1, 1280, 3072 } },
    { LIST_END }
};

/* 0x800F3408 */
AreaDoor *g_kimotomaCAreaDoors[4] = { g_kimotomaCArea0Doors, g_kimotomaCArea1Doors, g_kimotomaCArea2Doors,
                                      g_kimotomaCArea3Doors };

/* clang-format on */

extern StageAreaUpdate g_emptyFourAreaUpdates[];
extern StageAreaUpdate g_kimotomaCAreaUpdatesStory12[];

/* 0x800F3860 */
StageAreaUpdate *g_kimotomaCStageAreaEvents[] = {
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates,
    g_kimotomaCAreaUpdatesStory12, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,        g_emptyFourAreaUpdates, g_emptyFourAreaUpdates, g_emptyFourAreaUpdates,
    g_emptyFourAreaUpdates,
};

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800F4158 */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800F2EF8 */
BackgroundLayerSettings **g_kimotomaCBackgroundLayers[] = {
    0,
    0,
    0,
    0,
};

/* 0x800F3420 */
AreaCamera g_kimotomaCAreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F3450 */
MapTileTextures g_kimotomaCMapTileTextures = {
    { { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x06, 0x07, 0x0E, 0x0F }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800F3550 */
uint32_t g_kimotomaCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

#if MML2_REGION_JP
/* 0x800F3668 */
MainDiscSegment g_kimotomaCVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 2464 } } },
    { 13, 0, 0, { { 0x81, 0, 1281 } } }, { 13, 0, 1280, { { 0x81, 0, 2913 } } },
    { 13, 0, 0, { { 0x82, 0, 1378 } } }, { 13, 0, 1376, { { 0x82, 0, 2210 } } },
    { 13, 0, 0, { { 0x83, 0, 707 } } },  { 13, 0, 704, { { 0x83, 0, 1635 } } },
    { 13, 0, 0, { { 0x84, 0, 1284 } } }, { 13, 0, 1280, { { 0x84, 0, 1636 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1829 } } },
    { 13, 0, 0, { { 0x86, 0, 1126 } } }, { 13, 0, 1120, { { 0x86, 0, 3238 } } },
    { 13, 0, 0, { { 0x87, 0, 871 } } },  { 13, 0, 864, { { 0x87, 0, 2823 } } },
    { 13, 0, 0, { { 0x88, 0, 2088 } } }, { 13, 0, 2080, { { 0x88, 0, 3240 } } },
    { 13, 0, 0, { { 0x89, 0, 681 } } },  { 13, 0, 672, { { 0x89, 0, 1097 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 1290 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 364 } } },  { 13, 0, 352, { { 0x8C, 0, 556 } } },
    { 13, 0, 0, { { 0x8D, 0, 365 } } },  { 13, 0, 352, { { 0x8D, 0, 845 } } },
    { 13, 0, 0, { { 0x8E, 0, 974 } } },  { 13, 0, 960, { { 0x8E, 0, 1454 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 911 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 624 } } },
    { 13, 0, 0, { { 0x91, 0, 625 } } },  { 13, 0, 608, { { 0x91, 0, 1201 } } },
    { 13, 0, 0, { { 0x92, 0, 2002 } } }, { 13, 0, 1984, { { 0x92, 0, 2930 } } },
    { 13, 0, 0, { { 0x93, 0, 947 } } },  { 13, 0, 928, { { 0x93, 0, 1523 } } },
    { 13, 0, 0, { { 0x94, 0, 628 } } },  { 13, 0, 608, { { 0x94, 0, 1428 } } },
    { 13, 0, 0, { { 0x95, 0, 725 } } },  { 13, 0, 704, { { 0x95, 0, 1685 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 918 } } },
    { 13, 0, 0, { { 0x97, 0, 631 } } },  { 13, 0, 608, { { 0x97, 0, 1655 } } },
    { 13, 0, 0, { { 0x98, 0, 888 } } },  { 13, 0, 864, { { 0x98, 0, 1720 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1850 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 955 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1244 } } },
    { 13, 0, 0, { { 0x9D, 0, 701 } } },
};
#else
/* 0x800F3668 */
MainDiscSegment g_kimotomaCVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 1792 } } },
    { 13, 0, 0, { { 0x81, 0, 1185 } } }, { 13, 0, 1184, { { 0x81, 0, 2785 } } },
    { 13, 0, 0, { { 0x82, 0, 1282 } } }, { 13, 0, 1280, { { 0x82, 0, 1794 } } },
    { 13, 0, 0, { { 0x83, 0, 643 } } },  { 13, 0, 640, { { 0x83, 0, 1251 } } },
    { 13, 0, 0, { { 0x84, 0, 1124 } } }, { 13, 0, 1120, { { 0x84, 0, 1412 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1477 } } },
    { 13, 0, 0, { { 0x86, 0, 838 } } },  { 13, 0, 832, { { 0x86, 0, 2630 } } },
    { 13, 0, 0, { { 0x87, 0, 519 } } },  { 13, 0, 512, { { 0x87, 0, 1959 } } },
    { 13, 0, 0, { { 0x88, 0, 1992 } } }, { 13, 0, 1984, { { 0x88, 0, 2760 } } },
    { 13, 0, 0, { { 0x89, 0, 489 } } },  { 13, 0, 480, { { 0x89, 0, 937 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 970 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 300 } } },  { 13, 0, 288, { { 0x8C, 0, 492 } } },
    { 13, 0, 0, { { 0x8D, 0, 301 } } },  { 13, 0, 288, { { 0x8D, 0, 653 } } },
    { 13, 0, 0, { { 0x8E, 0, 942 } } },  { 13, 0, 928, { { 0x8E, 0, 1326 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 815 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 592 } } },
    { 13, 0, 0, { { 0x91, 0, 497 } } },  { 13, 0, 480, { { 0x91, 0, 945 } } },
    { 13, 0, 0, { { 0x92, 0, 1938 } } }, { 13, 0, 1920, { { 0x92, 0, 2674 } } },
    { 13, 0, 0, { { 0x93, 0, 755 } } },  { 13, 0, 736, { { 0x93, 0, 1299 } } },
    { 13, 0, 0, { { 0x94, 0, 596 } } },  { 13, 0, 576, { { 0x94, 0, 1236 } } },
    { 13, 0, 0, { { 0x95, 0, 693 } } },  { 13, 0, 672, { { 0x95, 0, 1653 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 790 } } },
    { 13, 0, 0, { { 0x97, 0, 599 } } },  { 13, 0, 576, { { 0x97, 0, 1623 } } },
    { 13, 0, 0, { { 0x98, 0, 856 } } },  { 13, 0, 832, { { 0x98, 0, 1656 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1658 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 795 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1116 } } },
    { 13, 0, 0, { { 0x9D, 0, 605 } } },
};
#endif

/* clang-format off */
/* 0x800F3C9C */
KimotomaCArea1Spawns g_kimotomaCArea1Spawns = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x08, 0, 1, 0, { 235, 3, 1, 50 }, 3200, -96, -768, 0 },
    { { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 38, 0, { 0, 0, 0, 0 }, 4736, -384, -512, 1024 },
      { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_KIMOTOMA_C_GO_AROUND_THROUGH_HOUSE, 0, 12, 0 }, 900, 0, 0, 0x5CC } },
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_KIMOTOMA_C_KEY_FOR_DOOR, 0, 12, 0 }, 900, 0, 0, 0x5CD },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x02, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 }
};
/* clang-format on */

/* 0x800F4254 */
extern signed char g_quadrantDirections[5];

/* 0x800F4259 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

void KimotomaC_ExplodeWhenPieceBroken(SmallEntity *spawner);

/* 0x800F41BC */
SmallEntityFunc g_kimotomaCSpawnerVariants[] = {
    DoNothing,
    KimotomaC_ExplodeWhenPieceBroken,
};

/* 0x800F41B4 */
SmallEntityFunc g_kimotomaCSpawnerStates[] = {
    KimotomaC_InitSpawner,
    KimotomaC_RunSpawnerKind,
};
