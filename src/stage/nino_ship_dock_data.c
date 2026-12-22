#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "auto_nav.h"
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

/* 0x800FEC54 */
AutoNavMarker g_ninoShipDockAutoNavExits[32] = {
    { 0x79ED0017, 0, 0 },
    { 0xF6E50119, 528, 304 },
    { 0x8E50119, 448, 0 },
    { 0xE200011B, 0, 0 },
    { 281, 0, 0 },
    { 0xE5000119, -80, -704 },
    { 539, 704, -384 },
    { 77, -384, 680 },
    { 0xE50C011B, -448, 0 },
    { 24, -800, 128 },
    { 25, -512, 880 },
    { 25, -1664, 1824 },
    { 25, 1600, -1424 },
    { 260, -1472, -768 },
    { 25, -2448, 3168 },
    { 536, -512, 128 },
    { 21, 2016, 400 },
    { 22, -2016, -1424 },
    { 23, -624, -2016 },
    { 536, 768, 1928 },
    { 281, -768, 1928 },
    { 25, -768, 1444 },
    { 26, 1472, 272 },
    { 282, -1600, -720 },
    { 27, -1600, 720 },
    { 283, 80, 1472 },
    { 795, -720, -1600 },
    { 1051, 720, -1600 },
    { 53, 0, 0 },
    { 281, -832, -80 },
    { 281, 96, 448 },
    { 281, -224, 448 },
};

/* 0x800FED54 */
uint32_t g_ninoShipDockAutoNavAreas[18] = {
    0x1000104, 0x101001B, 0x102011A, 0x103004D, 0x1040035, 0x305011B, 0x108021B, 0x2090218, 0x10B1015,
    0x10C1016, 0x20D1017, 0x10F1018, 0x5101019, 0x8151119, 0x11D101A, 0x11E131B, 0x11F141B, 0x7B8FFFF,
};

/* 0x801079B0 */
ShipDockPoint g_ninoShipDockTargetSpot[10] = {
    { -2464, 3040 }, { 2176, -2688 }, { 1152, 2560 },  { -1280, 2560 },  { -2048, -768 },
    { -2560, -768 }, { 0, -2560 },    { -2432, 1280 }, { -2432, -2304 }, { -3072, -2304 },
};

/* 0x801079D8 */
ShipDockRoutePoint g_ninoShipDockRoute0[5] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0x40, 0, 0 },
    /* 4 */ { 0, 0, 2, 0 },
};

/* 0x801079EC */
ShipDockRoutePoint g_ninoShipDockRoute1[5] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 1, 0x40, 0, 0 },
    /* 3 */ { 6, 0xC0, 0, 0 },
    /* 4 */ { 6, 0xC0, 2, 0 },
};

/* 0x80107A00 */
ShipDockRoutePoint g_ninoShipDockRoute2[2] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 0, 0, 2, 0 },
};

/* 0x80107A08 */
ShipDockRoutePoint g_ninoShipDockRoute3[2] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 0, 0, 2, 0 },
};

/* 0x80107A10 */
ShipDockRoutePoint g_ninoShipDockRoute4[6] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0x40, 0, 0 },
    /* 4 */ { 8, 0x40, 0, 0 },
    /* 5 */ { 9, 0, 1, 0 },
};

/* 0x80107A28 */
ShipDockRoutePoint g_ninoShipDockRoute6[3] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 8, 0x40, 0, 0 },
    /* 2 */ { 9, 0, 1, 0 },
};

/* 0x80107A34 */
ShipDockRoutePoint g_ninoShipDockRoute7[3] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 8, 0x40, 0, 0 },
    /* 2 */ { 9, 0, 1, 0 },
};

/* 0x80107A40 */
ShipDockRoutePoint g_ninoShipDockRoute8[4] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 3, 0xC0, 0, 0 },
    /* 3 */ { 0, 0, 1, 0 },
};

/* 0x80107A50 */
ShipDockRoutePoint g_ninoShipDockRoute9[4] = {
    /* 0 */ { 1, 0xC0, 0, 0 },
    /* 1 */ { 2, 0x40, 0, 0 },
    /* 2 */ { 1, 0x40, 0, 0 },
    /* 3 */ { 6, 0xC0, 1, 0 },
};

/* 0x80107A60 */
ShipDockRoutePoint g_ninoShipDockRoute10[2] = {
    /* 0 */ { 5, 0xC0, 0, 0 },
    /* 1 */ { 0, 0, 1, 0 },
};

/* 0x80107A68 */
ShipDockRoutePoint g_ninoShipDockRoute11[2] = {
    /* 0 */ { 7, 0xC0, 0, 0xD0 },
    /* 1 */ { 0, 0, 1, 0 },
};

/* 0x80107A70 */
ShipDockRoutePoint *g_ninoShipDockRoutes[16] = {
    g_ninoShipDockRoute0, g_ninoShipDockRoute1, g_ninoShipDockRoute2,  g_ninoShipDockRoute3,
    g_ninoShipDockRoute4, g_ninoShipDockRoute1, g_ninoShipDockRoute6,  g_ninoShipDockRoute7,
    g_ninoShipDockRoute8, g_ninoShipDockRoute9, g_ninoShipDockRoute10, g_ninoShipDockRoute11,
    g_ninoShipDockRoute4, g_ninoShipDockRoute1, g_ninoShipDockRoute6,  g_ninoShipDockRoute7,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ship_dock_data[] = {
    {"DAT/ST1703T.BIN", &g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST1704T.BIN", &g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST1706T.BIN", &g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {"DAT/ST17T.BIN", &g_ninoShipDockAreaSignals, sizeof(g_ninoShipDockAreaSignals)},
    {0},
};
