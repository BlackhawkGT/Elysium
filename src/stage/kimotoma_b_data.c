#include "background_layer_data.h"
#include "area_camera.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "walk_routes.h"

void UpdateTownsperson(Actor *self);
void UpdateServbot_Common(Actor *self);
void UpdateServbot_Thrower(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateCrabMine(Model *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateCrumbleDust(SmallEntity *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);

/* 0x800EF9E0 */
ActorFunc g_kimotomaBTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EF9E4 */
ActorFunc g_kimotomaBServbotSubtypes[] = {
    UpdateServbot_Common,
    UpdateServbot_Thrower,
};

/* 0x800EFA30 */
ModelFunc g_kimotomaBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800EFA34 */
ModelFunc g_kimotomaBModelType0CSubtypes[] = {
    UpdateCrabMine,
};

/* 0x800EFA78 */
SceneObjectFunc g_kimotomaBObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateLobbedShot, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EFABC */
SmallEntityFunc g_kimotomaBSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCrumbleDust, 0, 0, 0, 0, 0, 0,
};

/* 0x800F00BC */
EventSceneStepFunc g_kimotomaBEventScenes[] = {
    RunDoorScene0,
    RunDoorScene1,
};

extern ActorFunc g_kimotomaBTownspersonSubtypes[];
extern ActorFunc g_kimotomaBServbotSubtypes[];
extern ModelFunc g_kimotomaBRisingSmokeSubtypes[];
extern ModelFunc g_kimotomaBModelType0CSubtypes[];

/* 0x800EF9EC */
ActorFunc *g_kimotomaBActorTypes[16] = {
    g_kimotomaBTownspersonSubtypes, /* 0x00 */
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
    g_kimotomaBServbotSubtypes, /* 0x0B */
    0,
    0,
    0,
    0 /* 0x0C..0x0F */
};

/* 0x800EFA38 */
ModelFunc *g_kimotomaBModelTypes[16] = {
    0,
    0,
    0,                              /* 0x00..0x02 */
    g_kimotomaBRisingSmokeSubtypes, /* 0x03 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                              /* 0x04..0x0B */
    g_kimotomaBModelType0CSubtypes, /* 0x0C */
    0,
    0,
    0 /* 0x0D..0x0F */
};

/* clang-format off */
/* 0x800EFCA8 */
EntitySpawn g_kimotomaBArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EFCD0 */
EntitySpawn g_kimotomaBArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EFCF8 */
EntitySpawn g_kimotomaBArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EFD20 */
EntitySpawn g_kimotomaBArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EFD48 */
EntitySpawn g_kimotomaBArea4Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    -256,    7,  768, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 37, 0, { 0, 128, 2, MESSAGE_KIMOTOMA_B_BONNES_FUNNY_OR_SCARY },  256,    7,  896,  640 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0,  8, 0, { 1, 128, 2, MESSAGE_KIMOTOMA_B_NOT_AFRAID_WITH_PET }, -128, -320,  104, 3584 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 57, 0, { 2, 0, 2, MESSAGE_KIMOTOMA_B_PET_WHAT_ARE_YOU_LOOKING_AT },    384, -320, -256, 3584 },
    { LIST_END }
};

/* 0x800EFDAC */
EntitySpawn *g_kimotomaBAreaEntities[5] = { g_kimotomaBArea0Entities, g_kimotomaBArea1Entities,
                                            g_kimotomaBArea2Entities, g_kimotomaBArea3Entities,
                                            g_kimotomaBArea4Entities };

/* 0x800EFDC0 */
GroupSpawn g_kimotomaBSpawnGroup0[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0B, 0, 1, 0, { 0, 0, 0, 0 }, -256, -512, 512, 3072, 1 },
    { LIST_END }
};

/* 0x800EFDF0 */
GroupSpawn g_kimotomaBSpawnGroup1[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0B, 1, 0, 0, { 0, 0, 0, 0 }, -288,  -480,  -192, 3072, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0B, 1, 0, 0, { 1, 0, 0, 0 }, -288, -1248,  -192, 3072, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x0B, 1, 0, 0, { 2, 0, 0, 0 }, -288,   -96,  1216, 3072, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x0C, 0, 0, 0, { 1, 0, 0, 0 },    0,    -1, -1024,    0, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x0C, 0, 0, 0, { 1, 0, 0, 0 },  256,    -1,     0,    0, 6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x0C, 0, 0, 0, { 1, 0, 0, 0 },  512,    -1,  1024,    0, 7 },
    { LIST_END }
};

/* 0x800EFE98 */
GroupSpawn *g_kimotomaBSpawnGroups[2] = { g_kimotomaBSpawnGroup0, g_kimotomaBSpawnGroup1 };

