#include "background_layer_data.h"
#include "area_signal.h"
#include "distant_gatz_scenes.h"
#include "entity.h"
#include "entity_spawn.h"
#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "storm_lightning_states.h"
#include "player.h"
#include "area_camera.h"
#include "face_animation.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "main_disc.h"

void UpdateBluecher_GrampsShipScene(Actor *self);
void UpdateBarrell_GrampsShipScene(Actor *self);
void UpdateSulphurBottomSailor_GrampsShipScene(Actor *self);
void UpdateTeisel_GrampsShipScene(Actor *self);
void UpdateSulphurBottomShip_GrampsShipScene(Actor *self);
void UpdateTron_GrampsShipScene(Actor *self);
void UpdateYuna_GrampsShipScene(Actor *self);
void UpdateRoll_GrampsShipScene(Actor *self);
void UpdateGatz_GrampsShipScene(Actor *self);
void UpdateBonneDrache_GrampsShipScene(Model *self);
void UpdateKtoxAirship_Stage3A(Model *self);
void UpdateSulphurBottomCannon(Model *self);
void UpdateDistantGatz_CarriedYuna(Model *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateSulphurBottomCannonShell(SceneObject *self);
void UpdateExplosionFlash(Unit *self);
void UpdateCutsceneBattleEffect(Unit *self);

/* 0x800F4878 */
ActorFunc g_stage3ABluecherSubtypes[] = {
    UpdateBluecher_GrampsShipScene,
};

/* 0x800F487C */
ActorFunc g_stage3ABarrellSubtypes[] = {
    UpdateBarrell_GrampsShipScene,
};

/* 0x800F4880 */
ActorFunc g_stage3ASulphurBottomSailorSubtypes[] = {
    UpdateSulphurBottomSailor_GrampsShipScene,
};

/* 0x800F4884 */
ActorFunc g_stage3ATeiselSubtypes[] = {
    UpdateTeisel_GrampsShipScene,
};

/* 0x800F4888 */
ActorFunc g_stage3ASulphurBottomShipSubtypes[] = {
    UpdateSulphurBottomShip_GrampsShipScene,
};

/* 0x800F488C */
ActorFunc g_stage3ATronSubtypes[] = {
    UpdateTron_GrampsShipScene,
};

/* 0x800F4890 */
ActorFunc g_stage3AYunaSubtypes[] = {
    UpdateYuna_GrampsShipScene,
};

/* 0x800F4894 */
ActorFunc g_stage3ARollSubtypes[] = {
    UpdateRoll_GrampsShipScene,
};

/* 0x800F4898 */
ActorFunc g_stage3AGatzSubtypes[] = {
    UpdateGatz_GrampsShipScene,
};

/* 0x800F489C */
ActorFunc g_stage3ADistantGatzSubtypes[] = {
    UpdateDistantGatz,
};

/* 0x800F4AA0 */
ModelFunc g_stage3ABonneDracheSubtypes[] = {
    UpdateBonneDrache_GrampsShipScene,
};

/* 0x800F4AA4 */
ModelFunc g_stage3AForbiddenIslandStormSubtypes[] = {
    UpdateForbiddenIslandStorm,
};

/* 0x800F4AA8 */
ModelFunc g_stage3AStormLightningSubtypes[] = {
    UpdateStormLightning,
};

/* 0x800F4AAC */
ModelFunc g_stage3AKtoxAirshipSubtypes[] = {
    UpdateKtoxAirship_Stage3A,
};

/* 0x800F4AB0 */
ModelFunc g_stage3ASulphurBottomCannonSubtypes[] = {
    UpdateSulphurBottomCannon,
};

/* 0x800F4AB4 */
ModelFunc g_stage3ADistantGatzCarriedYunaSubtypes[] = {
    UpdateDistantGatz_CarriedYuna,
};

/* 0x800F4BF8 */
SceneObjectFunc g_stage3AObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateStraightBullet,           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateSulphurBottomCannonShell,
};

/* 0x800F4C80 */
UnitFunc g_stage3AUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateExplosionFlash, 0, 0, 0, 0, 0, 0, 0, UpdateCutsceneBattleEffect,
};

/* clang-format off */
/* 0x800F48A0 */
ActorFunc *g_stage3AActorTypes[128] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, g_stage3ABluecherSubtypes, 0,
    /* 0x18 */ 0, 0, g_stage3ABarrellSubtypes, 0, 0, g_stage3ASulphurBottomSailorSubtypes, 0, 0,
    /* 0x20 */ 0, g_stage3ATeiselSubtypes, 0, 0, 0, 0, 0, g_stage3ASulphurBottomShipSubtypes,
    /* 0x28 */ g_stage3ATronSubtypes, 0, 0, 0, 0, 0, 0, g_stage3AYunaSubtypes,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, g_stage3ARollSubtypes, 0, 0, 0, 0, 0, g_stage3AGatzSubtypes,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x68 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x70 */ 0, 0, 0, 0, g_stage3ADistantGatzSubtypes, 0, 0, 0,
    /* 0x78 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* clang-format off */
