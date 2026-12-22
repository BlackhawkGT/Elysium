#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "player.h"
#include "pokte_caverns.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateGiwan(Actor *self);
void UpdateFloatingTreasure(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRuinsElevator(Model *self);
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
void UpdateBlastRing(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x800EE5CC */
ActorFunc g_pokteCavernsBGiwanSubtypes[] = {
    UpdateGiwan,
};

/* 0x800EE5D0 */
ActorFunc g_pokteCavernsBFloatingTreasureSubtypes[] = {
    UpdateFloatingTreasure,
};

/* 0x800EE794 */
ModelFunc g_pokteCavernsBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800EE798 */
ModelFunc g_pokteCavernsBRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800EE81C */
SceneObjectFunc g_pokteCavernsBObjectTypes[] = {
    0, 0, 0, UpdateExplosionBlast_PokteCavernsB, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EE85C */
UnitFunc g_pokteCavernsBUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EE89C */
SmallEntityFunc g_pokteCavernsBSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateSightCheck, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EEADC */
EventSceneStepFunc g_pokteCavernsBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x800EE5D4 */
ActorFunc *g_pokteCavernsBActorTypes[112] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, g_pokteCavernsBGiwanSubtypes,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x68 */ 0, 0, 0, 0, 0, 0, 0, g_pokteCavernsBFloatingTreasureSubtypes
};

/* 0x800EE79C */
ModelFunc *g_pokteCavernsBModelTypes[32] = {
    /* 0x00 */ 0,
    0,
    0,
    g_pokteCavernsBRisingSmokeSubtypes,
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
    g_pokteCavernsBRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800EE9A0 */
GroupSpawn g_pokteCavernsBSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EE9B8 */
GroupSpawn g_pokteCavernsBSpawnGroup1[1] = {
    { LIST_END },
};

/* 0x800EE9D0 */
GroupSpawn g_pokteCavernsBSpawnGroup2[1] = {
    { LIST_END },
};

/* 0x800EE9E8 */
GroupSpawn *g_pokteCavernsBSpawnGroups[3] = { g_pokteCavernsBSpawnGroup0, g_pokteCavernsBSpawnGroup1,
                                              g_pokteCavernsBSpawnGroup2 };

/* 0x800EE9F4 */
SpawnTrigger g_pokteCavernsBArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EEA04 */
SpawnTrigger *g_pokteCavernsBSpawnTriggers[3] = { g_pokteCavernsBArea0SpawnTriggers, g_pokteCavernsBArea0SpawnTriggers,
                                                  g_pokteCavernsBArea0SpawnTriggers };

/* 0x800EED28 */
PaletteFadeKey g_pokteCavernsBPaletteFade0Steps[2] = {
    { 0xA0, 0x00, 30, 0 },
    { 0xA1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EED30 */
PaletteFadeKey g_pokteCavernsBPaletteFade1Steps[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800EED38 */
StagePaletteFade g_pokteCavernsBPaletteFades[2] = {
    { g_pokteCavernsBPaletteFade0Steps, 0 },
    { g_pokteCavernsBPaletteFade1Steps, 0 },
};

/* clang-format off */
/* 0x800EE8F4 */
EntitySpawn g_pokteCavernsBArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 0,  0, 2560, 0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE930 */
EntitySpawn g_pokteCavernsBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 2048, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EE958 */
EntitySpawn g_pokteCavernsBArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 1, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EE994 */
EntitySpawn *g_pokteCavernsBAreaEntities[3] = { g_pokteCavernsBArea0Entities, g_pokteCavernsBArea1Entities,
                                                g_pokteCavernsBArea2Entities };

/* 0x800EEA10 */
AreaDoor g_pokteCavernsBArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x51, 1, { 0, 0, -1984, 0 }, { 0, 0, 2496, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4E, 9, { 0, 0, 2560, 2048 }, { 0, 0, 1536, 0 } },
    { LIST_END },
};

/* 0x800EEA58 */
AreaDoor g_pokteCavernsBArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x51, 0, { 0, 0, 2496, 2048 }, { 0, 0, -1984, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x51, 2, { 0, 0, -2496, 0 }, { 0, 0, 960, 0 } },
    { LIST_END },
};

/* 0x800EEAA0 */
AreaDoor g_pokteCavernsBArea2Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x51, 1, { 0, 0, 960, 2048 }, { 0, 0, -2496, 2048 } },
    { LIST_END },
};

/* 0x800EEAD0 */
AreaDoor *g_pokteCavernsBAreaDoors[3] = { g_pokteCavernsBArea0Doors, g_pokteCavernsBArea1Doors,
                                          g_pokteCavernsBArea2Doors };

/* 0x800EE8DC */
BackgroundLayerSettings **g_pokteCavernsBBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EE8E8 */
uint32_t *g_pokteCavernsBBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800EEB18 */
AreaCamera g_pokteCavernsBAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EEB3C */
MapTileTextures g_pokteCavernsBMapTileTextures = {
    { { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

/* 0x800EEC3C */
uint32_t g_pokteCavernsBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EECBC */
MapRenderSettings g_pokteCavernsBAreaDrawSettings[3] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EED68 */
EntitySpawn g_pokteCavernsBArea2FloatingTreasure[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6F, 0, 0, 0, { 1, 32, 16, MESSAGE_POKTE_CAVERNS_B_FOUND_REFRACTOR }, 0, -256, -512, 2048 },
};
/* clang-format on */

/* 0x800EF1E0 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800EF200 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800EF228 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800EF250 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800EF278 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800EF2E8 */
MapScreenRoom g_pokteCavernsBPokteCavernsMapRooms[13] = {
    { 60, 55, 3, 8, -8, 168 },    { 54, 57, 9, 6, -8, 72 },     { 58, 55, 5, 8, 72, -8 },
    { 56, 59, 7, 4, 136, -88 },   { 59, 53, 4, 10, 32, -136 },  { 54, 59, 9, 4, -56, -200 },
    { 58, 56, 5, 7, -152, -128 }, { 53, 55, 10, 8, -112, -24 }, { 60, 53, 3, 10, -24, -56 },
    { 60, 59, 3, 4, -8, -152 },   { 60, 57, 3, 6, -8, -136 },   { 58, 56, 5, 7, -8, -48 },
    { 60, 59, 3, 4, -8, 24 },
};

void CheckEventSceneRequest(StageEventState *state);
void UpdatePokteCavernsB_Area1(StageEventState *state);
void UpdatePokteCavernsB_Area2(StageEventState *state);

/* 0x800EED48 */
StageAreaUpdate g_pokteCavernsBAreaUpdates[] = {
    CheckEventSceneRequest,
    UpdatePokteCavernsB_Area1,
    UpdatePokteCavernsB_Area2,
};
