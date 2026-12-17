#include "background_layer_data.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "player.h"
#include "ruminoa_stages.h"
#include "stage_tables.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "menu_data.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "shop_menu.h"

void UpdateTownsperson(Actor *self);
void UpdateRuminoaShopProps(Model *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);

/* 0x800ED8E0 */
ActorFunc g_ruminoaATownspersonSubtypes[1] = { UpdateTownsperson };

/* clang-format off */
/* 0x800ED8E4 */
ActorFunc *g_ruminoaAActorTypes[32] = {
    /* 0x00 */ g_ruminoaATownspersonSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800ED964 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ruminoaAEmptyModelSubtypes[1] = { 0 };

/* 0x800ED968 */
ModelFunc g_ruminoaAShopPropsSubtypes[1] = { UpdateRuminoaShopProps };

/* clang-format off */
/* 0x800ED96C */
ModelFunc *g_ruminoaAModelTypes[32] = {
    /* 0x00 */ g_ruminoaAEmptyModelSubtypes, g_ruminoaAShopPropsSubtypes, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800EDABC */
/* clang-format off */
EntitySpawn g_ruminoaAArea0Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },       0,   -1,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0,  2, 0, { 0, 128, 0, MESSAGE_RUMINOA_A_HUNGRY_KID_TALK },   16,   -1, -304, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 47, 0, { 1, 128, 1, MESSAGE_RUMINOA_A_DINER_TALK }, -272,   -1, -304, 2560 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 41, 0, { 2, 128, 2, MESSAGE_RUMINOA_A_COWARD_TALK },  352,   -1, -128,  512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0,  7, 0, { 3, 136, 3, MESSAGE_RUMINOA_A_COOK_TALK }, -448,   -1,  352,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0,  0, 0, { 0, 0, 0, 0 },    -256, -448, -128,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0,  1, 0, { 0, 0, 0, 0 },     512, -512,    0, 3072 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EDB5C */
/* clang-format off */
EntitySpawn g_ruminoaAArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },       0, -1,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 35, 0, { 0, 138, 0, MESSAGE_RUMINOA_A_OPEN_SECOND_SHOP }, -256, -1, -160, 2048 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EDB98 */
EntitySpawn *g_ruminoaAAreaEntities[2] = {
    g_ruminoaAArea0Entities,
    g_ruminoaAArea1Entities,
};

/* 0x800EDBA0 */
GroupSpawn g_ruminoaASpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EDBB8 */
GroupSpawn *g_ruminoaASpawnGroups[1] = {
    g_ruminoaASpawnGroup0,
};

/* 0x800EDBBC */
SpawnTrigger g_ruminoaAAreas0To1SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EDBCC */
SpawnTrigger *g_ruminoaASpawnTriggers[2] = {
    g_ruminoaAAreas0To1SpawnTriggers,
    g_ruminoaAAreas0To1SpawnTriggers,
};

