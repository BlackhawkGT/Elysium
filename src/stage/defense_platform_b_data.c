#include "map_render_settings.h"
#include "area_signal.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "defense_platform_ab_loading.h"
#include "defense_platform_spawner_controls.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "message_trigger_controllers.h"
#include "staff_roll_steps.h"
#include "stage_data.h"
#include "stage_spawner_data.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "scalar_types.h"
#include "entity_spawn.h"
#include "area_camera.h"
#include "map_rooms.h"
#include "zimmerman_spawn_tables.h"
#include "main_disc.h"
#include "message_ids.h"
void UpdateBirdbot_Variant0(Actor *self);
void UpdateBirdbot_Variant1(Actor *self);
void UpdateNinoGunCrewman(Actor *self);
void UpdateNinoDefenseGun(Actor *self);
void UpdateJohnny_DefensePlatform(Actor *self);
void UpdateNinoCrateWorker(Actor *self);
void UpdateZimmerman(Actor *self);
void UpdateZimmerman_Variant1(Actor *self);
void UpdateGunTurret(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateCrate(Model *self);
void UpdateNinoProtectedStructure(Model *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateNinoDefenseGunShell(SceneObject *self);
void DamagingParticles_RunState(SceneObject *self);
void UpdateAttachedGlow(Unit *self);
void UpdateSunLensFlare(SmallEntity *self);
void UpdateDefensePlatformBSpawner(SmallEntity *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void UpdateGunTurretDamageSmoke(SmallEntity *self);
void DefensePlatformBSpawner_WaitForThreeBirdbotsGone(SmallEntity *self, void *data);
void SpawnZimmermanWaveAndWakeActor(SmallEntity *self);
void SpawnZimmermanWaveAndSetActorVariant(SmallEntity *spawner, void *data);
void RunDoorScene0(EventScene *scene);

/* 0x800FD100 */
ActorFunc g_defensePlatformBBirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_Variant1,
};

/* 0x800FD108 */
ActorFunc g_defensePlatformBNinoGunCrewmanSubtypes[] = {
    UpdateNinoGunCrewman,
};

/* 0x800FD10C */
ActorFunc g_defensePlatformBNinoDefenseGunSubtypes[] = {
    UpdateNinoDefenseGun,
};

/* 0x800FD110 */
ActorFunc g_defensePlatformBJohnnySubtypes[] = {
    UpdateJohnny_DefensePlatform,
};

/* 0x800FD114 */
ActorFunc g_defensePlatformBNinoCrateWorkerSubtypes[] = {
    UpdateNinoCrateWorker,
};

/* 0x800FD118 */
ActorFunc g_defensePlatformBZimmermanSubtypes[] = {
    UpdateZimmerman,
    UpdateZimmerman_Variant1,
};

/* 0x800FD120 */
ActorFunc g_defensePlatformBGunTurretSubtypes[] = {
    UpdateGunTurret,
};

/* 0x800FD2B8 */
ModelFunc g_defensePlatformBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FD2BC */
ModelFunc g_defensePlatformBCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800FD2C4 */
ModelFunc g_defensePlatformBNinoProtectedStructureSubtypes[] = {
    UpdateNinoProtectedStructure,
};

/* 0x800FD380 */
SceneObjectFunc g_defensePlatformBObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateBazookaRocket,
    UpdateNinoDefenseGunShell,
    0,
    DamagingParticles_RunState,
};

/* 0x800FD3D0 */
UnitFunc g_defensePlatformBUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow,
};

/* 0x800FD3EC */
SmallEntityFunc g_defensePlatformBSmallTypes[] = {
    0,
    UpdateSunLensFlare,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateDefensePlatformBSpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    WatchLinkedEntityCollision,
    0,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
    UpdateGunTurretDamageSmoke,
};

/* 0x800FD714 */
EventSceneStepFunc g_defensePlatformBEventScenes[] = {
    RunDoorScene0,
};

/* 0x80105EFC */
Handler g_defensePlatformBSpawnerVariant1Steps[] = {
    DefensePlatformBSpawner_WaitForThreeBirdbotsGone,
    SpawnZimmermanWaveAndWakeActor,
    SpawnZimmermanWaveAndSetActorVariant,
};