/* 0x800EFF10 */
AreaDoor g_kimotomaBArea0Doors[5] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x29, 1, { 1024, 0, -608, 0 },     { -1280, -1, 3968, 0 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2A, 1, { -1024, 0, 1120, 2048 }, { 256, -1, -1376, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 2, { 256, 0, 1104, 2048 },   { 128, 7, -256, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 3, { -768, 0, -80, 0 },      { 128, 7, 256, 0 } },
    { LIST_END }
};

/* 0x800EFF88 */
AreaDoor g_kimotomaBArea1Doors[5] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2A, 0, { 256, 0, -1632, 0 },       { -1024, -1, 904, 0 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x3B, 0, { 256, 0, 1632, 2048 },     { 256, -1, -3936, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 4, { 1104, -768, 1280, 3072 }, { -336, 7, 768, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 4, { 1368, -1152, 256, 3072 }, { -160, -321, -128, 3072 } },
    { LIST_END }
};

/* 0x800F0000 */
AreaDoor g_kimotomaBArea2Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 0, { 128, 0, -464, 0 }, { 256, -1, 832, 0 } },
    { LIST_END }
};

/* 0x800F0030 */
AreaDoor g_kimotomaBArea3Doors[2] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2A, 0, { 128, 0, 464, 2048 }, { -768, -1, 128, 2048 } },
    { LIST_END }
};

/* 0x800F0060 */
AreaDoor g_kimotomaBArea4Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 1, { -528, 0, 768, 1024 },     { 896, -769, 1280, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x2A, 1, { -336, -320, -128, 1024 }, { 1104, -1153, 256, 1024 } },
    { LIST_END }
};

/* 0x800F00A8 */
AreaDoor *g_kimotomaBAreaDoors[5] = { g_kimotomaBArea0Doors, g_kimotomaBArea1Doors, g_kimotomaBArea2Doors,
                                      g_kimotomaBArea3Doors, g_kimotomaBArea4Doors };

extern uint32_t g_kimotomaBAreas0To1Sky[];

/* 0x800EFEA0 */
SpawnTrigger g_kimotomaBAreas0To4SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

extern WalkRoutePoint g_kimotomaBWalkRoute0And1And2[];

/* 0x800EFC94 */
uint32_t *g_kimotomaBBackdrops[5] = {
    g_kimotomaBAreas0To1Sky,
    g_kimotomaBAreas0To1Sky,
    0,
    0,
    0,
};

/* 0x800EFEB0 */
SpawnTrigger *g_kimotomaBSpawnTriggers[5] = {
    g_kimotomaBAreas0To4SpawnTriggers,
    g_kimotomaBAreas0To4SpawnTriggers,
    g_kimotomaBAreas0To4SpawnTriggers,
    g_kimotomaBAreas0To4SpawnTriggers,
    g_kimotomaBAreas0To4SpawnTriggers,
};

/* 0x800EFF04 */
WalkRoutePoint *g_kimotomaBWalkRoutes[3] = {
    g_kimotomaBWalkRoute0And1And2,
    g_kimotomaBWalkRoute0And1And2,
    g_kimotomaBWalkRoute0And1And2,
};

/* 0x800F0280 */
MapRenderSettings g_kimotomaBAreaDrawSettings[5] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0,  66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0,  66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0,  66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};

uint32_t g_kimotomaBAreaDrawSettingsPadding[2] = { 0, 0 };

/* clang-format on */

extern StageAreaUpdate g_kimotomaBAreaUpdatesStory0To11And13To20[];
extern StageAreaUpdate g_kimotomaBAreaUpdatesStory12[];

/* 0x800F053C */
StageAreaUpdate *g_kimotomaBStageAreaUpdates[] = {
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory12,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
    g_kimotomaBAreaUpdatesStory0To11And13To20,
};

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800F0E8C */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800EFAB8 */
UnitFunc g_kimotomaBUnitTypes[1] = {
    0,
};

/* 0x800EFAFC */
BackgroundLayerSettings **g_kimotomaBBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EFB10 */
uint32_t g_kimotomaBAreas0To1Sky[97] = {
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870,   0xF89870, 0xF89870,
    0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF89870, 0xF8F8EC,   0xF8F8EC, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878,   0x506878, 0x506878,
    0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0x506878, 0xFFFFFFFF,
};

/* 0x800EFEC4 */
WalkRoutePoint g_kimotomaBWalkRoute0And1And2[8] = {
    { { 1, 5, -1, -1 }, 384, -256 },  { { 2, 3, -1, -1 }, 384, 384 },   { { 1, -1, -1, -1 }, 400, 768 },
    { { 1, 4, -1, -1 }, -256, 384 },  { { 3, -1, -1, -1 }, -256, 896 }, { { 0, 6, 7, -1 }, 64, -224 },
    { { 5, 7, -1, -1 }, -160, -224 }, { { 5, 6, -1, -1 }, 64, 80 },
};

/* 0x800F00C4 */
AreaCamera g_kimotomaBAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 0, 160, 192, 2048, 80, 0 },  { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800F0100 */
MapTileTextures g_kimotomaBMapTileTextures = {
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

/* 0x800F0200 */
uint32_t g_kimotomaBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

#if MML2_REGION_JP
/* 0x800F033C */
MainDiscSegment g_kimotomaBVoiceClipsHigh[59] = {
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
/* 0x800F033C */
MainDiscSegment g_kimotomaBVoiceClipsHigh[59] = {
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

/* 0x800F0F1C */
extern signed char g_quadrantDirections[5];

/* 0x800F0F21 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_b_data[] = {
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaBStageAreaUpdates, sizeof(g_kimotomaBStageAreaUpdates)},
    {0},
};