/* 0x800EDBD4 */
/* clang-format off */
AreaDoor g_ruminoaAArea0Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { -832, 0, -80, 1024 }, { 1024, 0, 256, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EDC04 */
/* clang-format off */
AreaDoor g_ruminoaAArea1Doors[2] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { 448, 0, 0, 3072 }, { -1344, 0, -704, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EDC34 */
AreaDoor *g_ruminoaAAreaDoors[2] = {
    g_ruminoaAArea0Doors,
    g_ruminoaAArea1Doors,
};

/* clang-format off */
/* 0x800EDC3C */
EventSceneStepFunc g_ruminoaAEventScenes[16] = {
    /* 0x00 */ RunDoorScene0, 0, RunDoorScene2, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800ED9EC in DAT/ST1A01T.BIN */
SceneObjectFunc g_ruminoaAObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EDA2C in DAT/ST1A01T.BIN */
UnitFunc g_ruminoaAUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EDA6C in DAT/ST1A01T.BIN */
SmallEntityFunc g_ruminoaASmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EDAAC */
BackgroundLayerSettings **g_ruminoaABackgroundLayers[] = {
    0,
    0,
};

/* 0x800EDAB4 */
uint32_t *g_ruminoaABackdrops[] = {
    0,
    0,
};

/* 0x800EDC7C */
AreaCamera g_ruminoaAAreaCameras[2] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EDC94 */
MapTileTextures g_ruminoaAMapTileTextures = {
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

/* 0x800EDD94 */
uint32_t g_ruminoaAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EDE14 */
MapRenderSettings g_ruminoaAAreaDrawSettings[2] = {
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

/* 0x800EFBF8 */
extern signed char g_quadrantDirections[5];

/* 0x800EFBFD - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800EFC58 */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x800EFCC0 */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x800EFD88 */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x800EFE10 */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x800EFE20 */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x800EFE48 */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* 0x800F0068 */
extern ShopMenu g_shopMenu;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_ruminoa_a_data[] = {
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAActorTypes, sizeof(g_ruminoaAActorTypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAArea0Doors, sizeof(g_ruminoaAArea0Doors)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAArea0Entities, sizeof(g_ruminoaAArea0Entities)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAArea1Doors, sizeof(g_ruminoaAArea1Doors)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAArea1Entities, sizeof(g_ruminoaAArea1Entities)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAAreaCameras, sizeof(g_ruminoaAAreaCameras)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAAreaDoors, sizeof(g_ruminoaAAreaDoors)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAAreaDrawSettings, sizeof(g_ruminoaAAreaDrawSettings)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAAreaEntities, sizeof(g_ruminoaAAreaEntities)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAAreas0To1SpawnTriggers, sizeof(g_ruminoaAAreas0To1SpawnTriggers)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaABackdrops, sizeof(g_ruminoaABackdrops)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaABackgroundLayers, sizeof(g_ruminoaABackgroundLayers)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAEmptyModelSubtypes, sizeof(g_ruminoaAEmptyModelSubtypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAEventScenes, sizeof(g_ruminoaAEventScenes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAFogLevels, sizeof(g_ruminoaAFogLevels)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAMapTileTextures, sizeof(g_ruminoaAMapTileTextures)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAModelTypes, sizeof(g_ruminoaAModelTypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAObjectTypes, sizeof(g_ruminoaAObjectTypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAShopPropsSubtypes, sizeof(g_ruminoaAShopPropsSubtypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaASmallTypes, sizeof(g_ruminoaASmallTypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaASpawnGroup0, sizeof(g_ruminoaASpawnGroup0)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaASpawnGroups, sizeof(g_ruminoaASpawnGroups)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaASpawnTriggers, sizeof(g_ruminoaASpawnTriggers)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaATownspersonSubtypes, sizeof(g_ruminoaATownspersonSubtypes)},
    {"DAT/ST1A01T.BIN", (void *)&g_ruminoaAUnitTypes, sizeof(g_ruminoaAUnitTypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAActorTypes, sizeof(g_ruminoaAActorTypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAArea0Doors, sizeof(g_ruminoaAArea0Doors)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAArea0Entities, sizeof(g_ruminoaAArea0Entities)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAArea1Doors, sizeof(g_ruminoaAArea1Doors)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAArea1Entities, sizeof(g_ruminoaAArea1Entities)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAAreaCameras, sizeof(g_ruminoaAAreaCameras)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAAreaDoors, sizeof(g_ruminoaAAreaDoors)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAAreaDrawSettings, sizeof(g_ruminoaAAreaDrawSettings)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAAreaEntities, sizeof(g_ruminoaAAreaEntities)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAAreas0To1SpawnTriggers, sizeof(g_ruminoaAAreas0To1SpawnTriggers)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaABackdrops, sizeof(g_ruminoaABackdrops)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaABackgroundLayers, sizeof(g_ruminoaABackgroundLayers)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAEmptyModelSubtypes, sizeof(g_ruminoaAEmptyModelSubtypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAEventScenes, sizeof(g_ruminoaAEventScenes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAFogLevels, sizeof(g_ruminoaAFogLevels)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAMapTileTextures, sizeof(g_ruminoaAMapTileTextures)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAModelTypes, sizeof(g_ruminoaAModelTypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAObjectTypes, sizeof(g_ruminoaAObjectTypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAShopPropsSubtypes, sizeof(g_ruminoaAShopPropsSubtypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaASmallTypes, sizeof(g_ruminoaASmallTypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaASpawnGroup0, sizeof(g_ruminoaASpawnGroup0)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaASpawnGroups, sizeof(g_ruminoaASpawnGroups)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaASpawnTriggers, sizeof(g_ruminoaASpawnTriggers)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaATownspersonSubtypes, sizeof(g_ruminoaATownspersonSubtypes)},
    {"DAT/ST1AT.BIN", (void *)&g_ruminoaAUnitTypes, sizeof(g_ruminoaAUnitTypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaAObjectTypes, sizeof(g_ruminoaAObjectTypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaASmallTypes, sizeof(g_ruminoaASmallTypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaAUnitTypes, sizeof(g_ruminoaAUnitTypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaAObjectTypes, sizeof(g_ruminoaAObjectTypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaASmallTypes, sizeof(g_ruminoaASmallTypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaAUnitTypes, sizeof(g_ruminoaAUnitTypes)},
    {0},
};
