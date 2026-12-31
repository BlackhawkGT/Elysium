#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "calinca_tundra_stage.h"
#include "callback_adapters.h"
#include "callbacks.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_spawner_dispatch.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateTownsperson(Actor *self);
void UpdateHorokko(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateRoll_CalincaTundra(Actor *self);
void UpdateSnowRabbit(Actor *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCalincaTundraASpawner(SmallEntity *self);
void RunEventScene13(EventScene *scene);

/* 0x800EFC28 */
ActorFunc g_calincaTundraATownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EFC2C */
ActorFunc g_calincaTundraAHorokkoSubtypes[] = {
    UpdateHorokko,
};

/* 0x800EFC30 */
ActorFunc g_calincaTundraATreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800EFC34 */
ActorFunc g_calincaTundraARollSubtypes[] = {
    UpdateRoll_CalincaTundra,
};

/* 0x800EFC38 */
ActorFunc g_calincaTundraASnowRabbitSubtypes[] = {
    UpdateSnowRabbit,
};

/* 0x800EFE4C */
SmallEntityFunc g_calincaTundraASmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateSightCheck, 0, 0, UpdateCalincaTundraASpawner,
};

/* 0x800F0378 */
EventSceneStepFunc g_calincaTundraAEventScenes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13,
};

void SpawnRollInCalincaTundra(SmallEntity *spawner);

/* 0x800F102C */
SmallEntityFunc g_calincaTundraASpawnerStates[] = {
    SpawnRollInCalincaTundra,
    SwitchEncountersByPlayerX,
};

/* 0x800EFC3C */
ActorFunc *g_calincaTundraAActorTypes[128] = {
    g_calincaTundraATownspersonSubtypes, /* 0x00 */
    0,
    0,
    0,
    0,                               /* 0x01..0x04 */
    g_calincaTundraAHorokkoSubtypes, /* 0x05 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                     /* 0x06..0x14 */
    g_calincaTundraATreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                            /* 0x16..0x5F */
    g_calincaTundraARollSubtypes, /* 0x60 */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x61..0x7D */
    g_calincaTundraASnowRabbitSubtypes, /* 0x7E */
    0                                   /* 0x7F */
};

/* 0x800EFE3C */
/* Unused model type 0 has one null subtype. */
ModelFunc g_calincaTundraAEmptyModelSubtypes[1] = { 0 };

/* 0x800EFE40 */
ModelFunc *g_calincaTundraAModelTypes[1] = {
    g_calincaTundraAEmptyModelSubtypes /* 0x00 */
};

/* clang-format off */
/* 0x800F0224 */
WalkRoutePoint g_calincaTundraAWalkRoute0[8] = {
    { {  1, -1, -1, -1 }, -10016, -8992 },
    { {  2, -1, -1, -1 },  -9952, -8304 },
    { {  3, -1, -1, -1 },  -9040, -8048 },
    { {  4, -1, -1, -1 },  -9088, -8880 },
    { {  5,  6,  7, -1 },  -9328, -8912 },
    { {  6,  7, -1, -1 },  -9600, -8944 },
    { {  5,  7,  0, -1 },  -9872, -8592 },
    { {  5,  6, -1, -1 },  -9840, -8848 }
};
/* clang-format on */

/* clang-format off */
/* 0x800F0264 */
WalkRoutePoint g_calincaTundraAWalkRoute1[6] = {
    { {  1, -1, -1, -1 }, -10752, -6656 },
    { {  2, -1, -1, -1 }, -10496, -6912 },
    { {  3, -1, -1, -1 }, -10752, -7168 },
    { {  0,  0,  0,  4 }, -11008, -6912 },
    { {  5, -1, -1, -1 }, -10624, -6528 },
    { {  0, -1, -1, -1 }, -10880, -6272 }
};
/* clang-format on */

/* clang-format off */
/* 0x800F0294 */
WalkRoutePoint g_calincaTundraAWalkRoute2[5] = {
    { {  1,  2,  3,  4 }, -7104, -7360 },
    { {  0,  2,  3,  4 }, -6512, -6976 },
    { {  1,  0,  3,  4 }, -6928, -6336 },
    { {  1,  2,  0,  4 }, -7536, -7824 },
    { {  1,  2,  3,  0 }, -5856, -5776 }
};
/* clang-format on */