/* 0x800F4AB8 */
ModelFunc *g_stage3AModelTypes[80] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, g_stage3ABonneDracheSubtypes, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, g_stage3AForbiddenIslandStormSubtypes, 0, 0, g_stage3AStormLightningSubtypes, 0, 0,
    /* 0x18 */ 0, 0, g_stage3AKtoxAirshipSubtypes, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, g_stage3ASulphurBottomCannonSubtypes, g_stage3ADistantGatzCarriedYunaSubtypes,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800F4F54 */
GroupSpawn g_stage3ASpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F4F6C */
GroupSpawn *g_stage3ASpawnGroups[1] = { g_stage3ASpawnGroup0 };

/* 0x800F4F70 */
SpawnTrigger g_stage3AArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F4F80 */
SpawnTrigger *g_stage3ASpawnTriggers[4] = { g_stage3AArea0SpawnTriggers, g_stage3AArea0SpawnTriggers,
                                            g_stage3AArea0SpawnTriggers, g_stage3AArea0SpawnTriggers };

/* 0x800F4EA4 */
EntitySpawn g_stage3AArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F4ECC */
EntitySpawn g_stage3AArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F4EF4 */
EntitySpawn g_stage3AArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F4F1C */
EntitySpawn g_stage3AArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F4F44 */
EntitySpawn *g_stage3AAreaEntities[4] = { g_stage3AArea0Entities, g_stage3AArea1Entities, g_stage3AArea2Entities,
                                          g_stage3AArea3Entities };

/* 0x800F4F90 */
AreaDoor g_stage3AArea0Doors[1] = {
    { LIST_END },
};

/* 0x800F4FA8 */
AreaDoor *g_stage3AAreaDoors[4] = { g_stage3AArea0Doors, g_stage3AArea0Doors, g_stage3AArea0Doors,
                                    g_stage3AArea0Doors };