void UpdateDamagedShipSmoke(Model *self);
void DefensePlatformBSpawner_Variant1(SmallEntity *self);
void CountLiveModelsAndSpawnWave(SmallEntity *spawner);
void RunDefensePlatformTimeline(SmallEntity *self);

/* 0x800FD2C0 */
ModelFunc g_defensePlatformBDamagedShipSmokeSubtypes[] = {
    UpdateDamagedShipSmoke,
};

/* 0x80105EEC */
SmallEntityFunc g_defensePlatformBSpawnerVariants[] = {
    DefensePlatformBSpawner_Variant0,
    DefensePlatformBSpawner_Variant1,
    CountLiveModelsAndSpawnWave,
    RunDefensePlatformTimeline,
};

void UpdateDefensePlatformBProps(Model *self);

/* 0x800FD2B4 */
ModelFunc g_defensePlatformBPropsSubtypes[] = {
    UpdateDefensePlatformBProps,
};

/* 0x800FD0FC */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_defensePlatformBEmptyActorSubtypes[1] = { 0 };

/* 0x800FD124 */
ActorFunc *g_defensePlatformBActorTypes[99] = {
    g_defensePlatformBEmptyActorSubtypes, /* 0x00 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                 /* 0x01..0x2C */
    g_defensePlatformBBirdbotSubtypes, /* 0x2D */
    0,
    0,
    0,
    0,                                        /* 0x2E..0x31 */
    g_defensePlatformBNinoGunCrewmanSubtypes, /* 0x32 */
    g_defensePlatformBNinoDefenseGunSubtypes, /* 0x33 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                /* 0x34..0x3C */
    g_defensePlatformBJohnnySubtypes, /* 0x3D */
    0,
    0,
    0,
    0,
    0,
    0,                                         /* 0x3E..0x43 */
    g_defensePlatformBNinoCrateWorkerSubtypes, /* 0x44 */
    0,
    0,
    0,
    0,                                   /* 0x45..0x48 */
    g_defensePlatformBZimmermanSubtypes, /* 0x49 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x4A..0x61 */
    g_defensePlatformBGunTurretSubtypes /* 0x62 */
};

/* 0x800FD2B0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_defensePlatformBEmptyModelSubtypes[1] = { 0 };

/* 0x800FD2C8 */
ModelFunc *g_defensePlatformBModelTypes[46] = {
    g_defensePlatformBEmptyModelSubtypes,  /* 0x00 */
    g_defensePlatformBPropsSubtypes,       /* 0x01 */
    0,                                     /* 0x02 */
    g_defensePlatformBRisingSmokeSubtypes, /* 0x03 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                          /* 0x04..0x24 */
    g_defensePlatformBCrateSubtypes,            /* 0x25 */
    g_defensePlatformBDamagedShipSmokeSubtypes, /* 0x26 */
    0,
    0,
    0,
    0,
    0,
    0,                                               /* 0x27..0x2C */
    g_defensePlatformBNinoProtectedStructureSubtypes /* 0x2D */
};

/* clang-format off */
/* 0x800FD67C */
GroupSpawn g_defensePlatformBSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800FD694 */
GroupSpawn *g_defensePlatformBSpawnGroups[1] = { g_defensePlatformBSpawnGroup0 };

/* 0x800FD698 */
SpawnTrigger g_defensePlatformBArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FD6AC */
WalkRoutePoint g_defensePlatformBWalkRoute0[6] = {
    { {  1,  2,  4, -1 }, 1024, -1280 },
    { {  0,  3,  5, -1 }, 1024,  1280 },
    { {  0,  3,  4, -1 }, -896, -1280 },
    { {  1,  2,  5, -1 }, -768,  1280 },
    { {  0,  2,  5, -1 },    0,  -384 },
    { {  1,  3,  4, -1 },    0,   384 }
};

/* 0x800FD6DC */
WalkRoutePoint *g_defensePlatformBWalkRoutes[1] = { g_defensePlatformBWalkRoute0 };

/* 0x800FD6A8 */
SpawnTrigger *g_defensePlatformBSpawnTriggers[1] = {
    g_defensePlatformBArea0SpawnTriggers,
};

void DefensePlatformBSpawner_Init(SmallEntity *self);
void DefensePlatformBSpawner_RunVariant(SmallEntity *self);

