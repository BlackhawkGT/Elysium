#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "callbacks.h"
#include "scalar_types.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
void UpdateTownsperson(Actor *self);
void UpdateCandleFlame_Yosyonke(Unit *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);

/* 0x800EA788 */
ActorFunc g_yosyonkeCTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EA79C */
UnitFunc g_yosyonkeCUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCandleFlame_Yosyonke,
};

/* 0x800EA990 */
EventSceneStepFunc g_yosyonkeCEventScenes[] = {
    RunDoorScene0,
    RunDoorScene1,
};

/* 0x800EA78C */
ActorFunc *g_yosyonkeCActorTypes[1] = {
    g_yosyonkeCTownspersonSubtypes /* 0x00 */
};

/* 0x800EA790 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_yosyonkeCEmptyModelSubtypes[1] = { 0 };

/* 0x800EA794 */
ModelFunc *g_yosyonkeCModelTypes[1] = {
    g_yosyonkeCEmptyModelSubtypes /* 0x00 */
};

/* clang-format off */
/* 0x800EA8BC */
GroupSpawn g_yosyonkeCSpawnGroup0[1] = {
    { LIST_END },
};
/* clang-format on */

/* 0x800EA8D4 */
GroupSpawn *g_yosyonkeCSpawnGroups[1] = { g_yosyonkeCSpawnGroup0 };

/* 0x800EA8D8 */
SpawnTrigger g_yosyonkeCAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EA8E8 */
SpawnTrigger *g_yosyonkeCSpawnTriggers[3] = {
    g_yosyonkeCAreas0To2SpawnTriggers,
    g_yosyonkeCAreas0To2SpawnTriggers,
    g_yosyonkeCAreas0To2SpawnTriggers,
};

/* clang-format off */
/* 0x800EA8F4 */
AreaDoor g_yosyonkeCArea0Doors[2] = {
    { 0x00, 2, 0x03, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { -388, 0, 0, 1024 }, { 848, -256, -5888, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EA924 */
AreaDoor g_yosyonkeCArea1Doors[2] = {
    { 0x00, 0, 0x07, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { 448, 0, 0, 3072 }, { -2896, -256, -768, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EA954 */
AreaDoor g_yosyonkeCArea2Doors[2] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x09, 0, { -448, 0, 0, 1024 }, { 2432, -256, 256, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EA984 */
AreaDoor *g_yosyonkeCAreaDoors[3] = { g_yosyonkeCArea0Doors, g_yosyonkeCArea1Doors, g_yosyonkeCArea2Doors };

/* clang-format off */
/* 0x800EA838 */
EntitySpawn g_yosyonkeCArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1, 0, 3072 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EA860 */
EntitySpawn g_yosyonkeCArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EA888 */
EntitySpawn g_yosyonkeCArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EA8B0 */
EntitySpawn *g_yosyonkeCAreaEntities[3] = {
    g_yosyonkeCArea0Entities,
    g_yosyonkeCArea1Entities,
    g_yosyonkeCArea2Entities,
};

void UpdateStageAreaSpawn(StageEventState *state);
void UpdateStageAreaSpawn_YosyonkeD(StageEventState *state);
void UpdateStageAreaSpawn_SulphurBottomA(StageEventState *state);
void UpdateStageAreaSpawn_PoktePlains(StageEventState *state);
void UpdateStageAreaSpawn_IcefieldC(StageEventState *state);
void UpdateStageAreaSpawn_CalincaTundraA(StageEventState *state);
void UpdateYosyonkeC_Area1_Story0To1(StageEventState *state);
void UpdateYosyonkeC_Area2_Story2To20(StageEventState *state);

/* 0x800EABB4 */
StageAreaUpdate g_yosyonkeCAreaUpdatesStory2To20[] = {
    UpdateStageAreaSpawn,
    UpdateYosyonkeC_Area1_Story0To1,
    UpdateYosyonkeC_Area2_Story2To20,
    DoNothing,
    DoNothing,
    DoNothing,
};

extern StageAreaUpdate g_yosyonkeCAreaUpdatesStory0To1[];

/* 0x800EABCC */
StageAreaUpdate *g_yosyonkeCStageAreaEvents[] = {
    g_yosyonkeCAreaUpdatesStory0To1,  g_yosyonkeCAreaUpdatesStory0To1,  g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
    g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20, g_yosyonkeCAreaUpdatesStory2To20,
};

/* 0x800EA798 */
SceneObjectFunc g_yosyonkeCObjectTypes[1] = { 0 };

/* 0x800EA81C */
SmallEntityFunc g_yosyonkeCSmallTypes[1] = { 0 };

/* 0x800EA820 */
BackgroundLayerSettings **g_yosyonkeCBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EA82C */
uint32_t *g_yosyonkeCBackdrops[] = {
    0,
    0,
    0,
};

/* 0x800EA998 */
AreaCamera g_yosyonkeCAreaCameras[3] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EA9BC */
MapTileTextures g_yosyonkeCMapTileTextures = {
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

/* 0x800EAABC */
uint32_t g_yosyonkeCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800EAB3C */
MapRenderSettings g_yosyonkeCAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 1, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EAC20 */
EntitySpawn g_yosyonkeCStageAreaSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 23, 0, { 0, 128, 0, MESSAGE_YOSYONKE_C_POST_OFFICE_LETTERS }, 96, 0, 48, 1024 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EAC34 */
EntitySpawn g_yosyonkeCArea1Actors[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 37, 0, { 0, 128, 0, MESSAGE_YOSYONKE_C_BLUECHER_HOUSE }, 160, 0, -176, 64312 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x00, 0, 48, 0, { 0, 128, 0, MESSAGE_YOSYONKE_C_BLUECHER_AND_THE_GODDESS }, 352, 0, -248, 1376 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EAC5C */
EntitySpawn g_yosyonkeCArea2Actors[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x00, 0, 19, 0, { 0, 128, 0, MESSAGE_YOSYONKE_C_HUSBAND_WENT_TO_ISLAND }, 256, 0, 96, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x00, 0, 58, 0, { 0, 128, 0, MESSAGE_YOSYONKE_C_SAVED_BY_LITTLE_GIRL }, 208, 0, -96, 1024 },
};
/* clang-format on */

/* 0x800EAC84 */
EntitySpawn g_yosyonkeCArea1Units[3] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 28, 0 }, -344, -16, 24, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 36, 0 }, -344, -16, -16, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 36, 0 }, -344, -8, -40, 0 },
};

/* 0x800EACC0 */
EntitySpawn g_yosyonkeCArea2Units[3] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 28, 0 }, 344, -14, 24, 0 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 44, 0 }, 358, -16, -12, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 36, 0 }, 334, -16, 0, 0 },
};

/* 0x800EB274 */
extern signed char g_quadrantDirections[5];

/* 0x800EB279 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_yosyonke_c_data[] = {
    {"DAT/ST0CT.BIN", (void *)&g_yosyonkeCStageAreaEvents, sizeof(g_yosyonkeCStageAreaEvents)},
    {"DAT/ST0CT.BIN", (void *)&g_yosyonkeCStageAreaSpawn, sizeof(g_yosyonkeCStageAreaSpawn)},
    {0},
};
