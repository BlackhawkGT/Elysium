#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "auto_nav.h"
#include "callback_adapters.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "saul_kada_desert_loading.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "formation_spawn.h"
#include "callbacks.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"

void UpdateTownsperson_TalkingNpc(Actor *self);
void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateJuraid(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateKalmare(Actor *self);
void UpdateFlutter(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBonneDrache_SaulKada(Model *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateGasCloud(SceneObject *self);
void UpdateGroundDebris(Unit *state);
void UpdateAttachedGlow(Unit *state);
void UpdateExplosionFlash(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateSunLensFlare(SmallEntity *self);
void AnimateDesertTexture(SmallEntity *animator);
void UpdateQuicksandPit(SmallEntity *self);
void RunDoorScene2(EventScene *scene);
void RunEventScene9(EventScene *scene);
void RunEventScene13(EventScene *scene);

/* 0x800F81D4 */
ActorFunc g_saulKadaDesertTownspersonSubtypes[] = {
    UpdateTownsperson_TalkingNpc,
};

/* 0x800F81D8 */
ActorFunc g_saulKadaDesertJuraidSubtypes[] = {
    UpdateJuraid,
};

/* 0x800F81DC */
ActorFunc g_saulKadaDesertServbotSubtypes[] = {
    UpdateServbot_Common,
};

/* 0x800F81E0 */
ActorFunc g_saulKadaDesertKalmareSubtypes[] = {
    UpdateKalmare,
};

/* 0x800F81E4 */
ActorFunc g_saulKadaDesertFlutterSubtypes[] = {
    UpdateFlutter,
};

/* 0x800F82EC */
ModelFunc g_saulKadaDesertRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F82F0 */
ModelFunc g_saulKadaDesertBonneDracheSubtypes[] = {
    UpdateBonneDrache_SaulKada,
};

/* 0x800F8374 */
SceneObjectFunc g_saulKadaDesertObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateStraightBullet, 0, UpdateGasCloud, 0, 0, 0, 0,
};

/* 0x800F83B4 */
UnitFunc g_saulKadaDesertUnitTypes[] = {
    0, UpdateGroundDebris, 0, 0, 0, 0, UpdateAttachedGlow, UpdateExplosionFlash, 0, 0, UpdateScreenWave, 0, 0, 0, 0, 0,
};

/* 0x800F83F4 */
SmallEntityFunc g_saulKadaDesertSmallTypes[] = {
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    AnimateDesertTexture,
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateQuicksandPit,
};

/* 0x800F88E8 */
EventSceneStepFunc g_saulKadaDesertEventScenes[] = {
    0, 0, RunDoorScene2, 0, 0, 0, 0, 0, 0, RunEventScene9, 0, 0, 0, RunEventScene13,
};

/* 0x800F81D0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_saulKadaDesertEmptyActorSubtypes[1] = { 0 };

/* 0x800F81E8 */
ActorFunc *g_saulKadaDesertActorTypes[64] = {
    g_saulKadaDesertEmptyActorSubtypes,  /* 0x00 */
    g_saulKadaDesertTownspersonSubtypes, /* 0x01 */
    0,
    0,
    0,
    0,                              /* 0x02..0x05 */
    g_saulKadaDesertJuraidSubtypes, /* 0x06 */
    0,
    0,
    0,
    0,                               /* 0x07..0x0A */
    g_saulKadaDesertServbotSubtypes, /* 0x0B */
    0,
    0,
    0,
    0,
    0,
    0,
    0,                               /* 0x0C..0x12 */
    g_saulKadaDesertKalmareSubtypes, /* 0x13 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                               /* 0x14..0x2F */
    g_saulKadaDesertFlutterSubtypes, /* 0x30 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0 /* 0x31..0x3F */
};

/* 0x800F82E8 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_saulKadaDesertEmptyModelSubtypes[1] = { 0 };

/* 0x800F82F4 */
/* clang-format off */
ModelFunc *g_saulKadaDesertModelTypes[32] = {
    /* 0x00 */ g_saulKadaDesertEmptyModelSubtypes, 0, 0, g_saulKadaDesertRisingSmokeSubtypes, 0, 0,
               g_saulKadaDesertBonneDracheSubtypes, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800F848C */
uint32_t g_saulKadaDesertArea0Sky[97] = {
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xD0AA9C, 0xD0AA9C, 0xA8BBC8, 0xA8BBC8, 0x98D0E0,   0x98D0E0, 0x7098A8,
    0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8,   0x7098A8, 0x7098A8,
    0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8,   0x7098A8, 0x7098A8,
    0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8,   0x7098A8, 0x7098A8,
    0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8,   0x7098A8, 0x7098A8,
    0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0x7098A8, 0xFFFFFFFF,
};

/* 0x800F8610 */
uint32_t *g_saulKadaDesertBackdrops[2] = { g_saulKadaDesertArea0Sky, g_saulKadaDesertArea0Sky };

/* 0x800F8618 */
/* clang-format off */
EntitySpawn g_saulKadaDesertArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,              0x00, 0, 0, 0, { 0, 0, 0, 0 },    2816,   -544, -1536, 2048 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,   0x00,              0x0A, 0, 5, 0, { 128, 128, 128, 1 }, 0,      0,     0,    0 }, /* effect that does nothing */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 },       0, -12288, -8192,    0 }, /* sun lens flare */
    { LIST_END },
};
/* clang-format on */