/* 0x80105ED8 */
SmallEntityFunc g_defensePlatformBSpawnerStates[] = {
    DefensePlatformBSpawner_Init,
    DefensePlatformBSpawner_RunVariant,
};

/* 0x800FD8A4 */
MapRenderSettings g_defensePlatformBAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 6, 128, { 2816, 1408, 704 }, 112, { 3584, 1792, 896 }, 0, 1536, 16, 16, 1792, 1792, 2304, 384 },
};

extern BackgroundLayerSettings *g_stageLayerList[];
extern BackgroundLayerSettings *g_motherZoneFStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsBStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsAStageLayerList[];

/* 0x800FD460 */
BackgroundLayerSettings **g_defensePlatformBStageBackgroundLayers[1] = {
    g_stageLayerList,
};

uint32_t g_defensePlatformBArea0Sky[97] = {
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878,
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFA878,
    0x00FFA878, 0x00FFA878, 0x00FFA878, 0x00FFB080, 0x00FFB080, 0x00FFB882, 0x00FFB882, 0x00FFC088, 0x00FFC088,
    0x00FFC88E, 0x00FFC88E, 0x00FFD097, 0x00FFD097, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0,
    0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0x00FFD8A0, 0xFFFFFFFF
};

/* 0x800FD5E8 */
uint32_t *g_defensePlatformBBackdrops[1] = { g_defensePlatformBArea0Sky };

EntitySpawn g_defensePlatformBArea0Entities[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,              0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1376,  -2048, -1408, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 },    0, -14336,  8192,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,      0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x0A, 0, 3, 0, { 0, 0, 0, 0 },    0,      0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00,              0x2D, 0, 1, 0, { 0, 0, 0, 0 }, 1600,  -2048,   512, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00,              0x01, 0, 3, 0, { 0, 0, 0, 0 }, 1472,  -2360,    80, 1024 },
    { LIST_END }
};

/* 0x800FD678 */
EntitySpawn *g_defensePlatformBAreaEntities[1] = { g_defensePlatformBArea0Entities };

AreaDoor g_defensePlatformBArea0Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 0, { 1600, -2048, -1424, 3072 }, { 1952, -2048, 400, 1024 } },
    { LIST_END }
};

/* 0x800FD710 */
AreaDoor *g_defensePlatformBAreaDoors[1] = { g_defensePlatformBArea0Doors };

/* clang-format on */

void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);

/* 0x801054F8 */
extern ActorFunc g_birdbotPilotSteps[6];

/* 0x80105510 in DAT/ST16T.BIN */
extern uint8_t g_unusedBirdbotWanderTimes[16];

void BazookaRocket_Init(SceneObject *self);
void BazookaRocket_FlyAndHit(struct SceneObject *self);

/* 0x80105A78 */
extern SceneObjectFunc g_bazookaRocketStates[];

void Birdbot_InitVariant0(Actor *self);
void BirdbotPilot_RunStepUntilLifted(Actor *self);
void Birdbot_RunVariant0State(Actor *self);

/* 0x801054E8 */
extern ActorFunc g_birdbotVariant0States[];

/* 0x801054F4 in DAT/ST16T.BIN */
extern uint8_t g_unusedBirdbotBytes[4];

/* 0x800FD718 */
AreaCamera g_defensePlatformBAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FD724 */
MapTileTextures g_defensePlatformBMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x20, 0x00, 0x3F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x01, 0x01, 0x01, 0x01 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800FD824 */
uint32_t g_defensePlatformBAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