/* 0x800F02BC */
WalkRoutePoint *g_calincaTundraAWalkRoutes[3] = { g_calincaTundraAWalkRoute0, g_calincaTundraAWalkRoute1,
                                                  g_calincaTundraAWalkRoute2 };

/* clang-format off */
/* 0x800F00B4 */
EncounterEnemy g_calincaTundraAEncounterEnemies[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 0, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 0, 0, { 0, 0, 0, 0 } },
};
/* clang-format on */

/* 0x800F00CC */
signed char g_calincaTundraAEncounter0Members[4] = { 0, 0, -1, -1 };

/* 0x800F00D0 */
signed char g_calincaTundraAEncounter1Members[4] = { 0, 0, 0, -1 };

/* 0x800F00D4 */
signed char g_calincaTundraAEncounter2Members[4] = { 1, -1, -1, -1 };

/* clang-format off */
/* 0x800F00D8 */
Encounter g_calincaTundraAEncounterList[3] = {
    { g_calincaTundraAEncounter0Members, 0x0000, 800, 800, 90 },
    { g_calincaTundraAEncounter1Members, 0x0000, 800, 800, 90 },
    { g_calincaTundraAEncounter2Members, 0x0010,   0, 800, 90 },
};
/* clang-format on */

/* 0x800F00FC */
uint8_t g_calincaTundraAInitialEncounterPicks[32] = { 0 };

/* clang-format off */
/* 0x800F011C */
FormationSpot g_calincaTundraAFormation0Spots[4] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    { -320, 0,  -861, 0 },
    {  576, 0,  -612, FORMATION_LAST | 0x0000 },
};

/* 0x800F013C */
FormationSpot g_calincaTundraAFormation1Spots[4] = {
    {  -896, 0, -256, 0 },
    {  -768, 0, -512, 0 },
    { -1024, 0, -512, 0 },
    {  -704, 0, -768, FORMATION_LAST | 0x0000 },
};

/* 0x800F015C */
FormationSpot g_calincaTundraAFormation2Spots[4] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    { -416, 0, -320, 0 },
    {  160, 0, -256, FORMATION_LAST | 0x0000 },
};

/* 0x800F017C */
FormationSpot g_calincaTundraAFormation3Spots[4] = {
    {  896, 0, -256, 0 },
    {  768, 0, -512, 0 },
    { 1024, 0, -512, 0 },
    {  704, 0, -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F019C */
FormationSpot g_calincaTundraAFormation4Spots[1] = {
    { -192, 0, 736, FORMATION_LAST | 0x0000 },
};

/* 0x800F01A4 */
FormationSpot g_calincaTundraAFormation5Spots[1] = {
    { 352, 0, 576, FORMATION_LAST | 0x0000 },
};

/* 0x800F01AC */
FormationSpot g_calincaTundraAFormation6Spots[1] = {
    { -416, 0, 576, FORMATION_LAST | 0x0000 },
};

/* 0x800F01B4 */
FormationSpot g_calincaTundraAFormation7Spots[1] = {
    { 160, 0, 512, FORMATION_LAST | 0x0000 },
};

/* clang-format off */
/* 0x800F01BC */
Formation g_calincaTundraAFormations[8] = {
    { g_calincaTundraAFormation0Spots, 2, 0x0F, 0 },
    { g_calincaTundraAFormation1Spots, 1, 0x14, 0 },
    { g_calincaTundraAFormation2Spots, 3, 0x0F, 0 },
    { g_calincaTundraAFormation3Spots, 1, 0x14, 0 },
    { g_calincaTundraAFormation4Spots, 2, 0x0F, 0 },
    { g_calincaTundraAFormation5Spots, 1, 0x14, 0 },
    { g_calincaTundraAFormation6Spots, 3, 0x0F, 0 },
    { g_calincaTundraAFormation7Spots, 1, 0x14, 0 },
};
/* clang-format on */

/* 0x800F01FC */
FormationRange g_calincaTundraAFormationRanges[2] = { { 0, 1 }, { 1, 1 } };

/* 0x800F0200 */
StageEncounters g_calincaTundraAEncounters = { g_calincaTundraAEncounterEnemies, g_calincaTundraAEncounterList,
                                               g_calincaTundraAInitialEncounterPicks, g_calincaTundraAFormations,
                                               g_calincaTundraAFormationRanges };

/* 0x800F0548 */
MapRenderSettings g_calincaTundraAAreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      128,
      { 3072, 1536, 768 },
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
      128,
      { 3072, 1536, 768 },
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

uint32_t g_calincaTundraAAreas0To1Sky[97] = {
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0xFFFFFFFF
};

/* 0x800F0004 */
uint32_t *g_calincaTundraABackdrops[2] = { g_calincaTundraAAreas0To1Sky, g_calincaTundraAAreas0To1Sky };

/* clang-format off */
EntitySpawn g_calincaTundraAArea0Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -11008, -1065, -4608,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x7E, 0, 0, 0, { 0, 0, 0, 0 },  -7632, -1227, -8016, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x7E, 0, 0, 0, { 0, 0, 0, 0 },  -7936, -1120, -6016, 3584 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },      0,     0,     0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_calincaTundraAArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, -1024, -1376, 5888, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 67, 0, { 0, 0, 0, 0 },   512, -1433, 4864, 1024 },
    { LIST_END }
};

