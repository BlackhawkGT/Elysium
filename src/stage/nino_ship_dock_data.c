#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "mutti_gun_collision_tables.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_data.h"
#include "stage_spawner_data.h"
#include "stage_spawner_dispatch.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateExplosionFlash(Unit *self);
void UpdateAttachedGlow(Unit *self);
void RunDoorScene0(EventScene *scene);
void UpdateTownsperson(Actor *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateRoll_FlyingShipDockScene(Actor *self);
void UpdateBirdbot_Variant0(Actor *self);
void UpdateBirdbot_Variant1(Actor *self);
void UpdateBirdbot_FlyingShipDockScene_Variant2(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateFlutter_FlyingShipDock_Variant1(Actor *self);
void UpdateGlydesAirship_FlyingShipDock(Actor *self);
void UpdateGuildmaster_FlyingShipDockScene(Actor *self);
void UpdateJohnny(Actor *self);
void UpdateGunTurret(Actor *self);
void UpdateGlyde_FlyingShipDock(Actor *self);
void UpdateLoopingAnimatedModel(Actor *self);
void UpdateLoopingAnimatedModel_Stage46(Actor *self);
void UpdateLoopingAnimatedModel_FlutterA(Actor *self);
void UpdateFlyingShipDockProps(Model *self);
void UpdateRisingSmoke(Model *self);
void UpdateSkovorod(Model *self);
void UpdateMutti(Model *self);
void UpdateNinoProtectedStructure(Model *self);
void UpdateFlyingShipDockElevator(Model *self);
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
void UpdateStraightBullet(SceneObject *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateSunLensFlare(SmallEntity *self);
void UpdateNinoShipDockSpawner(SmallEntity *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void PlayEventScene4(EventScene *scene);

/* 0x800FDFC0 */
ActorFunc g_ninoShipDockTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800FDFC8 */
ActorFunc g_ninoShipDockRollSubtypes[] = {
    UpdateRoll_FlyingShipDockScene,
};

/* 0x800FDFCC */
ActorFunc g_ninoShipDockBirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_Variant1,
    UpdateBirdbot_FlyingShipDockScene_Variant2,
};

/* 0x800FDFD8 */
ActorFunc g_ninoShipDockFlutterSubtypes[] = {
    UpdateFlutter,
    UpdateFlutter_FlyingShipDock_Variant1,
};

/* 0x800FDFE0 */
ActorFunc g_ninoShipDockGlydesAirshipSubtypes[] = {
    UpdateGlydesAirship_FlyingShipDock,
};

/* 0x800FDFE4 */
ActorFunc g_ninoShipDockGuildmasterSubtypes[] = {
    UpdateGuildmaster_FlyingShipDockScene,
};

/* 0x800FDFE8 */
ActorFunc g_ninoShipDockJohnnySubtypes[] = {
    UpdateJohnny,
};

/* 0x800FDFEC */
ActorFunc g_ninoShipDockGunTurretSubtypes[] = {
    UpdateGunTurret,
};

/* 0x800FDFF0 */
ActorFunc g_ninoShipDockGlydeSubtypes[] = {
    UpdateGlyde_FlyingShipDock,
};

/* 0x800FDFF4 */
ActorFunc g_ninoShipDockLoopingAnimatedModelSubtypes[] = {
    UpdateLoopingAnimatedModel,
};

/* 0x800FE1A8 */
ModelFunc g_ninoShipDockFlyingShipDockPropsSubtypes[] = {
    UpdateFlyingShipDockProps,
};

/* 0x800FE1AC */
ModelFunc g_ninoShipDockRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FE1B0 */
ModelFunc g_ninoShipDockModelType1ESubtypes[] = {
    UpdateSkovorod,
};

/* 0x800FE1B4 */
ModelFunc g_ninoShipDockModelType21Subtypes[] = {
    UpdateMutti,
};

/* 0x800FE1BC */
ModelFunc g_ninoShipDockModelType2DSubtypes[] = {
    UpdateNinoProtectedStructure,
};

/* 0x800FE1C0 */
ModelFunc g_ninoShipDockModelType2FSubtypes[] = {
    UpdateFlyingShipDockElevator,
};

/* 0x800FE284 */
SceneObjectFunc g_ninoShipDockObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast, 0, 0, 0, 0, 0, UpdateStraightBullet, 0, 0, 0, 0, 0, 0, UpdateBazookaRocket,
};

/* 0x800FE2C8 */
UnitFunc g_ninoShipDockUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, UpdateAttachedGlow, UpdateExplosionFlash,
};

/* 0x800FE2E8 */
SmallEntityFunc g_ninoShipDockSmallTypes[] = {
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
    UpdateNinoShipDockSpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
};

/* 0x800FE648 */
EventSceneStepFunc g_ninoShipDockEventScenes[] = {
    RunDoorScene0, 0, 0, 0, PlayEventScene4,
};

void UpdateDamagedShipSmoke(Model *self);
void NinoShipDockSpawner_Variant0(SmallEntity *self);
void FlagDestroyedMapPieces(SmallEntity *spawner);
void NinoShipDockSpawner_Variant3(SmallEntity *self);

/* 0x800FE1B8 */
ModelFunc g_ninoShipDockModelType26Subtypes[] = {
    UpdateDamagedShipSmoke,
};

/* 0x80107AF0 */
SmallEntityFunc g_ninoShipDockSpawnerVariants[] = {
    NinoShipDockSpawner_Variant0,
    NinoShipDockSpawner_Variant0,
    FlagDestroyedMapPieces,
    NinoShipDockSpawner_Variant3,
};

/* clang-format off */
/* 0x800FE900 */
MapRenderSettings g_ninoShipDockAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 6, 128, { 2816, 1408, 704 }, 112, { 3584, 1792, 896 }, 0, 1536, 16, 16, 1792, 1280, 2304, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

void NinoShipDockSpawner_Init(SmallEntity *self);
void NinoShipDockSpawner_RunVariant(SmallEntity *self);

/* 0x80107AE8 */
SmallEntityFunc g_ninoShipDockSpawnerStates[] = {
    NinoShipDockSpawner_Init,
    NinoShipDockSpawner_RunVariant,
};

/* 0x800FE1C4 */
ModelFunc *g_ninoShipDockModelTypes[48] = {
    0,
    g_ninoShipDockFlyingShipDockPropsSubtypes,
    0,
    g_ninoShipDockRisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoShipDockModelType1ESubtypes,
    0,
    0,
    g_ninoShipDockModelType21Subtypes,
    0,
    0,
    0,
    0,
    g_ninoShipDockModelType26Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoShipDockModelType2DSubtypes,
    0,
    g_ninoShipDockModelType2FSubtypes,
};

/* 0x800FE5A8 */
SpawnTrigger g_ninoShipDockAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FE5B8 */
SpawnTrigger *g_ninoShipDockSpawnTriggers[3] = {
    g_ninoShipDockAreas0To2SpawnTriggers,
    g_ninoShipDockAreas0To2SpawnTriggers,
    g_ninoShipDockAreas0To2SpawnTriggers,
};

extern BackgroundLayerSettings *g_stageLayerList[];
extern BackgroundLayerSettings *g_motherZoneFStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsBStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsAStageLayerList[];

/* 0x800FE358 */
BackgroundLayerSettings **g_ninoShipDockBackgroundLayers[3] = {
    g_stageLayerList,
    g_stageLayerList,
    g_stageLayerList,
};

/* 0x800FDFC4 */
ActorFunc g_ninoShipDockTownspersonFixedMessageNpcSubtypes[1] = { UpdateTownsperson_FixedMessageNpc };

/* 0x800FDFF8 */
ActorFunc *g_ninoShipDockActorTypes[107] = {
    /* 0x00 */ g_ninoShipDockTownspersonSubtypes,
    g_ninoShipDockTownspersonFixedMessageNpcSubtypes,
    g_ninoShipDockRollSubtypes,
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
    g_ninoShipDockBirdbotSubtypes,
    0,
    0,
    /* 0x30 */ g_ninoShipDockFlutterSubtypes,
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
    g_ninoShipDockGlydesAirshipSubtypes,
    0,
    0,
    0,
    /* 0x58 */ 0,
    0,
    0,
    g_ninoShipDockGuildmasterSubtypes,
    g_ninoShipDockJohnnySubtypes,
    0,
    0,
    0,
    /* 0x60 */ 0,
    0,
    g_ninoShipDockGunTurretSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x68 */ 0,
    g_ninoShipDockGlydeSubtypes,
    g_ninoShipDockLoopingAnimatedModelSubtypes
};

/* 0x800FE364 */
uint32_t g_ninoShipDockAreas0To2Sky[97] = {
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

/* 0x800FE4E8 */
uint32_t *g_ninoShipDockBackdrops[3] = { g_ninoShipDockAreas0To2Sky, g_ninoShipDockAreas0To2Sky,
                                         g_ninoShipDockAreas0To2Sky };

/* clang-format off */
/* 0x800FE4F4 */
EntitySpawn g_ninoShipDockArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,              0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1808,  -2049, -768, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 },     0, -14336, 8192,    0 },
    { LIST_END }
};
/* clang-format on */