/* 0x800F8668 */
/* clang-format off */
EntitySpawn g_saulKadaDesertArea1Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,              0x00, 0, 0, 0, { 0, 0, 0, 0 },   10752,   -609,     0, 1024 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x1A, 0, 0, 0, { 0, 0, 0, 0 },       0,      0,     0,    0 }, /* desert texture animator */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x23, 0, 0, 0, { 0, 1, 128, 4 },   512,      0, -2048,    0 }, /* quicksand pit */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x23, 0, 0, 0, { 0, 1, 128, 4 },  1024,      0,  1536,    0 }, /* quicksand pit */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00,              0x23, 0, 0, 0, { 0, 1, 128, 4 }, -9216,      0,  2560,    0 }, /* quicksand pit */
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,   0x00,              0x0A, 0, 5, 0, { 128, 128, 128, 1 }, 0,      0,     0,    0 }, /* effect that does nothing */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  SPAWN_LATE_UPDATE, 0x01, 0, 0, 0, { 0, 0, 0, 0 },       0, -12288, -8192,    0 }, /* sun lens flare */
    { LIST_END },
};
/* clang-format on */

/* 0x800F8708 */
EntitySpawn *g_saulKadaDesertAreaEntities[2] = { g_saulKadaDesertArea0Entities, g_saulKadaDesertArea1Entities };

/* 0x800F8710 */
GroupSpawn g_saulKadaDesertSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F8728 */
GroupSpawn *g_saulKadaDesertSpawnGroups[1] = { g_saulKadaDesertSpawnGroup0 };

/* 0x800F872C */
SpawnTrigger g_saulKadaDesertArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F873C */
SpawnTrigger *g_saulKadaDesertSpawnTriggers[2] = { g_saulKadaDesertArea0SpawnTriggers,
                                                   g_saulKadaDesertArea0SpawnTriggers };

/* 0x800F8838 */
AreaDoor g_saulKadaDesertArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x04, 1, { 2816, -544, -1744, 0 }, { 192, -1, -384, 1024 } },
    { 0x00, 0, 3, 0, MESSAGE_DOOR_LOCKED, 0x48, 1, { 256, -1440, -256, 1024 }, { 10752, -609, -768, 1024 } },
    { LIST_END },
};