/* 0x800F00AC */
EntitySpawn *g_calincaTundraAAreaEntities[2] = {
    g_calincaTundraAArea0Entities,
    g_calincaTundraAArea1Entities,
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaTundraAArea0Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x08, 0, { -11008, -1840, -3840, 2048 }, { 1536, -1, -2736, 2048 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x0E, 0, { 14592, -1312, -4864, 3072 },  { -8704, -1, -1280, 3072 } },
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x0F, 0, { 13056, -1632, -2304, 3072 },  { -2304, -1, 512, 3072 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
AreaDoor g_calincaTundraAArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { -1792, -1984, 5888, 1024 }, { 5296, 0, -6912, 1024 } },
    { 0x00, 0, 0x04, 0, MESSAGE_DOOR_LOCKED, 0x0E, 1, { 3840, -1504, 5888, 3072 },  { -10240, -1153, 2816, 3072 } },
    { LIST_END }
};

/* 0x800F0370 */
AreaDoor *g_calincaTundraAAreaDoors[2] = { g_calincaTundraAArea0Doors, g_calincaTundraAArea1Doors };

/* clang-format on */

extern TreasureChestContents g_treasureChestContents0[];

/* 0x800F0ED4 */
extern const TreasureChestContents *g_treasureChestContents[1];

void UpdateCalincaTundraA_Area0_Story15(StageEventState *state);

/* 0x800F0598 */
StageAreaUpdate g_calincaTundraAAreaScriptsStory15[] = {
    UpdateCalincaTundraA_Area0_Story15,
    DoNothing,
};

extern StageAreaUpdate g_calincaTundraAAreaScriptsStory0To14[];
extern StageAreaUpdate g_calincaTundraAAreaScriptsStory16[];
extern StageAreaUpdate g_calincaTundraAAreaScriptsStory17To20[];

/* 0x800F05B8 */
StageAreaUpdate *g_calincaTundraAStageAreaEvents[] = {
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory0To14,
    g_calincaTundraAAreaScriptsStory0To14,  g_calincaTundraAAreaScriptsStory15,
    g_calincaTundraAAreaScriptsStory16,     g_calincaTundraAAreaScriptsStory17To20,
    g_calincaTundraAAreaScriptsStory17To20, g_calincaTundraAAreaScriptsStory17To20,
    g_calincaTundraAAreaScriptsStory17To20,
};

/* clang-format off */
/* 0x800F060C */
EntitySpawn g_unusedCalincaTundraASpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 56, 0, { 0, 0, 0, MESSAGE_CALINCA_TUNDRA_A_DOG_BARK_1 }, 256, 0, -6400, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F0620 */
EntitySpawn g_calincaTundraAStageAreaSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 56, 0, { 0, 112, 0, MESSAGE_CALINCA_TUNDRA_A_DOG_BARK_1 }, -9744, -1728, -9072, 1104 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F0634 */
EntitySpawn g_calincaTundraAArea0Story15Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 22, 0, { 0, 128, 1, MESSAGE_CALINCA_TUNDRA_A_DAD_BUILT_MACHINE }, -10752, -1213, -6912, 3712 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 56, 0, { 1, 100, 1, MESSAGE_CALINCA_TUNDRA_A_DOG_BARK_2 }, -11008,     0, -6912,    0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F065C */
EntitySpawn g_calincaTundraAArea0LateEntities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 56, 0, { 2, 114, 2, MESSAGE_CALINCA_TUNDRA_A_DOG_BARK_3 }, -5824, -1167, -6448, 0 },
};
/* clang-format on */