/* 0x800F4D10 */
uint32_t g_stage3AArea0Sky[97] = {
    0x00A88888, 0x00A88888, /* band 0 */
    0x00A88888, 0x00A88888, /* band 1 */
    0x00A88888, 0x00A88888, /* band 2 */
    0x00A88888, 0x00A88888, /* band 3 */
    0x00A88888, 0x00A88888, /* band 4 */
    0x00A88888, 0x00A88888, /* band 5 */
    0x00A88888, 0x00A88888, /* band 6 */
    0x00A88888, 0x00A88888, /* band 7 */
    0x00A88888, 0x00A88888, /* band 8 */
    0x00A88888, 0x00A88888, /* band 9 */
    0x00A88888, 0x00A88888, /* band 10 */
    0x00A88888, 0x00A88888, /* band 11 */
    0x00A88888, 0x00A88888, /* band 12 */
    0x00A88888, 0x00A88888, /* band 13 */
    0x00A88888, 0x00A88888, /* band 14 */
    0x00A88888, 0x00A88888, /* band 15 */
    0x00A88888, 0x00A88888, /* band 16 */
    0x00A88888, 0x00A88888, /* band 17 */
    0x00A88888, 0x00A88888, /* band 18 */
    0x00A88888, 0x00A88888, /* band 19 */
    0x00A88888, 0x00A88888, /* band 20 */
    0x00A88888, 0x00A88888, /* band 21 */
    0x00A88888, 0x00A88888, /* band 22 */
    0x00A88888, 0x00A88888, /* band 23 */
    0x00A88888, 0x00A88888, /* band 24 */
    0x00A88888, 0x00A88888, /* band 25 */
    0x00A88888, 0x00A88888, /* band 26 */
    0x00A88888, 0x00A88888, /* band 27 */
    0x00A88888, 0x00A88888, /* band 28 */
    0x00A88888, 0x00A88888, /* band 29 */
    0x00A88888, 0x00A88888, /* band 30 */
    0x00A88888, 0x00A88888, /* band 31 */
    0x00A88888, 0x00A88888, /* band 32 */
    0x00A88888, 0x00A88888, /* band 33 */
    0x00A88888, 0x00A88888, /* band 34 */
    0x00A88888, 0x00A88888, /* band 35 */
    0x00A88888, 0x00A88888, /* band 36 */
    0x00A88888, 0x00A88888, /* band 37 */
    0x00A88888, 0x00A88888, /* band 38 */
    0x00A88888, 0x00A88888, /* band 39 */
    0x00A88888, 0x00A88888, /* band 40 */
    0x00A88888, 0x00A88888, /* band 41 */
    0x00A88888, 0x00A88888, /* band 42 */
    0x00A88888, 0x00A88888, /* band 43 */
    0x00A88888, 0x00A88888, /* band 44 */
    0x00A88888, 0x00A88888, /* band 45 */
    0x00A88888, 0x00A88888, /* band 46 */
    0x00A88888, 0x00A88888, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800F4E94 */
uint32_t *g_stage3ABackdrops[4] = {
    g_stage3AArea0Sky,
    g_stage3AArea0Sky,
    g_stage3AArea0Sky,
    g_stage3AArea0Sky,
};

/* 0x800F4CC0 */
SmallEntityFunc g_stage3ASmallTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F4D00 */
BackgroundLayerSettings **g_stage3ABackgroundLayers[] = {
    0,
    0,
    0,
    0,
};

/* 0x800F4FB8 */
EventSceneStepFunc g_stage3AEmptyEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F4FF8 */
AreaCamera g_stage3AAreaCameras[4] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F5028 */
MapTileTextures g_stage3AMapTileTextures = {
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

/* 0x800F5128 */
uint32_t g_stage3AFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F51A8 */
MapRenderSettings g_stage3AAreaDrawSettings[4] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      2,
      { 3584, 3584, 896 },
      1,
      { 3584, 3584, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      2,
      { 3584, 3584, 896 },
      1,
      { 3584, 3584, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

#if MML2_REGION_JP
/* 0x800F5238 */
MainDiscSegment g_stage3AStageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13545 } } },  { 2, 0, 13544, { { 0x1, 1, 6953 } } },
    { 2, 1, 6952, { { 0x1, 1, 20305 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11107 } } },
    { 2, 0, 11104, { { 0x3, 0, 20291 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3527 } } },   { 2, 0, 3520, { { 0x7, 0, 4799 } } },
    { 2, 0, 4792, { { 0x7, 0, 8351 } } },   { 2, 0, 8344, { { 0x7, 0, 39255 } } },
    { 2, 0, 39248, { { 0x7, 0, 55871 } } }, { 2, 0, 55864, { { 0x7, 0, 58199 } } },
    { 2, 0, 58192, { { 0x7, 0, 61591 } } }, { 2, 0, 61584, { { 0x7, 0, 63759 } } },
};
#else
/* 0x800F5238 */
MainDiscSegment g_stage3AStageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13721 } } },  { 2, 0, 13720, { { 0x1, 1, 7129 } } },
    { 2, 1, 7128, { { 0x1, 1, 20481 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11099 } } },
    { 2, 0, 11096, { { 0x3, 0, 20283 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3607 } } },   { 2, 0, 3600, { { 0x7, 0, 4919 } } },
    { 2, 0, 4912, { { 0x7, 0, 8471 } } },   { 2, 0, 8464, { { 0x7, 0, 39375 } } },
    { 2, 0, 39368, { { 0x7, 0, 55991 } } }, { 2, 0, 55984, { { 0x7, 0, 58319 } } },
    { 2, 0, 58312, { { 0x7, 0, 61711 } } }, { 2, 0, 61704, { { 0x7, 0, 63143 } } },
};
#endif

/* 0x800F5328 */
MainDiscSegment g_stage3AEmptyVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* 0x800F55F8 */
FaceStep g_rollGrampsShipSceneEyeAnimation0[3] = {
    FACE_SHOW(1, 4),
    FACE_SHOW(2, 4),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5604 */
FaceStep g_rollGrampsShipSceneEyeAnimation1[3] = {
    FACE_SHOW(1, 4),
    FACE_SHOW(2, 4),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5610 */
FaceStep g_rollGrampsShipSceneEyeAnimation2[3] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5638 */
FaceStep g_rollGrampsShipSceneMouthAnimation0[8] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F5658 */
FaceStep g_rollGrampsShipSceneMouthAnimation1[8] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* clang-format off */
/* 0x800F5B3C */
EntitySpawn g_stage3AEventPart1SulphurBottomShip[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 4, SPAWN_ACTOR, 0x00, 0x27, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};
/* clang-format on */

/* 0x800F5B50 */
EntitySpawn g_stage3AEventPart1ForbiddenIslandStorm[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, 0x0C, 0x12, 0, 2, 0, { 1, 0, 0, 7 }, 0, 512, 2688, 0 },
};

/* 0x800F5B64 */
EntitySpawn g_stage3AEventPart1Bluecher[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x00, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 0, -256, 1696, 2048 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_3a_data[] = {
    {"DAT/ST3AT.BIN", (void *)&g_stage3AEmptyEventScenes, sizeof(g_stage3AEmptyEventScenes)},
    {"DAT/ST3AT.BIN", (void *)&g_stage3AEmptyVoiceClipsHigh, sizeof(g_stage3AEmptyVoiceClipsHigh)},
    {"DAT/ST3AT.BIN", (void *)&g_stage3AStageVoiceClipList, sizeof(g_stage3AStageVoiceClipList)},
    {0},
};