/* 0x800FE530 */
EntitySpawn g_ninoShipDockArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, { LIST_END }
};

/* 0x800FE558 */
EntitySpawn g_ninoShipDockArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, { LIST_END }
};

/* 0x800FE580 */
EntitySpawn *g_ninoShipDockAreaEntities[3] = {
    g_ninoShipDockArea0Entities,
    g_ninoShipDockArea1Entities,
    g_ninoShipDockArea2Entities,
};

/* 0x800FE58C */
GroupSpawn g_ninoShipDockSpawnGroup0[1] = { { LIST_END } };

/* 0x800FE5A4 */
GroupSpawn *g_ninoShipDockSpawnGroups[1] = {
    g_ninoShipDockSpawnGroup0,
};

/* clang-format off */
/* 0x800FE5C4 */
AreaDoor g_ninoShipDockArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 0, { -2448, -2048, 3168, 2048 }, { -640, -2048, -1664, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { -1472, -2048, -768, 3072 }, { 192, -1, -384, 1024 } },
    { LIST_END }
};
/* clang-format on */

/* 0x800FE60C */
AreaDoor g_ninoShipDockArea1NoDoors[1] = { { LIST_END } };

/* 0x800FE624 */
AreaDoor g_ninoShipDockArea2NoDoors[1] = { { LIST_END } };

/* 0x800FE63C */
AreaDoor *g_ninoShipDockAreaDoors[3] = { g_ninoShipDockArea0Doors, g_ninoShipDockArea1NoDoors,
                                         g_ninoShipDockArea2NoDoors };

/* 0x80107AB8 */
int16_t g_ninoShipDockGroup0Spots[2][4] = {
    /* 0 */ { -2816, -2048, -768, 2048 },
    /* 1 */ { -2304, -2048, -512, 1920 },
};

