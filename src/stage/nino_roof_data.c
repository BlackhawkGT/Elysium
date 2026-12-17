#include "area_camera.h"
#include "area_door.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "entity_spawn.h"
#include "event_scene_10.h"
#include "glyde_missile_nino_roof_states.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "nino_roof_spawners.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_data.h"
#include "stage_spawner_dispatch.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateRippleWeaponEffect(Unit *self);
void UpdateExplosionFlash(Unit *self);
void UpdateStarburstFlash_NinoRoof(Unit *self);
void RunEventScene10(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void UpdateTownsperson_NinoHangar(Actor *self);
void UpdateRoll_NinoRoofScene(Actor *self);
void UpdateBirdbot_Variant0(Actor *self);
void UpdateBirdbot_NinoRoof_Variant1(Actor *self);
void UpdateBirdbot_NinoRoofScene_Variant2(Actor *self);
void UpdateBirdbot_NinoRoofScene_Variant3(Actor *self);
void UpdateBirdbot_Stage1802_NinoRoofScene_Variant3(Actor *self);
void UpdateParabolaGun_Variant1(Actor *self);
void UpdateRoll_NinoRoof(Actor *self);
void UpdateGlyde_NinoRoof(Actor *self);
void UpdateNinoHangarProps(Model *self);
void UpdateRisingSmoke(Model *self);
void UpdateGlydeDrache_NinoRoof(Model *self);
void UpdateGlydeDracheAce(Model *self);
void UpdateGlydeDrache_NinoRoof_Variant2(Model *self);
void UpdateGlydeBomb(Model *self);
void UpdateNinoProtectedStructure(Model *self);
void UpdateNinoRoofFloorGrate(Model *self);
void UpdateGlydeMissileLauncher(Model *self);
void UpdateStraightBullet(SceneObject *self);
void NinoRoof_UpdateColorBurstUnit(void *state);
void NinoRoof_UpdateColorBurstUnit2(void *state);
void UpdateAttachedFlame(Unit *self);
void UpdateCandleFlame_Yosyonke(Unit *self);
void UpdateSunLensFlare(SmallEntity *self);
void UpdateNinoRoofSpawner(SmallEntity *self);
void UpdateGunTurretDamageSmoke(SmallEntity *self);
void RunEventScene9(EventScene *scene);

/* 0x800FE7FC in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofTownspersonSubtypes[] = {
    UpdateTownsperson_NinoHangar,
};

/* 0x800FE800 in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofRollSceneSubtypes[] = {
    UpdateRoll_NinoRoofScene,
};

/* 0x800FE804 in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofBirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_NinoRoof_Variant1,
    UpdateBirdbot_NinoRoofScene_Variant2,
    UpdateBirdbot_NinoRoofScene_Variant3,
};

ActorFunc g_stage1802NinoRoofBirdbotSubtypes[] = {
    UpdateBirdbot_Variant0,
    UpdateBirdbot_NinoRoof_Variant1,
    UpdateBirdbot_NinoRoofScene_Variant2,
    UpdateBirdbot_Stage1802_NinoRoofScene_Variant3,
};

/* 0x800FE820 in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofRollSubtypes[] = {
    UpdateRoll_NinoRoof,
};

/* 0x800FE824 in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofGlydeSubtypes[] = {
    UpdateGlyde_NinoRoof,
};

/* 0x800FE9D4 in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofHangarPropsSubtypes[] = {
    UpdateNinoHangarProps,
};

/* 0x800FE9DC in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType1BSubtypes[] = {
    UpdateGlydeDrache_NinoRoof,
    UpdateGlydeDracheAce,
    UpdateGlydeDrache_NinoRoof_Variant2,
};

/* 0x800FE9E8 in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType22Subtypes[] = {
    UpdateGlydeBomb,
};

/* 0x800FE9EC in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType24Subtypes[] = {
    UpdateGlydeMissile_NinoRoof,
};

/* 0x800FE9F4 in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType2DSubtypes[] = {
    UpdateNinoProtectedStructure,
    UpdateNinoRoofFloorGrate,
};

/* 0x800FE9FC in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType38Subtypes[] = {
    UpdateGlydeMissileLauncher,
};

/* 0x800FEA00 in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType3DSubtypes[] = {
    UpdateNinoRoofFloorGrate,
};

/* 0x800FEAFC in DAT/ST1802T.BIN */
SceneObjectFunc g_ninoRoofObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateStraightBullet,
};

