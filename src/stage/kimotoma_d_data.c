#include "background_layer_data.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "kimotoma_d.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "callbacks.h"
#include "area_camera.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "main_disc.h"
#include "message_ids.h"
void UpdateTownsperson(Actor *self);
void RunDoorScene1(EventScene *scene);

/* 0x800E9FC0 */
ActorFunc g_kimotomaDTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EA074 */
EventSceneStepFunc g_kimotomaDEventScenes[] = {
    0,
    RunDoorScene1,
};

extern ActorFunc g_kimotomaDTownspersonSubtypes[];

/* 0x800E9FC4 */
ActorFunc *g_kimotomaDActorTypes[1] = {
    g_kimotomaDTownspersonSubtypes /* 0x00 */
};

/* 0x800E9FC8 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_kimotomaDEmptyModelSubtypes[1] = { 0 };

/* 0x800E9FCC */
ModelFunc *g_kimotomaDModelTypes[1] = {
    g_kimotomaDEmptyModelSubtypes, /* 0x00 */
};

/* 0x800E9FD0 */
SceneObjectFunc g_kimotomaDObjectTypes[] = {
    0,
};

/* clang-format off */
/* 0x800EA010 */
GroupSpawn g_kimotomaDSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800EA028 */
GroupSpawn *g_kimotomaDSpawnGroups[1] = { g_kimotomaDSpawnGroup0 };

/* 0x800EA02C */
SpawnTrigger g_kimotomaDArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EA03C */
SpawnTrigger *g_kimotomaDSpawnTriggers[1] = {
    g_kimotomaDArea0SpawnTriggers,
};

/* 0x800EA040 */
AreaDoor g_kimotomaDArea0Doors[2] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x2B, 1, { -608, 0, 0, 1024 }, { 4416, -1, -768, 1024 } },
    { LIST_END }
};

/* 0x800EA070 */
AreaDoor *g_kimotomaDAreaDoors[1] = { g_kimotomaDArea0Doors };

/* 0x800EA088 */
MapTileTextures g_kimotomaDMapTileTextures = {
    {
        { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
        { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }
    },
    {
        { 0x00, 0x01, 0x08, 0x09 }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
        { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }
    }
};

EntitySpawn g_kimotomaDArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END }
};

/* 0x800EA00C */
EntitySpawn *g_kimotomaDAreaEntities[1] = {
    g_kimotomaDArea0Entities,
};

/* clang-format on */

extern StageAreaUpdate g_emptySingleAreaUpdates[];
extern StageAreaUpdate g_kimotomaDAreaUpdatesStory12[];

/* 0x800EA414 */
StageAreaUpdate *g_kimotomaDStageAreaEvents[] = {
    g_emptySingleAreaUpdates,      g_emptySingleAreaUpdates, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates,
    g_emptySingleAreaUpdates,      g_emptySingleAreaUpdates, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates,
    g_emptySingleAreaUpdates,      g_emptySingleAreaUpdates, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates,
    g_kimotomaDAreaUpdatesStory12, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates,
    g_emptySingleAreaUpdates,      g_emptySingleAreaUpdates, g_emptySingleAreaUpdates, g_emptySingleAreaUpdates,
    g_emptySingleAreaUpdates,
};

/* 0x800E9FD4 */
UnitFunc g_kimotomaDUnitTypes[] = {
    0,
};

/* 0x800E9FD8 */
SmallEntityFunc g_kimotomaDSmallTypes[] = {
    0,
};

/* 0x800E9FDC */
BackgroundLayerSettings **g_kimotomaDBackgroundLayers[] = {
    0,
};

/* 0x800E9FE0 */
uint32_t *g_kimotomaDBackdrops[] = {
    0,
};

/* 0x800EA07C */
AreaCamera g_kimotomaDAreaCameras[1] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EA188 */
uint32_t g_kimotomaDFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EA208 */
MapRenderSettings g_kimotomaDAreaDrawSettings[1] = {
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

/* 0x800EA22C */
/* An empty voice clip table; the stage setup sets g_stageVoiceClips to 0 instead. */
MainDiscSegment g_kimotomaDVoiceClips[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

#if MML2_REGION_JP
/* 0x800EA234 */
MainDiscSegment g_kimotomaDVoiceClipsHigh[59] = {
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
/* 0x800EA234 */
MainDiscSegment g_kimotomaDVoiceClipsHigh[59] = {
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
/* 0x800EA850 */
EntitySpawn g_kimotomaDArea0Townspeople[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 0, 38, 0, { 0, 128, 0, MESSAGE_KIMOTOMA_D_DID_MY_CHEERING_HELP }, -128, 8, 256, 512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x00, 0, 45, 0, { 1, 128, 1, MESSAGE_KIMOTOMA_D_TRUCK_DRIVER_LOCKED_UP }, 128, 8, -256, 1232 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_kimotoma_d_data[] = {
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaDStageAreaEvents, sizeof(g_kimotomaDStageAreaEvents)},
    {0},
};