/* 0x80107AC8 */
int16_t g_ninoShipDockGroup1Spots[3][4] = {
    /* 0 */ { -2688, -2048, -1792, 2256 },
    /* 1 */ { -2432, -2048, -1536, 1968 },
    /* 2 */ { -2304, -2048, -1152, 2128 },
};

/* 0x80107AE0 */
int16_t *g_ninoShipDockGroupSpots[2] = {
    &g_ninoShipDockGroup0Spots[0][0],
    &g_ninoShipDockGroup1Spots[0][0],
};

extern StageAreaUpdate g_ninoShipDockAndPoktePlainsEarlyAreaUpdates[];
extern StageAreaUpdate g_ninoShipDockAreaUpdatesStory6[];
extern StageAreaUpdate g_ninoShipDockAreaUpdatesStory7To8[];
extern StageAreaUpdate g_ninoShipDockAreaUpdatesStory9[];
extern StageAreaUpdate g_ninoShipDockAreaUpdatesStory10To20[];

/* 0x800FEBD8 */
StageAreaUpdate *g_stageAreaEvents[] = {
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAndPoktePlainsEarlyAreaUpdates,
    g_ninoShipDockAreaUpdatesStory6,
    g_ninoShipDockAreaUpdatesStory7To8,
    g_ninoShipDockAreaUpdatesStory7To8,
    g_ninoShipDockAreaUpdatesStory9,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
    g_ninoShipDockAreaUpdatesStory10To20,
};

void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);

/* 0x80106FA0 */
extern ActorFunc g_birdbotPilotSteps[6];

/* 0x80106FB8 */
extern uint8_t g_unusedBirdbotWanderTimes[16];

void BazookaRocket_Init(SceneObject *self);
void BazookaRocket_FlyAndHit(SceneObject *self);

/* 0x801074F0 */
extern SceneObjectFunc g_bazookaRocketStates[];

void Birdbot_InitVariant0(Actor *self);
void BirdbotPilot_RunStepUntilLifted(Actor *self);
void Birdbot_RunVariant0State(Actor *self);

/* 0x80106F90 */
extern ActorFunc g_birdbotVariant0States[];

/* 0x80106F9C */
uint8_t g_ninoShipDockUnusedBirdbotBytes[4] = { 1, 9, 10, 11 };

void FlyingShipDockProps_Init(Model *self);
void FlyingShipDockProps_RunVariant(Model *self);

/* 0x8010752C */
ModelFunc g_flyingShipDockPropsStates[] = {
    FlyingShipDockProps_Init,
    FlyingShipDockProps_RunVariant,
};

/* 0x80107534 */
uint8_t g_flyingShipDockPropsUnusedModels[4] = { 0, 1, 2, 3 };