#if MML2_REGION_JP
/* 0x800FD8C8 */
MainDiscSegment g_defensePlatformBVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5523 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10303 } } },  { 5, 0, 10296, { { 0x7, 0, 11287 } } },
    { 5, 0, 11280, { { 0x7, 0, 13943 } } },
};
#else
/* 0x800FD8C8 */
MainDiscSegment g_defensePlatformBVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5563 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10383 } } },  { 5, 0, 10376, { { 0x7, 0, 11367 } } },
    { 5, 0, 11360, { { 0x7, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800FD960 */
MainDiscSegment g_defensePlatformBVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1600 } } },    { 6, 0, 1600, { { 0x80, 0, 2592 } } }, { 6, 0, 0, { { 0x81, 0, 705 } } },
    { 6, 0, 704, { { 0x81, 0, 1089 } } },  { 6, 0, 0, { { 0x82, 0, 770 } } },     { 6, 0, 768, { { 0x82, 0, 1090 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 484 } } },
    { 6, 0, 480, { { 0x84, 0, 740 } } },   { 6, 0, 0, { { 0x85, 0, 229 } } },     { 6, 0, 224, { { 0x85, 0, 453 } } },
    { 6, 0, 0, { { 0x86, 0, 198 } } },     { 6, 0, 192, { { 0x86, 0, 806 } } },   { 6, 0, 0, { { 0x87, 0, 839 } } },
    { 6, 0, 832, { { 0x87, 0, 1127 } } },  { 6, 0, 0, { { 0x88, 0, 680 } } },     { 6, 0, 672, { { 0x88, 0, 1224 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1449 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 844 } } },     { 6, 0, 832, { { 0x8C, 0, 1644 } } },  { 6, 0, 0, { { 0x8D, 0, 589 } } },
    { 6, 0, 576, { { 0x8D, 0, 1613 } } },  { 6, 0, 0, { { 0x8E, 0, 1518 } } },    { 6, 0, 1504, { { 0x8E, 0, 2062 } } },
    { 6, 0, 0, { { 0x8F, 0, 1039 } } },    { 6, 0, 1024, { { 0x8F, 0, 2863 } } }, { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 658 } } },     { 6, 0, 640, { { 0x92, 0, 1202 } } },  { 6, 0, 0, { { 0x93, 0, 1107 } } },
    { 6, 0, 1088, { { 0x93, 0, 2099 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 3092 } } },
    { 6, 0, 0, { { 0x95, 0, 501 } } },     { 6, 0, 480, { { 0x95, 0, 1749 } } },  { 6, 0, 0, { { 0x96, 0, 1686 } } },
    { 6, 0, 1664, { { 0x96, 0, 2262 } } }, { 6, 0, 0, { { 0x97, 0, 919 } } },     { 6, 0, 896, { { 0x97, 0, 2135 } } },
    { 6, 0, 0, { { 0x98, 0, 632 } } },
};
#else
/* 0x800FD960 */
MainDiscSegment g_defensePlatformBVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1376 } } },    { 6, 0, 1376, { { 0x80, 0, 2240 } } }, { 6, 0, 0, { { 0x81, 0, 641 } } },
    { 6, 0, 640, { { 0x81, 0, 897 } } },   { 6, 0, 0, { { 0x82, 0, 738 } } },     { 6, 0, 736, { { 0x82, 0, 962 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 356 } } },
    { 6, 0, 352, { { 0x84, 0, 612 } } },   { 6, 0, 0, { { 0x85, 0, 197 } } },     { 6, 0, 192, { { 0x85, 0, 421 } } },
    { 6, 0, 0, { { 0x86, 0, 166 } } },     { 6, 0, 160, { { 0x86, 0, 774 } } },   { 6, 0, 0, { { 0x87, 0, 679 } } },
    { 6, 0, 672, { { 0x87, 0, 967 } } },   { 6, 0, 0, { { 0x88, 0, 456 } } },     { 6, 0, 448, { { 0x88, 0, 872 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1353 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 748 } } },     { 6, 0, 736, { { 0x8C, 0, 1388 } } },  { 6, 0, 0, { { 0x8D, 0, 525 } } },
    { 6, 0, 512, { { 0x8D, 0, 1453 } } },  { 6, 0, 0, { { 0x8E, 0, 1166 } } },    { 6, 0, 1152, { { 0x8E, 0, 1614 } } },
    { 6, 0, 0, { { 0x8F, 0, 719 } } },     { 6, 0, 704, { { 0x8F, 0, 2191 } } },  { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 594 } } },     { 6, 0, 576, { { 0x92, 0, 1042 } } },  { 6, 0, 0, { { 0x93, 0, 1043 } } },
    { 6, 0, 1024, { { 0x93, 0, 1811 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 2516 } } },
    { 6, 0, 0, { { 0x95, 0, 469 } } },     { 6, 0, 448, { { 0x95, 0, 1301 } } },  { 6, 0, 0, { { 0x96, 0, 1206 } } },
    { 6, 0, 1184, { { 0x96, 0, 1782 } } }, { 6, 0, 0, { { 0x97, 0, 631 } } },     { 6, 0, 608, { { 0x97, 0, 1687 } } },
    { 6, 0, 0, { { 0x98, 0, 504 } } },
};
#endif