/* 0x800FEB24 in DAT/ST1802T.BIN */
UnitFunc g_ninoRoofUnitTypes[] = {
    0, 0, 0, 0, 0, UpdateStarburstFlash_NinoRoof, 0, UpdateExplosionFlash, 0, 0, 0, 0, 0, 0, 0, 0, UpdateAttachedFlame,
    0, 0, 0, 0, 0, UpdateRippleWeaponEffect,
};

/* 0x800FEB80 in DAT/ST1802T.BIN */
SmallEntityFunc g_ninoRoofSmallTypes[] = {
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
    UpdateNinoRoofSpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateGunTurretDamageSmoke,
};

/* 0x800FEFEC in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoRoofEventScenes[] = {
    0, 0, RunDoorScene2, 0, 0, 0, 0, 0, 0, RunEventScene9, RunEventScene10,
};

void UpdateParabolaGun(Actor *self);
void UpdateDamagedShipSmoke(Model *self);
void RespawnGlydeDracheFromStageFlags(SmallEntity *spawner);
void NinoRoofSpawner_Variant1(SmallEntity *self);
void CountUpSixDigitCounter(SmallEntity *counter);

/* 0x800FE818 in DAT/ST1802T.BIN */
ActorFunc g_ninoRoofParabolaGunSubtypes[] = {
    UpdateParabolaGun,
    UpdateParabolaGun_Variant1,
};

/* 0x800FE9F0 in DAT/ST1802T.BIN */
ModelFunc g_ninoRoofModelType26Subtypes[] = {
    UpdateDamagedShipSmoke,
};

/* 0x80107D88 in DAT/ST1802T.BIN */
SmallEntityFunc g_ninoRoofSpawnerVariants[] = {
    RespawnGlydeDracheFromStageFlags,
    NinoRoofSpawner_Variant1,
    RespawnGlydeDracheAtRotatingSpots,
    CountUpSixDigitCounter,
};

void SetupNinoRoofSpawns(SmallEntity *spawner);
void NinoRoofSpawner_RunVariant(SmallEntity *self);

/* 0x80107D7C in DAT/ST1802T.BIN */
SmallEntityFunc g_ninoRoofSpawnerStates[] = {
    SetupNinoRoofSpawns,
    NinoRoofSpawner_RunVariant,
};

/* 0x800FEF1C in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
SpawnTrigger g_ninoRoofAreas0To5SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FEF2C in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
SpawnTrigger *g_ninoRoofSpawnTriggers[6] = {
    g_ninoRoofAreas0To5SpawnTriggers, g_ninoRoofAreas0To5SpawnTriggers, g_ninoRoofAreas0To5SpawnTriggers,
    g_ninoRoofAreas0To5SpawnTriggers, g_ninoRoofAreas0To5SpawnTriggers, g_ninoRoofAreas0To5SpawnTriggers,
};

extern BackgroundLayerSettings *g_stageLayerList[];
extern BackgroundLayerSettings *g_motherZoneFStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsBStageLayerList[];
extern BackgroundLayerSettings *g_calbaniaPlainsAStageLayerList[];

/* 0x800FEBF4 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
BackgroundLayerSettings **g_ninoRoofBackgroundLayers[6] = {
    g_stageLayerList, g_stageLayerList, 0, g_stageLayerList, g_stageLayerList, g_stageLayerList,
};

void UpdateGlydesAirship_NinoRoof(Actor *self);

/* 0x800FE814 */
ActorFunc g_ninoRoofGlydesAirshipSubtypes[] = {
    UpdateGlydesAirship_NinoRoof,
};

/* 0x800FE828 */
ActorFunc *g_ninoRoofActorTypes[] = {
    g_ninoRoofTownspersonSubtypes,
    0,
    g_ninoRoofRollSceneSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofBirdbotSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofGlydesAirshipSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofParabolaGunSubtypes,
    0,
    g_ninoRoofRollSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofGlydeSubtypes,
};

