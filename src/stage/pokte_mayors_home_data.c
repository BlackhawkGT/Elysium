#include "area_camera.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "pokte_mayors_home.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdatePokteQuizTrio_MayorsHome(Actor *self);
void UpdatePokteMayorsHomeProps(Model *self);
void SpawnPokteMayorsHomeEntities(StageEventState *state);
void RunDoorScene0(EventScene *scene);

/* 0x800EAA64 */
ActorFunc g_pokteMayorsHomePokteQuizTrioSubtypes[1] = {
    UpdatePokteQuizTrio_MayorsHome,
};

/* 0x800EAC78 */
ModelFunc g_pokteMayorsHomePropsSubtypes[1] = {
    UpdatePokteMayorsHomeProps,
};

/* 0x800EAD4C */
EventSceneStepFunc g_pokteMayorsHomeEventScenes[1] = {
    RunDoorScene0,
};

/* 0x800EAF50 */
StageAreaUpdate g_pokteMayorsHomeAreaUpdatesStory0To3[1] = {
    DoNothing,
};

/* 0x800EAF54 */
StageAreaUpdate g_pokteMayorsHomeAreaUpdatesStory4To20[1] = {
    SpawnPokteMayorsHomeEntities,
};

/* 0x800EAA68 */
ActorFunc *g_pokteMayorsHomeActorTypes[131] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                      /* 0x00..0x57 */
    g_pokteMayorsHomePokteQuizTrioSubtypes, /* 0x58 */
    0,
    0,
    0,
    0,
    0,
    0,                                      /* 0x59..0x5E */
    g_pokteMayorsHomePokteQuizTrioSubtypes, /* 0x5F */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                     /* 0x60..0x81 */
    g_pokteMayorsHomePokteQuizTrioSubtypes /* 0x82 */
};

/* 0x800EAC74 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_pokteMayorsHomeEmptyModelSubtypes[1] = { 0 };

/* 0x800EAC7C */
ModelFunc *g_pokteMayorsHomeModelTypes[2] = {
    g_pokteMayorsHomeEmptyModelSubtypes, /* 0x00 */
    g_pokteMayorsHomePropsSubtypes,      /* 0x01 */
};

/* 0x800EAC84 */
SceneObjectFunc g_pokteMayorsHomeObjectTypes[] = {
    0,
};

/* clang-format off */
/* 0x800EACE8 */
GroupSpawn g_pokteMayorsHomeSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800EAD00 */
GroupSpawn *g_pokteMayorsHomeSpawnGroups[1] = { g_pokteMayorsHomeSpawnGroup0 };

/* 0x800EAD04 */
SpawnTrigger g_pokteMayorsHomeArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END }
};

/* 0x800EAD14 */
SpawnTrigger *g_pokteMayorsHomeSpawnTriggers[1] = { g_pokteMayorsHomeArea0SpawnTriggers };

/* 0x800EAF58 */
StageAreaUpdate *g_pokteMayorsHomeAreaUpdates[21] = {
    g_pokteMayorsHomeAreaUpdatesStory0To3,
    g_pokteMayorsHomeAreaUpdatesStory0To3,
    g_pokteMayorsHomeAreaUpdatesStory0To3,
    g_pokteMayorsHomeAreaUpdatesStory0To3,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
    g_pokteMayorsHomeAreaUpdatesStory4To20,
};

/* 0x800EACBC */
EntitySpawn g_pokteMayorsHomeArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EACE4 */
EntitySpawn *g_pokteMayorsHomeAreaEntities[1] = {
    g_pokteMayorsHomeArea0Entities,
};

/* 0x800EAD18 */
AreaDoor g_pokteMayorsHomeArea0Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x24, 1, { -128, -64, -464, 0 }, { -1536, -704, 3072, 0 } },
    { LIST_END }
};

/* 0x800EAD48 */
AreaDoor *g_pokteMayorsHomeAreaDoors[1] = { g_pokteMayorsHomeArea0Doors };

/* clang-format on */

/* 0x800EAC88 */
UnitFunc g_pokteMayorsHomeUnitTypes[] = {
    0,
};

/* 0x800EAC8C */
SmallEntityFunc g_pokteMayorsHomeSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EACB4 */
BackgroundLayerSettings **g_pokteMayorsHomeBackgroundLayers[] = {
    0,
};

/* 0x800EACB8 */
uint32_t *g_pokteMayorsHomeBackdrops[] = {
    0,
};

/* 0x800EAD50 */
AreaCamera g_pokteMayorsHomeAreaCameras[1] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EAD5C */
MapTileTextures g_pokteMayorsHomeMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EAE5C */
uint32_t g_pokteMayorsHomeFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EAEDC */
MapRenderSettings g_pokteMayorsHomeAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 },
      1,
      13107,
      0,
      66,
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

/* clang-format off */
/* 0x800EAF00 */
EntitySpawn g_pokteMayorsHomeResidentSpawns[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x58, 0, 0, 0, { 0, 0, 0, MESSAGE_POKTE_MAYORS_HOME_THIS_IS_THE_SCHOOL }, -128, -64, 160, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x5F, 0, 0, 0, { 0, 0, 0, MESSAGE_POKTE_MAYORS_HOME_TALK_TO_MAYOR_FIRST }, 128, -64, 160, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x82, 0, 0, 0, { 0, 0, 0, MESSAGE_POKTE_MAYORS_HOME_MAYOR_ASKS_FOR_HELP }, 0, -64, 224, 0 },
};
/* clang-format on */

/* 0x800EAF3C */
EntitySpawn g_pokteMayorsHomeProps[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x0A, 0x01, 0, 0, 0, { 0, 128, 0, 11 }, 96, -64, 104, 0 },
};

/* 0x800F008C */
extern signed char g_quadrantDirections[5];

/* 0x800F0091 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800EAFAC */
AutoNavMarker g_pokteMayorsHomeAutoNavExits[22] = {
    { 0x9B950024, 0, 0 }, { 0x7C690025, 448, 0 }, { 0x77740025, -448, 0 },
    { 0xB4880024, 0, 0 }, { 0x57870224, 0, 0 },   { 0x517D0124, -128, -464 },
    { 260, 6352, 5376 },  { 37, -3840, 2816 },    { 78, 256, -7216 },
    { 548, 3584, 640 },   { 37, -1280, -256 },    { 50, -1536, 3392 },
    { 292, 0, 576 },      { 18, 0, -272 },        { 36, -256, -4352 },
    { 292, -256, 4864 },  { 293, -2944, -1536 },  { 549, 2432, 1024 },
    { 805, -2944, 2560 }, { 1061, 2432, -1536 },  { 37, 448, 0 },
    { 37, -448, 0 },
};

/* 0x800EB05C */
uint32_t g_pokteMayorsHomeAutoNavTargets[13] = {
    0x1000104, 0x1010125, 0x1020225, 0x103004E, 0x1040012, 0x1050032, 0x3061024,
    0x3091124, 0x20C1224, 0x50E1025, 0x1141325, 0x1151425, 0x7A8FFFF,
};