/* 0x800FE65C */
AreaCamera g_ninoShipDockAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FE680 */
MapTileTextures g_ninoShipDockMapTileTextures = {
    { { 0, 0, 31, 0 }, { 32, 0, 63, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 },  { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 },  { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 },  { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 },  { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 } },
    { { 0, 0, 0, 0 }, { 1, 1, 1, 1 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

/* 0x800FE780 */
uint32_t g_ninoShipDockAreaFogLevels[3][32] = {
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#if MML2_REGION_JP
/* 0x800FE96C */
MainDiscSegment g_ninoShipDockVoiceClips[19] = {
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
/* 0x800FE844 */
MainDiscSegment g_ninoShipDockVoiceClips[19] = {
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
/* 0x800FEA04 */
MainDiscSegment g_ninoShipDockVoiceClipsHigh[49] = {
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
/* 0x800FE8DC */
MainDiscSegment g_ninoShipDockVoiceClipsHigh[49] = {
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

/* 0x800FEB8C */
AreaSignal g_ninoShipDockAreaSignals[2] = {
    { 0x12D0020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x800FEDB0 */
NinoShipDockEntityGroup g_ninoShipDockEntityGroup = {
    {
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 29, 0, { 0, 129, 1, MESSAGE_NINO_SHIP_DOCK_DONE_FOR_WORKER_TALK }, -2816, -2048, -896, 63744 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 30, 0, { 1, 129, 0, MESSAGE_NINO_SHIP_DOCK_WORRIED_WORKER_TALK }, -2816, -2048, -640, 65216 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -2048, 2048, 0 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 29, 0, { 0, 128, 0, MESSAGE_NINO_SHIP_DOCK_DONE_FOR_WORKER_TALK }, -2834, -2048, -959, 1024 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 30, 0, { 1, 128, 1, MESSAGE_NINO_SHIP_DOCK_WORRIED_WORKER_TALK }, -2816, -2048, -896, 2048 },
    },
    {
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, MESSAGE_NINO_SHIP_DOCK_DATA_ADVICE, MESSAGE_DATA_MENU }, -2304, -2048, 2688, 0 },
        { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, 0 }, -2176, -2048, 2688, 0 },
    },
};
/* clang-format on */

/* 0x80107124 */
extern uint16_t g_birdbotBlinkParts[10];

/* 0x80107164 */
CollisionShape g_loopingAnimatedModelCollisionShape = {
    -32, 32, -32, 32, -32, 32,
};

/* 0x801077CC */
MuttiGunSpot g_muttiGunCollisionTables[6] = {
    { 104, 0, -192, -1024 }, { 104, 0, -32, -1024 }, { 104, 0, 128, -1024 },
    { -104, 0, -192, 1024 }, { -104, 0, -32, 1024 }, { -104, 0, 128, 1024 },
};

/* 0x80107734 */
extern NinoProtectedStructureSetting g_ninoProtectedStructureSettings[4];

/* 0x80107AB0 */
ShipDockSpawnGroup g_ninoShipDockGroups[2] = {
    { 2, 1, 4, 0 },
    { 3, 4, 2, 2 },
};

/* 0x80107BBC */
extern signed char g_quadrantDirections[5];

/* 0x80107BC1 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
/* 0x80107BC2 */
extern uint16_t g_quadrantDirectionsPadding2;

/* clang-format off */
/* 0x80107D60 */
EntitySpawn g_ninoEvent39Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x54, 0, 0, 0, { 0, 0, 0, 0 }, 0, -2048, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D74 */
EntitySpawn g_ninoEvent39GlydesAirship[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x54, 0, 1, 0, { 0, 0, 0, 0 }, 0, -2048, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D88 */
EntitySpawn g_ninoEvent39GlydeTalking[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x69, 0, 0, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D9C */
EntitySpawn g_ninoEvent39GlydeStanding[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x69, 0, 1, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DB0 */
EntitySpawn g_ninoEvent39Variant3Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, 96, 0, -96, 1664 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DC4 */
EntitySpawn g_ninoEvent39BlinkingBirdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 2, 4, 0, { 0, 0, 0, 0 }, 0, 0, -96, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DD8 */
EntitySpawn g_ninoEvent39Variant2Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 2, 2, 0, { 0, 0, 0, 0 }, -96, 0, -96, 2304 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107DEC */
EntitySpawn g_ninoEvent39Variant1Birdbot[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 2, 1, 0, { 0, 0, 0, 0 }, 0, 48, -256, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E00 */
EntitySpawn g_ninoEvent39LoopingAnimatedModel[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x02, 0x6A, 0, 0, 0, { 1, 0, 0, 0 }, 0, 48, -256, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E14 */
EntitySpawn g_ninoEvent39Variant0Birdbot1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, 128, 32, 80, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E28 */
EntitySpawn g_ninoEvent39Variant0Birdbot2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -128, 32, 80, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E3C */
EntitySpawn g_ninoEvent39Birdbots[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 }, -128, 96, -224, 256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 13, SPAWN_ACTOR, 0x02, 0x2D, 2, 0, 0, { 0, 0, 0, 0 },    0,  0,    0,   0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E64 */
EntitySpawn g_ninoEvent39Johnny[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 14, SPAWN_ACTOR, 0x02, 0x5C, 0, 1, 0, { 0, 0, 0, 0 }, -2816, -2049, -1920, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E78 */
EntitySpawn g_ninoEvent39Guildmaster[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 15, SPAWN_ACTOR, 0x02, 0x5B, 0, 1, 0, { 0, 0, 0, 0 }, -2834, -2049, -1983, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107E8C */
EntitySpawn g_ninoEvent39Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 16, SPAWN_ACTOR, 0x02, 0x02, 0,  1, 0, { 0, 0, 0, 0 },    -2816, -2049, -1850,  1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 17, SPAWN_ACTOR, 0x02, 0x00, 0, 29, 0, { 0, 129, 1, MESSAGE_NINO_SHIP_DOCK_DONE_FOR_WORKER_TALK }, -2816, -2048,  -896, 63744 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 18, SPAWN_ACTOR, 0x02, 0x00, 0, 30, 0, { 1, 129, 0, MESSAGE_NINO_SHIP_DOCK_WORRIED_WORKER_TALK }, -2816, -2048,  -640, 65216 },
};
/* clang-format on */

/* 0x80108408 */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x80108470 */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x80108538 */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x801085C0 */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x801085D0 */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x801085F8 */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ship_dock_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropsStates, sizeof(g_flyingShipDockPropsStates)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropsUnusedModels, sizeof(g_flyingShipDockPropsUnusedModels)},
    {"DAT/ST1703T.BIN", (void *)&g_loopingAnimatedModelCollisionShape, sizeof(g_loopingAnimatedModelCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_muttiGunCollisionTables, sizeof(g_muttiGunCollisionTables)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Birdbots, sizeof(g_ninoEvent39Birdbots)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39BlinkingBirdbot, sizeof(g_ninoEvent39BlinkingBirdbot)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Entities, sizeof(g_ninoEvent39Entities)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39GlydeStanding, sizeof(g_ninoEvent39GlydeStanding)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39GlydeTalking, sizeof(g_ninoEvent39GlydeTalking)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39GlydesAirship, sizeof(g_ninoEvent39GlydesAirship)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Guildmaster, sizeof(g_ninoEvent39Guildmaster)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Johnny, sizeof(g_ninoEvent39Johnny)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39LoopingAnimatedModel, sizeof(g_ninoEvent39LoopingAnimatedModel)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Slot1Spawn, sizeof(g_ninoEvent39Slot1Spawn)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Variant0Birdbot1, sizeof(g_ninoEvent39Variant0Birdbot1)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Variant0Birdbot2, sizeof(g_ninoEvent39Variant0Birdbot2)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Variant1Birdbot, sizeof(g_ninoEvent39Variant1Birdbot)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Variant2Birdbot, sizeof(g_ninoEvent39Variant2Birdbot)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent39Variant3Birdbot, sizeof(g_ninoEvent39Variant3Birdbot)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockActorTypes, sizeof(g_ninoShipDockActorTypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea0Doors, sizeof(g_ninoShipDockArea0Doors)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea0Entities, sizeof(g_ninoShipDockArea0Entities)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea1Entities, sizeof(g_ninoShipDockArea1Entities)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea1NoDoors, sizeof(g_ninoShipDockArea1NoDoors)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea2Entities, sizeof(g_ninoShipDockArea2Entities)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockArea2NoDoors, sizeof(g_ninoShipDockArea2NoDoors)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaCameras, sizeof(g_ninoShipDockAreaCameras)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaDoors, sizeof(g_ninoShipDockAreaDoors)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaDrawSettings, sizeof(g_ninoShipDockAreaDrawSettings)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaEntities, sizeof(g_ninoShipDockAreaEntities)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaFogLevels, sizeof(g_ninoShipDockAreaFogLevels)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreas0To2Sky, sizeof(g_ninoShipDockAreas0To2Sky)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreas0To2SpawnTriggers, sizeof(g_ninoShipDockAreas0To2SpawnTriggers)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockBackdrops, sizeof(g_ninoShipDockBackdrops)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockBackgroundLayers, sizeof(g_ninoShipDockBackgroundLayers)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockBirdbotSubtypes, sizeof(g_ninoShipDockBirdbotSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockEntityGroup, sizeof(g_ninoShipDockEntityGroup)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockEventScenes, sizeof(g_ninoShipDockEventScenes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockFlutterSubtypes, sizeof(g_ninoShipDockFlutterSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockFlyingShipDockPropsSubtypes, sizeof(g_ninoShipDockFlyingShipDockPropsSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGlydeSubtypes, sizeof(g_ninoShipDockGlydeSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGlydesAirshipSubtypes, sizeof(g_ninoShipDockGlydesAirshipSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGroup0Spots, sizeof(g_ninoShipDockGroup0Spots)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGroup1Spots, sizeof(g_ninoShipDockGroup1Spots)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGroupSpots, sizeof(g_ninoShipDockGroupSpots)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGroups, sizeof(g_ninoShipDockGroups)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGuildmasterSubtypes, sizeof(g_ninoShipDockGuildmasterSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockGunTurretSubtypes, sizeof(g_ninoShipDockGunTurretSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockJohnnySubtypes, sizeof(g_ninoShipDockJohnnySubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockLoopingAnimatedModelSubtypes, sizeof(g_ninoShipDockLoopingAnimatedModelSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockMapTileTextures, sizeof(g_ninoShipDockMapTileTextures)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelType1ESubtypes, sizeof(g_ninoShipDockModelType1ESubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelType21Subtypes, sizeof(g_ninoShipDockModelType21Subtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelType26Subtypes, sizeof(g_ninoShipDockModelType26Subtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelType2DSubtypes, sizeof(g_ninoShipDockModelType2DSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelType2FSubtypes, sizeof(g_ninoShipDockModelType2FSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockModelTypes, sizeof(g_ninoShipDockModelTypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockObjectTypes, sizeof(g_ninoShipDockObjectTypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRisingSmokeSubtypes, sizeof(g_ninoShipDockRisingSmokeSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockRollSubtypes, sizeof(g_ninoShipDockRollSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSmallTypes, sizeof(g_ninoShipDockSmallTypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSpawnGroup0, sizeof(g_ninoShipDockSpawnGroup0)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSpawnGroups, sizeof(g_ninoShipDockSpawnGroups)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSpawnTriggers, sizeof(g_ninoShipDockSpawnTriggers)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSpawnerStates, sizeof(g_ninoShipDockSpawnerStates)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockSpawnerVariants, sizeof(g_ninoShipDockSpawnerVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockTownspersonFixedMessageNpcSubtypes, sizeof(g_ninoShipDockTownspersonFixedMessageNpcSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockTownspersonSubtypes, sizeof(g_ninoShipDockTownspersonSubtypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockUnitTypes, sizeof(g_ninoShipDockUnitTypes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockUnusedBirdbotBytes, sizeof(g_ninoShipDockUnusedBirdbotBytes)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockVoiceClips, sizeof(g_ninoShipDockVoiceClips)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockVoiceClipsHigh, sizeof(g_ninoShipDockVoiceClipsHigh)},
    {"DAT/ST1703T.BIN", (void *)&g_stageAreaEvents, sizeof(g_stageAreaEvents)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropsStates, sizeof(g_flyingShipDockPropsStates)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropsUnusedModels, sizeof(g_flyingShipDockPropsUnusedModels)},
    {"DAT/ST1704T.BIN", (void *)&g_loopingAnimatedModelCollisionShape, sizeof(g_loopingAnimatedModelCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiGunCollisionTables, sizeof(g_muttiGunCollisionTables)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Birdbots, sizeof(g_ninoEvent39Birdbots)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39BlinkingBirdbot, sizeof(g_ninoEvent39BlinkingBirdbot)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Entities, sizeof(g_ninoEvent39Entities)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39GlydeStanding, sizeof(g_ninoEvent39GlydeStanding)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39GlydeTalking, sizeof(g_ninoEvent39GlydeTalking)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39GlydesAirship, sizeof(g_ninoEvent39GlydesAirship)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Guildmaster, sizeof(g_ninoEvent39Guildmaster)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Johnny, sizeof(g_ninoEvent39Johnny)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39LoopingAnimatedModel, sizeof(g_ninoEvent39LoopingAnimatedModel)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Slot1Spawn, sizeof(g_ninoEvent39Slot1Spawn)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Variant0Birdbot1, sizeof(g_ninoEvent39Variant0Birdbot1)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Variant0Birdbot2, sizeof(g_ninoEvent39Variant0Birdbot2)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Variant1Birdbot, sizeof(g_ninoEvent39Variant1Birdbot)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Variant2Birdbot, sizeof(g_ninoEvent39Variant2Birdbot)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent39Variant3Birdbot, sizeof(g_ninoEvent39Variant3Birdbot)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockActorTypes, sizeof(g_ninoShipDockActorTypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea0Doors, sizeof(g_ninoShipDockArea0Doors)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea0Entities, sizeof(g_ninoShipDockArea0Entities)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea1Entities, sizeof(g_ninoShipDockArea1Entities)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea1NoDoors, sizeof(g_ninoShipDockArea1NoDoors)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea2Entities, sizeof(g_ninoShipDockArea2Entities)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockArea2NoDoors, sizeof(g_ninoShipDockArea2NoDoors)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaCameras, sizeof(g_ninoShipDockAreaCameras)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaDoors, sizeof(g_ninoShipDockAreaDoors)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaDrawSettings, sizeof(g_ninoShipDockAreaDrawSettings)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaEntities, sizeof(g_ninoShipDockAreaEntities)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaFogLevels, sizeof(g_ninoShipDockAreaFogLevels)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreas0To2Sky, sizeof(g_ninoShipDockAreas0To2Sky)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreas0To2SpawnTriggers, sizeof(g_ninoShipDockAreas0To2SpawnTriggers)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockBackdrops, sizeof(g_ninoShipDockBackdrops)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockBackgroundLayers, sizeof(g_ninoShipDockBackgroundLayers)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockBirdbotSubtypes, sizeof(g_ninoShipDockBirdbotSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockEntityGroup, sizeof(g_ninoShipDockEntityGroup)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockEventScenes, sizeof(g_ninoShipDockEventScenes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockFlutterSubtypes, sizeof(g_ninoShipDockFlutterSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockFlyingShipDockPropsSubtypes, sizeof(g_ninoShipDockFlyingShipDockPropsSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGlydeSubtypes, sizeof(g_ninoShipDockGlydeSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGlydesAirshipSubtypes, sizeof(g_ninoShipDockGlydesAirshipSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGroup0Spots, sizeof(g_ninoShipDockGroup0Spots)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGroup1Spots, sizeof(g_ninoShipDockGroup1Spots)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGroupSpots, sizeof(g_ninoShipDockGroupSpots)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGroups, sizeof(g_ninoShipDockGroups)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGuildmasterSubtypes, sizeof(g_ninoShipDockGuildmasterSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockGunTurretSubtypes, sizeof(g_ninoShipDockGunTurretSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockJohnnySubtypes, sizeof(g_ninoShipDockJohnnySubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockLoopingAnimatedModelSubtypes, sizeof(g_ninoShipDockLoopingAnimatedModelSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockMapTileTextures, sizeof(g_ninoShipDockMapTileTextures)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelType1ESubtypes, sizeof(g_ninoShipDockModelType1ESubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelType21Subtypes, sizeof(g_ninoShipDockModelType21Subtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelType26Subtypes, sizeof(g_ninoShipDockModelType26Subtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelType2DSubtypes, sizeof(g_ninoShipDockModelType2DSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelType2FSubtypes, sizeof(g_ninoShipDockModelType2FSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockModelTypes, sizeof(g_ninoShipDockModelTypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockObjectTypes, sizeof(g_ninoShipDockObjectTypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRisingSmokeSubtypes, sizeof(g_ninoShipDockRisingSmokeSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockRollSubtypes, sizeof(g_ninoShipDockRollSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSmallTypes, sizeof(g_ninoShipDockSmallTypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSpawnGroup0, sizeof(g_ninoShipDockSpawnGroup0)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSpawnGroups, sizeof(g_ninoShipDockSpawnGroups)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSpawnTriggers, sizeof(g_ninoShipDockSpawnTriggers)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSpawnerStates, sizeof(g_ninoShipDockSpawnerStates)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockSpawnerVariants, sizeof(g_ninoShipDockSpawnerVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockTownspersonFixedMessageNpcSubtypes, sizeof(g_ninoShipDockTownspersonFixedMessageNpcSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockTownspersonSubtypes, sizeof(g_ninoShipDockTownspersonSubtypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockUnitTypes, sizeof(g_ninoShipDockUnitTypes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockUnusedBirdbotBytes, sizeof(g_ninoShipDockUnusedBirdbotBytes)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockVoiceClips, sizeof(g_ninoShipDockVoiceClips)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockVoiceClipsHigh, sizeof(g_ninoShipDockVoiceClipsHigh)},
    {"DAT/ST1704T.BIN", (void *)&g_stageAreaEvents, sizeof(g_stageAreaEvents)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropsStates, sizeof(g_flyingShipDockPropsStates)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropsUnusedModels, sizeof(g_flyingShipDockPropsUnusedModels)},
    {"DAT/ST1706T.BIN", (void *)&g_loopingAnimatedModelCollisionShape, sizeof(g_loopingAnimatedModelCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiGunCollisionTables, sizeof(g_muttiGunCollisionTables)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Birdbots, sizeof(g_ninoEvent39Birdbots)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39BlinkingBirdbot, sizeof(g_ninoEvent39BlinkingBirdbot)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Entities, sizeof(g_ninoEvent39Entities)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39GlydeStanding, sizeof(g_ninoEvent39GlydeStanding)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39GlydeTalking, sizeof(g_ninoEvent39GlydeTalking)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39GlydesAirship, sizeof(g_ninoEvent39GlydesAirship)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Guildmaster, sizeof(g_ninoEvent39Guildmaster)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Johnny, sizeof(g_ninoEvent39Johnny)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39LoopingAnimatedModel, sizeof(g_ninoEvent39LoopingAnimatedModel)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Slot1Spawn, sizeof(g_ninoEvent39Slot1Spawn)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Variant0Birdbot1, sizeof(g_ninoEvent39Variant0Birdbot1)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Variant0Birdbot2, sizeof(g_ninoEvent39Variant0Birdbot2)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Variant1Birdbot, sizeof(g_ninoEvent39Variant1Birdbot)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Variant2Birdbot, sizeof(g_ninoEvent39Variant2Birdbot)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent39Variant3Birdbot, sizeof(g_ninoEvent39Variant3Birdbot)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockActorTypes, sizeof(g_ninoShipDockActorTypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea0Doors, sizeof(g_ninoShipDockArea0Doors)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea0Entities, sizeof(g_ninoShipDockArea0Entities)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea1Entities, sizeof(g_ninoShipDockArea1Entities)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea1NoDoors, sizeof(g_ninoShipDockArea1NoDoors)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea2Entities, sizeof(g_ninoShipDockArea2Entities)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockArea2NoDoors, sizeof(g_ninoShipDockArea2NoDoors)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaCameras, sizeof(g_ninoShipDockAreaCameras)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaDoors, sizeof(g_ninoShipDockAreaDoors)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaDrawSettings, sizeof(g_ninoShipDockAreaDrawSettings)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaEntities, sizeof(g_ninoShipDockAreaEntities)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaFogLevels, sizeof(g_ninoShipDockAreaFogLevels)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreas0To2Sky, sizeof(g_ninoShipDockAreas0To2Sky)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreas0To2SpawnTriggers, sizeof(g_ninoShipDockAreas0To2SpawnTriggers)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockBackdrops, sizeof(g_ninoShipDockBackdrops)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockBackgroundLayers, sizeof(g_ninoShipDockBackgroundLayers)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockBirdbotSubtypes, sizeof(g_ninoShipDockBirdbotSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockEntityGroup, sizeof(g_ninoShipDockEntityGroup)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockEventScenes, sizeof(g_ninoShipDockEventScenes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockFlutterSubtypes, sizeof(g_ninoShipDockFlutterSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockFlyingShipDockPropsSubtypes, sizeof(g_ninoShipDockFlyingShipDockPropsSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGlydeSubtypes, sizeof(g_ninoShipDockGlydeSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGlydesAirshipSubtypes, sizeof(g_ninoShipDockGlydesAirshipSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGroup0Spots, sizeof(g_ninoShipDockGroup0Spots)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGroup1Spots, sizeof(g_ninoShipDockGroup1Spots)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGroupSpots, sizeof(g_ninoShipDockGroupSpots)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGroups, sizeof(g_ninoShipDockGroups)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGuildmasterSubtypes, sizeof(g_ninoShipDockGuildmasterSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockGunTurretSubtypes, sizeof(g_ninoShipDockGunTurretSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockJohnnySubtypes, sizeof(g_ninoShipDockJohnnySubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockLoopingAnimatedModelSubtypes, sizeof(g_ninoShipDockLoopingAnimatedModelSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockMapTileTextures, sizeof(g_ninoShipDockMapTileTextures)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelType1ESubtypes, sizeof(g_ninoShipDockModelType1ESubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelType21Subtypes, sizeof(g_ninoShipDockModelType21Subtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelType26Subtypes, sizeof(g_ninoShipDockModelType26Subtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelType2DSubtypes, sizeof(g_ninoShipDockModelType2DSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelType2FSubtypes, sizeof(g_ninoShipDockModelType2FSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockModelTypes, sizeof(g_ninoShipDockModelTypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockObjectTypes, sizeof(g_ninoShipDockObjectTypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRisingSmokeSubtypes, sizeof(g_ninoShipDockRisingSmokeSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockRollSubtypes, sizeof(g_ninoShipDockRollSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSmallTypes, sizeof(g_ninoShipDockSmallTypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSpawnGroup0, sizeof(g_ninoShipDockSpawnGroup0)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSpawnGroups, sizeof(g_ninoShipDockSpawnGroups)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSpawnTriggers, sizeof(g_ninoShipDockSpawnTriggers)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSpawnerStates, sizeof(g_ninoShipDockSpawnerStates)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockSpawnerVariants, sizeof(g_ninoShipDockSpawnerVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockTownspersonFixedMessageNpcSubtypes, sizeof(g_ninoShipDockTownspersonFixedMessageNpcSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockTownspersonSubtypes, sizeof(g_ninoShipDockTownspersonSubtypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockUnitTypes, sizeof(g_ninoShipDockUnitTypes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockUnusedBirdbotBytes, sizeof(g_ninoShipDockUnusedBirdbotBytes)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockVoiceClips, sizeof(g_ninoShipDockVoiceClips)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockVoiceClipsHigh, sizeof(g_ninoShipDockVoiceClipsHigh)},
    {"DAT/ST1706T.BIN", (void *)&g_stageAreaEvents, sizeof(g_stageAreaEvents)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropsStates, sizeof(g_flyingShipDockPropsStates)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropsUnusedModels, sizeof(g_flyingShipDockPropsUnusedModels)},
    {"DAT/ST17T.BIN", (void *)&g_loopingAnimatedModelCollisionShape, sizeof(g_loopingAnimatedModelCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_muttiGunCollisionTables, sizeof(g_muttiGunCollisionTables)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Birdbots, sizeof(g_ninoEvent39Birdbots)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39BlinkingBirdbot, sizeof(g_ninoEvent39BlinkingBirdbot)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Entities, sizeof(g_ninoEvent39Entities)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39GlydeStanding, sizeof(g_ninoEvent39GlydeStanding)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39GlydeTalking, sizeof(g_ninoEvent39GlydeTalking)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39GlydesAirship, sizeof(g_ninoEvent39GlydesAirship)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Guildmaster, sizeof(g_ninoEvent39Guildmaster)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Johnny, sizeof(g_ninoEvent39Johnny)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39LoopingAnimatedModel, sizeof(g_ninoEvent39LoopingAnimatedModel)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Slot1Spawn, sizeof(g_ninoEvent39Slot1Spawn)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Variant0Birdbot1, sizeof(g_ninoEvent39Variant0Birdbot1)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Variant0Birdbot2, sizeof(g_ninoEvent39Variant0Birdbot2)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Variant1Birdbot, sizeof(g_ninoEvent39Variant1Birdbot)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Variant2Birdbot, sizeof(g_ninoEvent39Variant2Birdbot)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent39Variant3Birdbot, sizeof(g_ninoEvent39Variant3Birdbot)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockActorTypes, sizeof(g_ninoShipDockActorTypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea0Doors, sizeof(g_ninoShipDockArea0Doors)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea0Entities, sizeof(g_ninoShipDockArea0Entities)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea1Entities, sizeof(g_ninoShipDockArea1Entities)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea1NoDoors, sizeof(g_ninoShipDockArea1NoDoors)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea2Entities, sizeof(g_ninoShipDockArea2Entities)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockArea2NoDoors, sizeof(g_ninoShipDockArea2NoDoors)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaCameras, sizeof(g_ninoShipDockAreaCameras)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaDoors, sizeof(g_ninoShipDockAreaDoors)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaDrawSettings, sizeof(g_ninoShipDockAreaDrawSettings)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaEntities, sizeof(g_ninoShipDockAreaEntities)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaFogLevels, sizeof(g_ninoShipDockAreaFogLevels)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreas0To2Sky, sizeof(g_ninoShipDockAreas0To2Sky)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreas0To2SpawnTriggers, sizeof(g_ninoShipDockAreas0To2SpawnTriggers)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockBackdrops, sizeof(g_ninoShipDockBackdrops)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockBackgroundLayers, sizeof(g_ninoShipDockBackgroundLayers)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockBirdbotSubtypes, sizeof(g_ninoShipDockBirdbotSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockEntityGroup, sizeof(g_ninoShipDockEntityGroup)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockEventScenes, sizeof(g_ninoShipDockEventScenes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockFlutterSubtypes, sizeof(g_ninoShipDockFlutterSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockFlyingShipDockPropsSubtypes, sizeof(g_ninoShipDockFlyingShipDockPropsSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGlydeSubtypes, sizeof(g_ninoShipDockGlydeSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGlydesAirshipSubtypes, sizeof(g_ninoShipDockGlydesAirshipSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGroup0Spots, sizeof(g_ninoShipDockGroup0Spots)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGroup1Spots, sizeof(g_ninoShipDockGroup1Spots)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGroupSpots, sizeof(g_ninoShipDockGroupSpots)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGroups, sizeof(g_ninoShipDockGroups)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGuildmasterSubtypes, sizeof(g_ninoShipDockGuildmasterSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockGunTurretSubtypes, sizeof(g_ninoShipDockGunTurretSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockJohnnySubtypes, sizeof(g_ninoShipDockJohnnySubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockLoopingAnimatedModelSubtypes, sizeof(g_ninoShipDockLoopingAnimatedModelSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockMapTileTextures, sizeof(g_ninoShipDockMapTileTextures)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelType1ESubtypes, sizeof(g_ninoShipDockModelType1ESubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelType21Subtypes, sizeof(g_ninoShipDockModelType21Subtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelType26Subtypes, sizeof(g_ninoShipDockModelType26Subtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelType2DSubtypes, sizeof(g_ninoShipDockModelType2DSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelType2FSubtypes, sizeof(g_ninoShipDockModelType2FSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockModelTypes, sizeof(g_ninoShipDockModelTypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockObjectTypes, sizeof(g_ninoShipDockObjectTypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRisingSmokeSubtypes, sizeof(g_ninoShipDockRisingSmokeSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockRollSubtypes, sizeof(g_ninoShipDockRollSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSmallTypes, sizeof(g_ninoShipDockSmallTypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSpawnGroup0, sizeof(g_ninoShipDockSpawnGroup0)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSpawnGroups, sizeof(g_ninoShipDockSpawnGroups)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSpawnTriggers, sizeof(g_ninoShipDockSpawnTriggers)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSpawnerStates, sizeof(g_ninoShipDockSpawnerStates)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockSpawnerVariants, sizeof(g_ninoShipDockSpawnerVariants)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockTownspersonFixedMessageNpcSubtypes, sizeof(g_ninoShipDockTownspersonFixedMessageNpcSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockTownspersonSubtypes, sizeof(g_ninoShipDockTownspersonSubtypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockUnitTypes, sizeof(g_ninoShipDockUnitTypes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockUnusedBirdbotBytes, sizeof(g_ninoShipDockUnusedBirdbotBytes)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockVoiceClips, sizeof(g_ninoShipDockVoiceClips)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockVoiceClipsHigh, sizeof(g_ninoShipDockVoiceClipsHigh)},
    {"DAT/ST17T.BIN", (void *)&g_stageAreaEvents, sizeof(g_stageAreaEvents)},
    {0},
};