ActorFunc *g_stage1802NinoRoofActorTypes[] = {
    g_ninoRoofTownspersonSubtypes,
    0,
    g_ninoRoofRollSceneSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage1802NinoRoofBirdbotSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofGlydesAirshipSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofParabolaGunSubtypes,
    0,
    g_ninoRoofRollSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofGlydeSubtypes,
};

void UpdateRisingSmoke(Model *self);

/* 0x800FE9D8 */
ModelFunc g_ninoRoofRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

extern ModelFunc g_ninoRoofEmptyModelSubtypes[];

/* 0x800FEA04 */
ModelFunc *g_ninoRoofModelTypes[] = {
    g_ninoRoofEmptyModelSubtypes,
    g_ninoRoofHangarPropsSubtypes,
    0,
    g_ninoRoofRisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofModelType1BSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofModelType22Subtypes,
    0,
    g_ninoRoofModelType24Subtypes,
    0,
    g_ninoRoofModelType26Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofModelType2DSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRoofModelType38Subtypes,
    0,
    0,
    0,
    0,
    g_ninoRoofModelType3DSubtypes,
};

extern uint32_t g_ninoRoofSky[];

/* 0x800FED90 */
uint32_t *g_ninoRoofBackdrops[] = {
    g_ninoRoofSky, g_ninoRoofSky, 0, g_ninoRoofSky, g_ninoRoofSky, g_ninoRoofSky,
};

extern EntitySpawn g_ninoRoofArea0StartEntities[];
extern EntitySpawn g_ninoRoofArea1StartEntities[];
extern EntitySpawn g_ninoRoofArea2Entities[];
extern EntitySpawn g_ninoRoofArea3Entities[];
extern EntitySpawn g_ninoRoofArea4Entities[];
extern EntitySpawn g_ninoRoofArea5Entities[];

/* 0x800FEEE8 */
EntitySpawn *g_ninoRoofAreaEntities[] = {
    g_ninoRoofArea0StartEntities, g_ninoRoofArea1StartEntities, g_ninoRoofArea2Entities,
    g_ninoRoofArea3Entities,      g_ninoRoofArea4Entities,      g_ninoRoofArea5Entities,
};

extern AreaDoor g_ninoRoofArea0Doors[];
extern AreaDoor g_ninoRoofNoDoors[];
extern AreaDoor g_ninoRoofArea2Doors[];

/* 0x800FEFD4 */
AreaDoor *g_ninoRoofAreaDoors[] = {
    g_ninoRoofArea0Doors, g_ninoRoofNoDoors, g_ninoRoofArea2Doors,
    g_ninoRoofNoDoors,    g_ninoRoofNoDoors, g_ninoRoofNoDoors,
};

/* clang-format off */
/* 0x800FEF00 */
GroupSpawn g_ninoRoofSpawnGroup0[1] = {
    { LIST_END }
};
/* clang-format on */

/* 0x800FEF18 */
GroupSpawn *g_ninoRoofSpawnGroups[] = {
    g_ninoRoofSpawnGroup0,
};

/* 0x800FCF3C in DAT/ST15T.BIN */
AutoNavMarker g_ninoIslandAutoNavExits[32] = {
    { 0x79ED0017, 0, 0 },    { 0xF6E50119, 528, 304 },  { 0x8E50119, 448, 0 },  { 0xE200011B, 0, 0 },
    { 0x119, 0, 0 },         { 0xE5000119, -80, -704 }, { 0x21B, 704, -384 },   { 0x4D, -384, 680 },
    { 0xE50C011B, -448, 0 }, { 0x18, -800, 128 },       { 0x19, -512, 880 },    { 0x19, -1664, 1824 },
    { 0x19, 1600, -1424 },   { 0x104, -1472, -768 },    { 0x19, -2448, 3168 },  { 0x218, -512, 128 },
    { 0x15, 2016, 400 },     { 0x16, -2016, -1424 },    { 0x17, -624, -2016 },  { 0x218, 768, 1928 },
    { 0x119, -768, 1928 },   { 0x19, -768, 1444 },      { 0x1A, 1472, 272 },    { 0x11A, -1600, -720 },
    { 0x1B, -1600, 720 },    { 0x11B, 80, 1472 },       { 0x31B, -720, -1600 }, { 0x41B, 720, -1600 },
    { 0x35, 0, 0 },          { 0x119, -832, -80 },      { 0x119, 96, 448 },     { 0x119, -224, 448 },
};