/* 0x800F8880 */
AreaDoor g_saulKadaDesertArea1Doors[4] = {
    { 0x00, 0, 3, 0, MESSAGE_DOOR_LOCKED, 0x48, 0, { 11520, -1360, -768, 3072 }, { 1024, -698, -256, 3072 } },
    { 0x00, 0, 3, 0, MESSAGE_DOOR_LOCKED, 0x29, 0, { -1792, -1408, 6400, 2048 }, { 0, -1, -3840, 2048 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x50, 0, { -14080, -384, -9264, 0 }, { -1024, 0, -3584, 2048 } },
    { LIST_END },
};

/* 0x800F88E0 */
AreaDoor *g_saulKadaDesertAreaDoors[2] = { g_saulKadaDesertArea0Doors, g_saulKadaDesertArea1Doors };

/* 0x800F8938 */
MapTileTextures g_saulKadaDesertMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0x80, 0x1F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 },
      { 0x60, 0x80, 0x7F, 0x80 }, { 0x40, 0x20, 0x5F, 0x20 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x11, 0x14, 0x1B },
      { 0x10, 0x15, 0x1C, 0x1D }, { 0x0A, 0x0A, 0x0A, 0x0A }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* clang-format off */
/* 0x800F8744 */
EncounterEnemy g_saulKadaDesertEncounterEnemies[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x06, 0, 128, 0, { 0, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x06, 0, 129, 0, { 0, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x13, 0,   0, 0, { 0, 0, 0, 0 } },
};
/* clang-format on */

/* 0x800F8768 */
signed char g_saulKadaDesertEncounter0Members[4] = { 0, -1, -1, -1 };

/* 0x800F876C */
signed char g_saulKadaDesertEncounter1Members[4] = { 1, -1, -1, -1 };

/* 0x800F8770 */
signed char g_saulKadaDesertEncounter2Members[4] = { 0, 1, -1, -1 };

/* 0x800F8774 */
signed char g_saulKadaDesertEncounter3Members[4] = { 2, -1, -1, -1 };

/* clang-format off */
/* 0x800F8778 */
Encounter g_saulKadaDesertEncounterList[4] = {
    { g_saulKadaDesertEncounter0Members, 0x0000, 10000, 1600, 150 },
    { g_saulKadaDesertEncounter1Members, 0x0000, 10000, 1600, 150 },
    { g_saulKadaDesertEncounter2Members, 0x0000, 10000, 1600, 150 },
    { g_saulKadaDesertEncounter3Members, 0x0010,  1500,  800,  90 },
};
/* clang-format on */

/* 0x800F87A8 */
uint8_t g_saulKadaDesertEncounterPicks[32] = { 2, 0, 1, 3, 0, 1, 0, 3, 0, 1, 0, 3, 0, 0, 1, 3,
                                               0, 0, 3, 1, 0, 3, 0, 1, 1, 0, 3, 0, 1, 3, 0, 2 };

/* clang-format off */
/* 0x800F87C8 */
FormationSpot g_saulKadaDesertFormation0Spots[2] = {
    {  512, -1024, 0, 0 },
    { -512, -1024, 0, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F87D8 */
FormationSpot g_saulKadaDesertFormation1Spots[1] = {
    { 0, 0, 0, FORMATION_LAST | 0x0000 },
};

/* clang-format off */
/* 0x800F87E0 */
Formation g_saulKadaDesertFormations[8] = {
    { g_saulKadaDesertFormation0Spots, 0, 0x0F, 0 },
    { g_saulKadaDesertFormation0Spots, 0, 0x14, 0 },
    { g_saulKadaDesertFormation0Spots, 0, 0x0F, 0 },
    { g_saulKadaDesertFormation0Spots, 0, 0x14, 0 },
    { g_saulKadaDesertFormation1Spots, 0, 0x0F, 0 },
    { g_saulKadaDesertFormation1Spots, 0, 0x14, 0 },
    { g_saulKadaDesertFormation1Spots, 0, 0x0F, 0 },
    { g_saulKadaDesertFormation1Spots, 0, 0x14, 0 },
};
/* clang-format on */

/* 0x800F8820 */
FormationRange g_saulKadaDesertFormationRanges[2] = { { 0, 1 }, { 1, 1 } };

/* 0x800F8824 */
StageEncounters g_saulKadaDesertEncounters = { g_saulKadaDesertEncounterEnemies, g_saulKadaDesertEncounterList,
                                               g_saulKadaDesertEncounterPicks, g_saulKadaDesertFormations,
                                               g_saulKadaDesertFormationRanges };

extern StageAreaUpdate g_emptyTwoAreaUpdates[];
extern StageAreaUpdate g_saulKadaDesertAreaUpdatesStory12[];
extern StageAreaUpdate g_saulKadaDesertAreaUpdatesStory13To20[];

/* 0x800F8DC8 */
StageAreaUpdate *g_saulKadaDesertStageAreaEvents[] = {
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_emptyTwoAreaUpdates,
    g_saulKadaDesertAreaUpdatesStory12,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
    g_saulKadaDesertAreaUpdatesStory13To20,
};

/* 0x800F8484 */
BackgroundLayerSettings **g_saulKadaDesertBackgroundLayers[] = {
    0,
    0,
};

/* 0x800F8920 */
AreaCamera g_saulKadaDesertAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F8A38 */
uint32_t g_saulKadaDesertFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800F8AB8 */
MapRenderSettings g_saulKadaDesertAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      0,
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
      0,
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
};

/* 0x800F8B00 */
uint8_t g_saulKadaDesertCellZones[32] = {
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
};

#if MML2_REGION_JP
/* 0x800F8B20 */
MainDiscSegment g_saulKadaDesertVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7352 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#else
/* 0x800F8B20 */
MainDiscSegment g_saulKadaDesertVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7432 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F8BD8 */
MainDiscSegment g_saulKadaDesertVoiceClipsHigh[59] = {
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
/* 0x800F8BD8 */
MainDiscSegment g_saulKadaDesertVoiceClipsHigh[59] = {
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
/* 0x800F8E1C */
EntitySpawn g_saulKadaDesertOasisActors[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN, 0, SPAWN_ACTOR, 0x00, 0x30, 0, 0, 0, { 0, 0, 0, 0 }, 2464, -1472, -2160, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 3008, -544, -1648, 2048 },
};
/* clang-format on */

/* 0x800F8EE4 */
EntitySpawn g_saulKadaDesertStageAreaActors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 7424, -508, -6656, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 1152, -861, -6784, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, -9728, -368, 512, 256 },
};

/* 0x800F8F20 */
AutoNavMarker g_saulKadaDesertAutoNavExits[50] = {
    { 0xBEAC0048, 0, 0 },    { 0xC46A0148, 0, 0 },    { 0x537D023C, 0, 0 },    { 0x80760029, 256, -3424 },
    { 0x2A, -1280, 4192 },   { 0x2B, 1536, 4192 },    { 0x43C, 256, 4208 },    { 0x129, 0, 4064 },
    { 0x148, 0, -4192 },     { 0x129, 1024, -608 },   { 0x12A, -1024, 1120 },  { 0x22A, 256, 1104 },
    { 0x32A, -768, -80 },    { 0x2A, 256, -1632 },    { 0x42A, 1104, 1280 },   { 0x3B, 256, 1632 },
    { 0x2A, 128, -464 },     { 0x2A, 128, 464 },      { 0x12A, -528, 768 },    { 0x129, -512, -608 },
    { 0x12B, 96, 256 },      { 0x2B, -3648, -1024 },  { 0x22B, -2480, 768 },   { 0x32B, 2456, 1280 },
    { 0x2C, 4672, -768 },    { 0x12B, -472, 256 },    { 0x32B, 464, 636 },     { 0x12B, 1488, 256 },
    { 0x22B, -1488, 256 },   { 0x12B, -608, 0 },      { 0x12A, 256, -4192 },   { 0x13B, -1792, 4192 },
    { 0x3B, 256, -1632 },    { 0x3C, 2144, 256 },     { 0x13B, -3744, 1536 },  { 0x13C, 3744, 1024 },
    { 0x3C, -3744, 1024 },   { 0x23C, 3072, -2720 },  { 0x26, 0, 0 },          { 0x13C, -2048, 4256 },
    { 0x33C, -2048, -4256 }, { 0x23C, -512, 4256 },   { 0x43C, -1536, -4256 }, { 0x129, 0, -2752 },
    { 0x33C, 0, 2720 },      { 0x104, 2816, -1744 },  { 0x148, 256, -256 },    { 0x29, -1792, 6400 },
    { 0x48, 11520, -768 },   { 0x50, -14080, -9264 },
};

/* 0x800F90B0 */
AutoNavMarker g_saulKadaDesertStory13AutoNavExits[50] = {
    { 0x637D033C, 0, 0 },    { 0xC46A0148, 0, 0 },    { 0x537D023C, 0, 0 },   { 0x80760029, 256, -3424 },
    { 0x2A, -1280, 4192 },   { 0x2B, 1536, 4192 },    { 0x43C, 256, 4208 },   { 0x129, 0, 4064 },
    { 0x148, 0, -4192 },     { 0x129, 1024, -608 },   { 0x12A, -1024, 1120 }, { 0x22A, 256, 1104 },
    { 0x32A, -768, -80 },    { 0x2A, 256, -1632 },    { 0x42A, 1104, 1280 },  { 0x3B, 256, 1632 },
    { 0x2A, 128, -464 },     { 0x2A, 128, 464 },      { 0x12A, -528, 768 },   { 0x129, -512, -608 },
    { 0x12B, 96, 256 },      { 0x2B, -3648, -1024 },  { 0x22B, -2480, 768 },  { 0x32B, 2456, 1280 },
    { 0x2C, 4672, -768 },    { 0x12B, -472, 256 },    { 0x32B, 464, 636 },    { 0x12B, 1488, 256 },
    { 0x22B, -1488, 256 },   { 0x12B, -608, 0 },      { 0x12A, 256, -4192 },  { 0x13B, -1792, 4192 },
    { 0x3B, 256, -1632 },    { 0x3C, 2144, 256 },     { 0x13B, -3744, 1536 }, { 0x13C, 3744, 1024 },
    { 0x3C, -3744, 1024 },   { 0x23C, 3072, -2720 },  { 0x26, 0, 0 },         { 0x13C, -2048, 4256 },
    { 0x33C, -2048, -4256 }, { 0x104, 208, 256 },     { 0x23C, -512, 4256 },  { 0x43C, -1536, -4256 },
    { 0x129, 0, -2752 },     { 0x33C, 0, 2720 },      { 0x148, 256, -256 },   { 0x29, -1792, 6400 },
    { 0x48, 11520, -768 },   { 0x50, -14080, -9264 },
};

/* 0x800F9240 */
uint32_t g_saulKadaDesertAutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x229133C, 0x22B143C, 0x22D1048, 0x32F1148, 0x7E0FFFF,
};

/* 0x800F92A4 */
uint32_t g_saulKadaDesertStory13AutoNavAreas[25] = {
    0x1000104, 0x1010050, 0x1020026, 0x4030129, 0x2071029, 0x409102A, 0x30D112A, 0x110122A, 0x111132A,
    0x112142A, 0x213102B, 0x415112B, 0x219122B, 0x21B132B, 0x11D102C, 0x21E103B, 0x220113B, 0x222103C,
    0x224113C, 0x326123C, 0x329133C, 0x22C143C, 0x12E1048, 0x32F1148, 0x7E0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_desert_data[] = {
    {"DAT/ST48T.BIN", (void *)&g_saulKadaDesertStageAreaActors, sizeof(g_saulKadaDesertStageAreaActors)},
    {"DAT/ST48T.BIN", (void *)&g_saulKadaDesertStageAreaEvents, sizeof(g_saulKadaDesertStageAreaEvents)},
    {0},
};