/* 0x800EFE44 */
SceneObjectFunc g_calincaTundraAObjectTypes[] = {
    0,
};

/* 0x800EFE48 */
UnitFunc g_calincaTundraAUnitTypes[] = {
    0,
};

/* 0x800EFE78 */
BackgroundLayerSettings **g_calincaTundraABackgroundLayers[] = {
    0,
    0,
};

/* 0x800F0214 */
AreaSignal g_calincaTundraAAreaSignals[2] = {
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F03B0 */
AreaCamera g_calincaTundraAAreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F03C8 */
MapTileTextures g_calincaTundraAMapTileTextures = {
    { { 0x60, 0x00, 0x7F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x00, 0x40, 0x1F, 0x40 }, { 0x20, 0x40, 0x3F, 0x40 },
      { 0x40, 0x40, 0x5F, 0x40 }, { 0x40, 0x60, 0x5F, 0x60 }, { 0x00, 0x60, 0x1F, 0x60 }, { 0x20, 0x60, 0x3F, 0x60 },
      { 0xE0, 0x60, 0xFF, 0x60 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xC0, 0x80, 0xDF, 0x80 },
      { 0xA0, 0x60, 0xBF, 0x60 }, { 0x40, 0xC0, 0x5F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 }, { 0x80, 0xC0, 0x9F, 0xC0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0xE0, 0xE0, 0xFF, 0xE0 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xC0, 0xE0, 0xDF, 0xE0 },
      { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xE0, 0x80, 0xFF, 0x80 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x8A, 0x02, 0x82, 0x0A }, { 0x04, 0x05, 0x0C, 0x0D }, { 0x06, 0x07, 0x0C, 0x0D },
      { 0x04, 0x05, 0x0E, 0x0F }, { 0x00, 0x14, 0x1C, 0x1E }, { 0x15, 0x13, 0x1B, 0x09 }, { 0x15, 0x16, 0x0C, 0x1E },
      { 0x5F, 0x17, 0x1F, 0x17 }, { 0x21, 0x22, 0x29, 0x2A }, { 0x23, 0x24, 0x2B, 0x2C }, { 0x68, 0x60, 0x24, 0x68 },
      { 0x2B, 0x2B, 0x2B, 0x2B }, { 0x30, 0x31, 0x0C, 0x0D }, { 0x04, 0x05, 0x38, 0x39 }, { 0x25, 0x25, 0xA5, 0xA5 },
      { 0xAA, 0xA9, 0xA2, 0xA1 }, { 0x5F, 0x35, 0x3C, 0x3D }, { 0x36, 0x36, 0x3E, 0x3E }, { 0x2F, 0x2F, 0x2F, 0x2F },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x11, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x11, 0x11, 0x11, 0x30 }, { 0x30, 0x31, 0x31, 0x32 }, { 0x32, 0x35, 0x35, 0x35 }, { 0x35, 0x38, 0x35, 0x35 },
      { 0x11, 0x11, 0x36, 0x11 }, { 0x37, 0x36, 0x38, 0x37 }, { 0x35, 0x35, 0x35, 0x35 }, { 0x27, 0x27, 0x27, 0x67 } }
};

/* 0x800F04C8 */
uint32_t g_calincaTundraAAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800F0C74 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800F0FEC */
uint8_t g_calincaTundraAEncounterPicks[64] = {
    0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
};

/* 0x800F0FD8 */
EntitySpawn g_calincaRollSettings = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, 0 }, -11008, -1078, -4400, 0
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calinca_tundra_a_data[] = {
    {"DAT/ST0DT.BIN", &g_calincaTundraAAreaSignals, sizeof(g_calincaTundraAAreaSignals)},
    {"DAT/ST0DT.BIN", &g_calincaTundraAEncounters, sizeof(g_calincaTundraAEncounters)},
    {0},
};
