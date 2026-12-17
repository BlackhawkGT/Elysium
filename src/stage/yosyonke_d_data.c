#include "background_layer_data.h"
#include "state_tables.h"
#include "stage_tables.h"

#include "game_globals.h"
#include "game_functions.h"
#include "auto_nav.h"
#include "entity.h"
#include "entity_spawn.h"
#include "area_signal.h"
#include "handler_tables.h"
#include "player.h"
#include "callbacks.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
void UpdateTownsperson(Actor *self);
void UpdateJoeFamilyPhoto(Model *self);
void UpdateCandleFlame_Yosyonke(Unit *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);

/* 0x800EC674 */
UnitFunc g_yosyonkeDUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCandleFlame_Yosyonke,
};

/* 0x800EC868 */
EventSceneStepFunc g_yosyonkeDEventScenes[] = {
    RunDoorScene0,
    RunDoorScene1,
};

void UpdateTownsperson_YosyonkeDVariant1(Actor *self);
void UpdateTownsperson_YosyonkeCondominium(Actor *self);

/* 0x800EC4D8 */
ActorFunc g_yosyonkeDTownspersonSubtypes[] = {
    UpdateTownsperson,
    UpdateTownsperson_YosyonkeDVariant1,
    UpdateTownsperson_YosyonkeCondominium,
};

/* 0x800EC7B0 */
SpawnTrigger g_yosyonkeDArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EC7C0 */
SpawnTrigger *g_yosyonkeDSpawnTriggers[3] = {
    g_yosyonkeDArea0SpawnTriggers,
    g_yosyonkeDArea0SpawnTriggers,
    g_yosyonkeDArea0SpawnTriggers,
};

extern ActorFunc g_yosyonkeDTownspersonSubtypes[];

/* 0x800EC4E4 */
ActorFunc *g_yosyonkeDActorTypes[1] = { g_yosyonkeDTownspersonSubtypes };

/* Unused model type 0 has one null subtype. */
/* 0x800EC4E8 */
ModelFunc g_yosyonkeDEmptyModelSubtypes[1] = { 0 };

/* 0x800EC4EC */
ModelFunc g_yosyonkeDModelType59Subtypes[1] = {
    UpdateJoeFamilyPhoto,
};

/* 0x800EC4F0 */
ModelFunc *g_yosyonkeDModelTypes[96] = {
    /* 0x00 */ g_yosyonkeDEmptyModelSubtypes,
    0,
    0,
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
    0,
    0,
    0,
    /* 0x30 */ 0,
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
    0,
    0,
    0,
    0,
    /* 0x58 */ 0,
    g_yosyonkeDModelType59Subtypes,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800EC710 */
EntitySpawn g_yosyonkeDArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EC738 */
EntitySpawn g_yosyonkeDArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EC760 */
EntitySpawn g_yosyonkeDArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EC788 */
EntitySpawn *g_yosyonkeDAreaEntities[3] = {
    g_yosyonkeDArea0Entities,
    g_yosyonkeDArea1Entities,
    g_yosyonkeDArea2Entities,
};

/* 0x800EC794 */
GroupSpawn g_yosyonkeDSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EC7AC */
GroupSpawn *g_yosyonkeDSpawnGroups[1] = {
    g_yosyonkeDSpawnGroup0,
};

/* 0x800EC7CC */
AreaDoor g_yosyonkeDArea0Doors[2] = {
    { 0x00, 0, 2, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 0, 0, -468, 0 }, { 2560, -256, -3328, 0 } },
    { LIST_END },
};

/* 0x800EC7FC */
AreaDoor g_yosyonkeDArea1Doors[2] = {
    { 0x00, 3, 0, 0, MESSAGE_DOOR_LOCKED, 0x47, 0, { 0, 0, -352, 0 }, { -288, 0, -128, 3072 } },
    { LIST_END },
};

/* 0x800EC82C */
AreaDoor g_yosyonkeDArea2Doors[2] = {
    { 0x00, 3, 0, 0, MESSAGE_YOSYONKE_D_REQUEST_JOES_ROOM_SCENE, 0x47, 0, { 0, 0, -352, 0 }, { -288, 0, -128, 3072 } },
    { LIST_END },
};

/* 0x800EC85C */
AreaDoor *g_yosyonkeDAreaDoors[3] = { g_yosyonkeDArea0Doors, g_yosyonkeDArea1Doors, g_yosyonkeDArea2Doors };