/* 0x800FD03C in DAT/ST15T.BIN */
uint32_t g_ninoIslandAutoNavAreas[18] = {
    0x1000104, 0x101001B, 0x102011A, 0x103004D, 0x1040035, 0x305011B, 0x108021B, 0x2090218, 0x10B1015,
    0x10C1016, 0x20D1017, 0x10F1018, 0x5101019, 0x8151119, 0x11D101A, 0x11E131B, 0x11F141B, 0x7B8FFFF,
};

/* 0x800FF018 */
AreaCamera g_ninoRoofAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FF060 */
MapTileTextures g_ninoRoofMapTileTextures = {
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

/* 0x800FF160 */
uint32_t g_ninoRoofAreaFogLevels[6][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800FF460 */
MapRenderSettings g_ninoRoofAreaDrawSettings[6] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 10,  0, { 2816, 1408, 704 }, 1, { 3584, 1792, 896 }, 0, 1536, 16, 16, 2304, 2304, 2560, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 10,  0, { 2816, 1408, 704 }, 1, { 3584, 1792, 896 }, 0, 1536, 16, 16, 2304, 2304, 2560, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107,  4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0,    1,  0,  0, 2304, 2304, 2560, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 10,  0, { 2816, 1408, 704 }, 1, { 3584, 1792, 896 }, 0, 1536, 16, 16, 2304, 2304, 2560, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107,  4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0,    1,  0,  0, 2304, 2304, 2560, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107,  4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0,    1,  0,  0, 2304, 2304, 2560, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800FF538 */
MainDiscSegment g_ninoRoofVoiceClips[19] = {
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
/* 0x800FF538 */
MainDiscSegment g_ninoRoofVoiceClips[19] = {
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
/* 0x800FF5D0 */
MainDiscSegment g_ninoRoofVoiceClipsHigh[49] = {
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
/* 0x800FF5D0 */
MainDiscSegment g_ninoRoofVoiceClipsHigh[49] = {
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

/* 0x800FF80C */
EntitySpawn g_ninoRoofArea0Entities[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x2D, 0, 3, 0, { 0, 0, 0, 0 }, 0, -2656, 0, 0 },
};

/* 0x80107D1C */
SpawnSpot g_ninoRoofActorSpots[4] = {
    { 0, -2561, -2048, 2048 },
    { 0, -2561, -2560, 2048 },
    { 0, -2561, 2304, 0 },
    { 0, -2561, 2816, 0 },
};

/* 0x80107D3C */
SpawnSpot g_ninoRoofGlydeDracheSpots[2] = {
    { 0, -1536, -5632, 0 },
    { 0, -1536, 5632, 0 },
};

/* 0x80107D4C */
SpawnSpot g_ninoRoofUnusedGlydeDracheSpots[2] = {
    { -5632, -1536, 0, 0 },
    { 5632, -1536, 0, 0 },
};

/* 0x80107D5C */
GlydeDracheSpawnSpot g_glydeDracheRotatingSpots[4] = {
    { 7936, -4608, -7936, 1536 },
    { -7936, -4608, -7936, 2560 },
    { 7936, -4608, 7936, 512 },
    { -7936, -4608, 7936, 3584 },
};

/* 0x80107D84 */
uint8_t g_ninoRoofGlydeDracheVariants[4] = {
    2,
    1,
    0,
    0,
};

/* 0x80107D98 */
int16_t g_ninoRoofCounterSteps[4] = {
    476,
    10,
    0,
    0,
};

#if MML2_REGION_JP
/* 0x80107DA0 - each label is a screen rectangle (x0, y0, x1, y1), then its texture rectangle (u0, v0, u1, v1) */
uint16_t g_ninoRoofCounterLabelQuads[3][8] = {
    { 200, 18, 280, 66, 96, 128, 176, 176 },
    { 232, 45, 236, 49, 176, 128, 180, 132 },
    { 252, 34, 264, 50, 80, 128, 92, 144 },
};
#else
/* 0x80107DA0 - each label is a screen rectangle (x0, y0, x1, y1), then its texture rectangle (u0, v0, u1, v1) */
uint16_t g_ninoRoofCounterLabelQuads[3][8] = {
    { 198, 18, 278, 66, 96, 128, 176, 176 },
    { 232, 45, 236, 49, 176, 128, 180, 132 },
    { 252, 34, 264, 50, 80, 128, 92, 144 },
};
#endif

/* 0x80107DD0 */
uint16_t g_ninoRoofCounterDigitXs[4] = {
    216,
    224,
    236,
    244,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_roof_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST15T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST16T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST16T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheRotatingSpots, sizeof(g_glydeDracheRotatingSpots)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofActorSpots, sizeof(g_ninoRoofActorSpots)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea0Entities, sizeof(g_ninoRoofArea0Entities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaCameras, sizeof(g_ninoRoofAreaCameras)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaDoors, sizeof(g_ninoRoofAreaDoors)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaDrawSettings, sizeof(g_ninoRoofAreaDrawSettings)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaEntities, sizeof(g_ninoRoofAreaEntities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaFogLevels, sizeof(g_ninoRoofAreaFogLevels)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreas0To5SpawnTriggers, sizeof(g_ninoRoofAreas0To5SpawnTriggers)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofBackdrops, sizeof(g_ninoRoofBackdrops)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofBackgroundLayers, sizeof(g_ninoRoofBackgroundLayers)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofCounterDigitXs, sizeof(g_ninoRoofCounterDigitXs)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofCounterLabelQuads, sizeof(g_ninoRoofCounterLabelQuads)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofCounterSteps, sizeof(g_ninoRoofCounterSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofEventScenes, sizeof(g_ninoRoofEventScenes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofGlydeDracheSpots, sizeof(g_ninoRoofGlydeDracheSpots)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofGlydeDracheVariants, sizeof(g_ninoRoofGlydeDracheVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofGlydeSubtypes, sizeof(g_ninoRoofGlydeSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofGlydesAirshipSubtypes, sizeof(g_ninoRoofGlydesAirshipSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofHangarPropsSubtypes, sizeof(g_ninoRoofHangarPropsSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofMapTileTextures, sizeof(g_ninoRoofMapTileTextures)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType1BSubtypes, sizeof(g_ninoRoofModelType1BSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType22Subtypes, sizeof(g_ninoRoofModelType22Subtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType24Subtypes, sizeof(g_ninoRoofModelType24Subtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType26Subtypes, sizeof(g_ninoRoofModelType26Subtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType2DSubtypes, sizeof(g_ninoRoofModelType2DSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType38Subtypes, sizeof(g_ninoRoofModelType38Subtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelType3DSubtypes, sizeof(g_ninoRoofModelType3DSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofModelTypes, sizeof(g_ninoRoofModelTypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofObjectTypes, sizeof(g_ninoRoofObjectTypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofParabolaGunSubtypes, sizeof(g_ninoRoofParabolaGunSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofRisingSmokeSubtypes, sizeof(g_ninoRoofRisingSmokeSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofRollSceneSubtypes, sizeof(g_ninoRoofRollSceneSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofRollSubtypes, sizeof(g_ninoRoofRollSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSmallTypes, sizeof(g_ninoRoofSmallTypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSpawnGroup0, sizeof(g_ninoRoofSpawnGroup0)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSpawnGroups, sizeof(g_ninoRoofSpawnGroups)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSpawnTriggers, sizeof(g_ninoRoofSpawnTriggers)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSpawnerStates, sizeof(g_ninoRoofSpawnerStates)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSpawnerVariants, sizeof(g_ninoRoofSpawnerVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofTownspersonSubtypes, sizeof(g_ninoRoofTownspersonSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofUnitTypes, sizeof(g_ninoRoofUnitTypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofUnusedGlydeDracheSpots, sizeof(g_ninoRoofUnusedGlydeDracheSpots)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofVoiceClips, sizeof(g_ninoRoofVoiceClips)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofVoiceClipsHigh, sizeof(g_ninoRoofVoiceClipsHigh)},
    {"DAT/ST1802T.BIN", (void *)&g_stage1802NinoRoofActorTypes, sizeof(g_stage1802NinoRoofActorTypes)},
    {"DAT/ST1802T.BIN", (void *)&g_stage1802NinoRoofBirdbotSubtypes, sizeof(g_stage1802NinoRoofBirdbotSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheRotatingSpots, sizeof(g_glydeDracheRotatingSpots)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofActorSpots, sizeof(g_ninoRoofActorSpots)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofActorTypes, sizeof(g_ninoRoofActorTypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea0Entities, sizeof(g_ninoRoofArea0Entities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaCameras, sizeof(g_ninoRoofAreaCameras)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaDoors, sizeof(g_ninoRoofAreaDoors)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaDrawSettings, sizeof(g_ninoRoofAreaDrawSettings)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaEntities, sizeof(g_ninoRoofAreaEntities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaFogLevels, sizeof(g_ninoRoofAreaFogLevels)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreas0To5SpawnTriggers, sizeof(g_ninoRoofAreas0To5SpawnTriggers)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofBackdrops, sizeof(g_ninoRoofBackdrops)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofBackgroundLayers, sizeof(g_ninoRoofBackgroundLayers)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofBirdbotSubtypes, sizeof(g_ninoRoofBirdbotSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofCounterDigitXs, sizeof(g_ninoRoofCounterDigitXs)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofCounterLabelQuads, sizeof(g_ninoRoofCounterLabelQuads)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofCounterSteps, sizeof(g_ninoRoofCounterSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofEventScenes, sizeof(g_ninoRoofEventScenes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofGlydeDracheSpots, sizeof(g_ninoRoofGlydeDracheSpots)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofGlydeDracheVariants, sizeof(g_ninoRoofGlydeDracheVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofGlydeSubtypes, sizeof(g_ninoRoofGlydeSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofGlydesAirshipSubtypes, sizeof(g_ninoRoofGlydesAirshipSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofHangarPropsSubtypes, sizeof(g_ninoRoofHangarPropsSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofMapTileTextures, sizeof(g_ninoRoofMapTileTextures)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType1BSubtypes, sizeof(g_ninoRoofModelType1BSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType22Subtypes, sizeof(g_ninoRoofModelType22Subtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType24Subtypes, sizeof(g_ninoRoofModelType24Subtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType26Subtypes, sizeof(g_ninoRoofModelType26Subtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType2DSubtypes, sizeof(g_ninoRoofModelType2DSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType38Subtypes, sizeof(g_ninoRoofModelType38Subtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelType3DSubtypes, sizeof(g_ninoRoofModelType3DSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofModelTypes, sizeof(g_ninoRoofModelTypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofObjectTypes, sizeof(g_ninoRoofObjectTypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofParabolaGunSubtypes, sizeof(g_ninoRoofParabolaGunSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofRisingSmokeSubtypes, sizeof(g_ninoRoofRisingSmokeSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofRollSceneSubtypes, sizeof(g_ninoRoofRollSceneSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofRollSubtypes, sizeof(g_ninoRoofRollSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSmallTypes, sizeof(g_ninoRoofSmallTypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSpawnGroup0, sizeof(g_ninoRoofSpawnGroup0)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSpawnGroups, sizeof(g_ninoRoofSpawnGroups)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSpawnTriggers, sizeof(g_ninoRoofSpawnTriggers)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSpawnerStates, sizeof(g_ninoRoofSpawnerStates)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSpawnerVariants, sizeof(g_ninoRoofSpawnerVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofTownspersonSubtypes, sizeof(g_ninoRoofTownspersonSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofUnitTypes, sizeof(g_ninoRoofUnitTypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofUnusedGlydeDracheSpots, sizeof(g_ninoRoofUnusedGlydeDracheSpots)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofVoiceClips, sizeof(g_ninoRoofVoiceClips)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofVoiceClipsHigh, sizeof(g_ninoRoofVoiceClipsHigh)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheRotatingSpots, sizeof(g_glydeDracheRotatingSpots)},
    {"DAT/ST18T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST18T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofActorSpots, sizeof(g_ninoRoofActorSpots)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofActorTypes, sizeof(g_ninoRoofActorTypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea0Entities, sizeof(g_ninoRoofArea0Entities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaCameras, sizeof(g_ninoRoofAreaCameras)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaDoors, sizeof(g_ninoRoofAreaDoors)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaDrawSettings, sizeof(g_ninoRoofAreaDrawSettings)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaEntities, sizeof(g_ninoRoofAreaEntities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaFogLevels, sizeof(g_ninoRoofAreaFogLevels)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreas0To5SpawnTriggers, sizeof(g_ninoRoofAreas0To5SpawnTriggers)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofBackdrops, sizeof(g_ninoRoofBackdrops)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofBackgroundLayers, sizeof(g_ninoRoofBackgroundLayers)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofBirdbotSubtypes, sizeof(g_ninoRoofBirdbotSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofCounterDigitXs, sizeof(g_ninoRoofCounterDigitXs)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofCounterLabelQuads, sizeof(g_ninoRoofCounterLabelQuads)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofCounterSteps, sizeof(g_ninoRoofCounterSteps)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofEventScenes, sizeof(g_ninoRoofEventScenes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofGlydeDracheSpots, sizeof(g_ninoRoofGlydeDracheSpots)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofGlydeDracheVariants, sizeof(g_ninoRoofGlydeDracheVariants)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofGlydeSubtypes, sizeof(g_ninoRoofGlydeSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofGlydesAirshipSubtypes, sizeof(g_ninoRoofGlydesAirshipSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofHangarPropsSubtypes, sizeof(g_ninoRoofHangarPropsSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofMapTileTextures, sizeof(g_ninoRoofMapTileTextures)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType1BSubtypes, sizeof(g_ninoRoofModelType1BSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType22Subtypes, sizeof(g_ninoRoofModelType22Subtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType24Subtypes, sizeof(g_ninoRoofModelType24Subtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType26Subtypes, sizeof(g_ninoRoofModelType26Subtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType2DSubtypes, sizeof(g_ninoRoofModelType2DSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType38Subtypes, sizeof(g_ninoRoofModelType38Subtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelType3DSubtypes, sizeof(g_ninoRoofModelType3DSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofModelTypes, sizeof(g_ninoRoofModelTypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofObjectTypes, sizeof(g_ninoRoofObjectTypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofParabolaGunSubtypes, sizeof(g_ninoRoofParabolaGunSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofRisingSmokeSubtypes, sizeof(g_ninoRoofRisingSmokeSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofRollSceneSubtypes, sizeof(g_ninoRoofRollSceneSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofRollSubtypes, sizeof(g_ninoRoofRollSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSmallTypes, sizeof(g_ninoRoofSmallTypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSpawnGroup0, sizeof(g_ninoRoofSpawnGroup0)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSpawnGroups, sizeof(g_ninoRoofSpawnGroups)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSpawnTriggers, sizeof(g_ninoRoofSpawnTriggers)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSpawnerStates, sizeof(g_ninoRoofSpawnerStates)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSpawnerVariants, sizeof(g_ninoRoofSpawnerVariants)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofTownspersonSubtypes, sizeof(g_ninoRoofTownspersonSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofUnitTypes, sizeof(g_ninoRoofUnitTypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofUnusedGlydeDracheSpots, sizeof(g_ninoRoofUnusedGlydeDracheSpots)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofVoiceClips, sizeof(g_ninoRoofVoiceClips)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofVoiceClipsHigh, sizeof(g_ninoRoofVoiceClipsHigh)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1902T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST19T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST19T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1A01T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1A01T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1AT.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1AT.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1B01T.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1B01T.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {"DAT/ST1BT.BIN", (void *)&g_ninoIslandAutoNavAreas, sizeof(g_ninoIslandAutoNavAreas)},
    {"DAT/ST1BT.BIN", (void *)&g_ninoIslandAutoNavExits, sizeof(g_ninoIslandAutoNavExits)},
    {0},
};