/* 0x800FDAE8 */
AreaSignal g_defensePlatformBAreaSignals[4] = {
    { 0x12D0020, 0, 0 },
    { 0x330020, 0, 0 },
    { 0x490020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80105D40 */
extern NinoProtectedStructureSetting g_ninoProtectedStructureSettings[4];

/* clang-format off */
/* 0x80105DB0 */
FlaggedEntitySpawn g_defensePlatformBSpawns[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 0, 0 }, -2048, -2176, 1536, 1024, STAGE_FLAG_DEFENSE_PLATFORM_B_GUN_1_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 1, 0 }, -2048, -2176, -1536, 1024, STAGE_FLAG_DEFENSE_PLATFORM_B_GUN_2_DESTROYED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x3D, 0, 1, 0, { 0, 0, 0, 0 }, 384, -2048, 512, 1024, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80105DF8 */
FlaggedEntitySpawn g_defensePlatformBWaveSpawns[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2D, 1, 0, 0, { 2, 0, 0, 0 }, -1408, -2048, 1408, 3328, STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_1_FREE },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2D, 1, 0, 0, { 2, 0, 0, 0 }, -1536, -2048, 1152, 3584, STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_2_FREE },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2D, 1, 0, 0, { 2, 0, 0, 0 }, -1408, -2048, -1152, 2560, STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_3_FREE },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2D, 1, 0, 0, { 2, 0, 0, 0 }, -1280, -2048, -1536, 2560, STAGE_FLAG_DEFENSE_PLATFORM_B_BIRDBOT_SLOT_4_FREE },
};
/* clang-format on */

/* 0x80105E58 */
ZimmermanWaveSpawns g_zimmermanWaveSpawns = { { 0, 1, 3, 4 }, { 1, 3, 3, 5 }, { 1, 3, 5, 5 }, { 0, 2, 3, 4 } };

/* 0x80105E68 */
SpawnSpot g_zimmermanSpawnPlaces[4] = {
    { -1664, -2816, 7168, 0 },
    { -7424, -2816, 1792, 3072 },
    { -7424, -2816, -1536, 3072 },
    { -1664, -2816, -7168, 2048 },
};

/* 0x80105E88 */
SpawnSpot g_zimmermanTargets[10] = {
    { -1280, -2816, -640, 0 },  { -1280, -2816, 896, 0 }, { -256, -2816, -896, 0 }, { -256, -2816, 1664, 0 },
    { 1440, -2048, 240, 0 },    { 1312, -2048, 416, 0 },  { 1312, -2048, 592, 0 },  { 1440, -2048, 768, 0 },
    { 1140, -2048, 784, -592 }, { 908, -2048, 340, 720 },
};

/* 0x80105EE0 */
uint8_t g_defensePlatformBWaveFlags[12] = {
    0x04, 0x05, 0x06, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x00, 0x00, 0x00,
};

/* 0x80106104 */
extern signed char g_quadrantDirections[5];

/* 0x80106109 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x8010615C */
EntitySpawn g_ninoEvent34Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x62, 0, 1, 0, { 0, 0, 0, 0 }, 2048, -2048, 512, 1024 },
};

/* 0x80106170 */
EntitySpawn g_ninoEvent34Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, 0x0A, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 1632, -2048, 192, 1024 },
};

/* 0x80106184 */
EntitySpawn g_ninoEvent34Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, 0x0A, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 1632, -2048, 832, 1024 },
};

/* 0x80106198 */
EntitySpawn g_ninoEvent34Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x49, 1, 0, 0, { 0, 0, 0, 0 }, -1920, -3328, -1792, 2432 },
};

/* 0x801061AC */
EntitySpawn g_ninoEvent34Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, 1472, -2360, 80, 1024 },
};

/* 0x80106330 */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x80106398 */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x80106460 */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x801064E8 */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x801064F8 */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x80106520 */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_defense_platform_b_data[] = {
    {"DAT/ST16T.BIN", (void *)&g_defensePlatformBStageBackgroundLayers, sizeof(g_defensePlatformBStageBackgroundLayers)},
    {0},
};