void UpdateStageAreaFirstAndSecondSpawns(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawns_SulphurBottomDock(StageEventState *state);
void UpdateStageAreaSpawn_YosyonkeD(StageEventState *state);
void UpdateYosyonkeD_JoesRoom_Story1(StageEventState *state);

/* 0x800ECA8C */
StageAreaUpdate g_yosyonkeDAreaUpdatesStory1[] = {
    UpdateStageAreaFirstAndSecondSpawns,
    UpdateStageAreaSpawn_YosyonkeD,
    UpdateYosyonkeD_JoesRoom_Story1,
};

extern StageAreaUpdate g_yosyonkeDAreaUpdatesStory0[];
extern StageAreaUpdate g_yosyonkeDAreaUpdatesStory2To14[];
extern StageAreaUpdate g_yosyonkeDAreaUpdatesStory15To20[];

/* 0x800ECABC */
StageAreaUpdate *g_yosyonkeDStageAreaEvents[] = {
    g_yosyonkeDAreaUpdatesStory0,      g_yosyonkeDAreaUpdatesStory1,      g_yosyonkeDAreaUpdatesStory2To14,
    g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,
    g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,
    g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,
    g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,  g_yosyonkeDAreaUpdatesStory2To14,
    g_yosyonkeDAreaUpdatesStory15To20, g_yosyonkeDAreaUpdatesStory15To20, g_yosyonkeDAreaUpdatesStory15To20,
    g_yosyonkeDAreaUpdatesStory15To20, g_yosyonkeDAreaUpdatesStory15To20, g_yosyonkeDAreaUpdatesStory15To20,
};

/* 0x800EC670 */
SceneObjectFunc g_yosyonkeDObjectTypes[1] = { 0 };

/* 0x800EC6F4 */
SmallEntityFunc g_yosyonkeDSmallTypes[1] = { 0 };

/* 0x800EC6F8 */
BackgroundLayerSettings **g_yosyonkeDBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EC704 */
uint32_t *g_yosyonkeDBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800EC870 */
AreaCamera g_yosyonkeDAreaCameras[3] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EC894 */
MapTileTextures g_yosyonkeDMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EC994 */
uint32_t g_yosyonkeDFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800ECA14 */
MapRenderSettings g_yosyonkeDAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ECB10 */
EntitySpawn g_yosyonkeDStageAreaFirstSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 40, 0, { 0, 128, 0, MESSAGE_YOSYONKE_D_NO_UNAUTHORIZED_GUESTS }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ECB24 */
EntitySpawn g_yosyonkeDStageAreaSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 1, 0, { 0, 128, 0, MESSAGE_YOSYONKE_D_BEEN_TO_GALLERY_ASK }, 48, 0, 176, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800ECB38 */
EntitySpawn g_yosyonkeDJoesRoomActors[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 27, 0, { 0, 234, 0, MESSAGE_YOSYONKE_D_USE_THE_DROPSHIP }, 208, -88, 144, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 31, 0, { 0, 128, 0, MESSAGE_YOSYONKE_D_WHY_GO_TO_ISLAND }, -208, 0, 112, 3712 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 22, 0, { 0, 128, 0, MESSAGE_YOSYONKE_D_CALL_HIM_DADDY }, 0, 0, 0, 128 },
};
/* clang-format on */

/* 0x800ECB74 */
EntitySpawn g_yosyonkeDStageAreaSecondSpawns[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 44, 0 }, -320, -40, -320, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 28, 0 }, -296, -24, -344, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 36, 0 }, -344, -24, -304, 0 },
};

/* 0x800ECBB0 */
AutoNavMarker g_yosyonkeDAutoNavExits[46] = {
    { 0x861F0008, 0, 0 },          { 0x6C200009, 512, -256 },    { 0x6A200009, 512, 256 },
    { 0xA168000D, 0, 0 },          { 0x3622010B, 0, 0 },         { 0x6C1B0009, 0, 992 },
    { 0x6B250009, -388, 0 },       { 0x3822000B, 0, -640 },      { 0x8080002D, 0, 768 },
    { 0x86250008, 584, 0 },        { 0x63290047, 0, -352 },      { 0x80800104, -1504, 16 },
    { 0x80800108, 1952, 1536 },    { 0x80800009, 0, 3328 },      { 0x8080000D, 1536, -2864 },
    { 0x80800008, 0, -8448 },      { 0x8080000A, -1088, -6400 }, { 0x8080010A, -1088, -4864 },
    { 0x8080020A, -3840, -5696 },  { 0x8080030A, -2496, -6912 }, { 0x8080040A, -3136, -6912 },
    { 0x8080000B, 0, 2832 },       { 0x8080000C, 1088, -5888 },  { 0x8080010C, -3136, -768 },
    { 0x8080020C, 2624, 256 },     { 0x80800047, 2560, -3008 },  { 0x8080010D, 6144, -6912 },
    { 0x80800009, -576, -256 },    { 0x80800009, 512, 288 },     { 0x80800009, 0, -7424 },
    { 0x8080010B, 0, 1184 },       { 0x80800009, 448, 0 },       { 0x80800009, -448, 0 },
    { 0x80800008, -11008, -3840 }, { 0x8080000E, 14592, -4864 }, { 0x8080000F, 13056, -2304 },
    { 0x80800009, -1792, 5888 },   { 0x8080010E, 3840, 5888 },   { 0x8080000D, -9472, -1280 },
    { 0x8080010E, 10496, 9984 },   { 0x8080010D, -11008, 2816 }, { 0x8080000E, -30976, -8448 },
    { 0x80800009, 0, -468 },       { 0x80800147, -384, -128 },   { 0x80800247, -384, -128 },
    { 0x63260047, 0, -352 },
};

/* 0x800ECD20 */
uint32_t g_yosyonkeDAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* 0x800ED45C */
extern signed char g_quadrantDirections[5];

/* 0x800ED461 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_yosyonke_d_data[] = {
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDStageAreaEvents, sizeof(g_yosyonkeDStageAreaEvents)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDStageAreaFirstSpawn, sizeof(g_yosyonkeDStageAreaFirstSpawn)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDStageAreaSecondSpawns, sizeof(g_yosyonkeDStageAreaSecondSpawns)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDStageAreaSpawn, sizeof(g_yosyonkeDStageAreaSpawn)},
    {0},
};
