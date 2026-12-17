#include "background_layer_data.h"
#include "area_door.h"
#include "callbacks.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "handler_tables.h"
#include "player.h"
#include "ruminoa_stages.h"
#include "stage_tables.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "menu_data.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "shop_menu.h"

void UpdateTownsperson(Actor *self);
void UpdatePig(Actor *self);
void RunDoorScene0(EventScene *scene);
void RunDoorScene2(EventScene *scene);
void DoNothing();
void KeepDoorsUnlocked(StageEventState *state);
void UpdateRuminoaB_GuildOffice(StageEventState *state);
void UpdateRuminoaB_MastersRoom_Story6To8(StageEventState *state);
void RuminoaB_KeepDoorsUnlocked2(StageEventState *state);
void UpdateRuminoaB_MastersRoom_Story10To20(StageEventState *state);
void UpdateRuminoaB_Area3(StageEventState *state);
void RuminoaB_KeepDoorsUnlocked(StageEventState *state);

/* 0x800EF91C */
ActorFunc g_ruminoaBTownspersonSubtypes[1] = { UpdateTownsperson };

/* 0x800EF920 */
ActorFunc g_ruminoaBPigSubtypes[1] = { UpdatePig };

/* clang-format off */
/* 0x800EF924 */
ActorFunc *g_ruminoaBActorTypes[32] = {
    /* 0x00 */ g_ruminoaBTownspersonSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, g_ruminoaBPigSubtypes, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800EF9A4 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ruminoaBEmptyModelSubtypes[1] = { 0 };

/* clang-format off */
/* 0x800EF9A8 */
ModelFunc *g_ruminoaBModelTypes[32] = {
    /* 0x00 */ g_ruminoaBEmptyModelSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800EFB10 */
/* clang-format off */
EntitySpawn g_ruminoaBArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },      0, -1,   0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 66, 0, { 0, 138, 0, MESSAGE_RUMINOA_B_OPEN_SHOP }, 320, -1, -64, 1024 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFB4C */
/* clang-format off */
EntitySpawn g_ruminoaBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },      0, -1,   0,   0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 49, 0, { 0, 136, 0, MESSAGE_RUMINOA_B_GUILD_RECEPTIONIST_TALK }, 256, -1, 256, 512 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFB88 */
EntitySpawn g_ruminoaBArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800EFBB0 */
/* clang-format off */
EntitySpawn g_ruminoaBArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     0, -1, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x00, 0, 34, 0, { 0, 128, 0, MESSAGE_RUMINOA_B_WANTS_A_PIG }, 48, -1, 0, 2048 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFBEC */
EntitySpawn g_ruminoaBArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800EFC14 */
EntitySpawn *g_ruminoaBAreaEntities[5] = {
    g_ruminoaBArea0Entities, g_ruminoaBArea1Entities, g_ruminoaBArea2Entities,
    g_ruminoaBArea3Entities, g_ruminoaBArea4Entities,
};

/* 0x800EFC28 */
GroupSpawn g_ruminoaBSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EFC40 */
GroupSpawn *g_ruminoaBSpawnGroups[1] = {
    g_ruminoaBSpawnGroup0,
};

/* 0x800EFC44 */
SpawnTrigger g_ruminoaBAreas0To4SpawnTriggers[2] = {
    { 0, 0, 0, 0x00, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EFC54 */
SpawnTrigger *g_ruminoaBSpawnTriggers[5] = {
    g_ruminoaBAreas0To4SpawnTriggers, g_ruminoaBAreas0To4SpawnTriggers, g_ruminoaBAreas0To4SpawnTriggers,
    g_ruminoaBAreas0To4SpawnTriggers, g_ruminoaBAreas0To4SpawnTriggers,
};

/* 0x800EFC68 */
/* clang-format off */
AreaDoor g_ruminoaBArea0Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { 528, 0, 304, 3072 }, { -1408, 0, 720, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFC98 */
/* clang-format off */
AreaDoor g_ruminoaBArea1Doors[4] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, {  -80, 0, -704, 0 }, {    0, 0,  1280, 0 } },
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1B, 2, {  704, 0, -384, 3072 }, { -256, 0,     0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x4D, 0, { -384, 0,  680, 2048 }, {    0, 0, -1024, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFCF8 */
/* clang-format off */
AreaDoor g_ruminoaBArea2Doors[2] = {
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x1B, 1, { -448, 0, 0, 1024 }, { 512, 0, -384, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFD28 */
/* clang-format off */
AreaDoor g_ruminoaBArea3Doors[2] = {
    { 0x00, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { 96, 0, 448, 2048 }, { -704, 0, -1408, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFD58 */
/* clang-format off */
AreaDoor g_ruminoaBArea4Doors[2] = {
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x19, 1, { -224, 0, 448, 2048 }, { 704, 0, -1408, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFD88 */
AreaDoor *g_ruminoaBAreaDoors[5] = {
    g_ruminoaBArea0Doors, g_ruminoaBArea1Doors, g_ruminoaBArea2Doors, g_ruminoaBArea3Doors, g_ruminoaBArea4Doors,
};

/* clang-format off */
/* 0x800EFD9C */
EventSceneStepFunc g_ruminoaBEventScenes[16] = {
    /* 0x00 */ RunDoorScene0, 0, RunDoorScene2, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0
};
/* clang-format on */

/* 0x800F004C */
StageAreaUpdate g_ruminoaBAreaUpdatesStory6To8[5] = {
    KeepDoorsUnlocked,    UpdateRuminoaB_GuildOffice, UpdateRuminoaB_MastersRoom_Story6To8,
    UpdateRuminoaB_Area3, RuminoaB_KeepDoorsUnlocked,
};

/* 0x800F0060 */
StageAreaUpdate g_ruminoaBAreaUpdatesStory9[5] = {
    KeepDoorsUnlocked,    UpdateRuminoaB_GuildOffice, RuminoaB_KeepDoorsUnlocked2,
    UpdateRuminoaB_Area3, RuminoaB_KeepDoorsUnlocked,
};

/* 0x800F0074 */
StageAreaUpdate g_ruminoaBAreaUpdatesStory10To20[5] = {
    KeepDoorsUnlocked,    UpdateRuminoaB_GuildOffice, UpdateRuminoaB_MastersRoom_Story10To20,
    UpdateRuminoaB_Area3, RuminoaB_KeepDoorsUnlocked,
};

/* 0x800F0088 */
StageAreaUpdate g_ruminoaBAreaUpdatesStory0To5[5] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800F009C */
StageAreaUpdate *g_ruminoaBAreaUpdates[21] = {
    g_ruminoaBAreaUpdatesStory0To5,   g_ruminoaBAreaUpdatesStory0To5,   g_ruminoaBAreaUpdatesStory0To5,
    g_ruminoaBAreaUpdatesStory0To5,   g_ruminoaBAreaUpdatesStory0To5,   g_ruminoaBAreaUpdatesStory0To5,
    g_ruminoaBAreaUpdatesStory6To8,   g_ruminoaBAreaUpdatesStory6To8,   g_ruminoaBAreaUpdatesStory6To8,
    g_ruminoaBAreaUpdatesStory9,      g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20,
    g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20,
    g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20,
    g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20, g_ruminoaBAreaUpdatesStory10To20,
};

/* 0x800EFAE8 */
BackgroundLayerSettings **g_ruminoaBBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EFAFC */
uint32_t *g_ruminoaBBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x800EFDDC */
AreaCamera g_ruminoaBAreaCameras[5] = {
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 208, 384, 2048, 368, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 }, { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EFE18 */
MapTileTextures g_ruminoaBMapTileTextures = {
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

/* 0x800EFF18 */
uint32_t g_ruminoaBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EFF98 */
MapRenderSettings g_ruminoaBAreaDrawSettings[5] = {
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

/* 0x800F1F40 */
extern signed char g_quadrantDirections[5];

/* 0x800F1F45 - unused bytes */
#if MML2_REGION_JP
uint8_t g_ruminoaBQuadrantDirectionsPadding = 0;
uint16_t g_ruminoaBQuadrantDirectionsPadding2 = 0;
#else
uint8_t g_ruminoaBQuadrantDirectionsPadding = 0x12;
uint16_t g_ruminoaBQuadrantDirectionsPadding2 = 0x0002;
#endif

/* 0x800F1FA0 */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x800F2008 */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x800F20D0 */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x800F2158 */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x800F2168 */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x800F2190 */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* 0x800F23B0 */
extern ShopMenu g_shopMenu;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_ruminoa_b_data[] = {
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBActorTypes, sizeof(g_ruminoaBActorTypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea0Doors, sizeof(g_ruminoaBArea0Doors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea0Entities, sizeof(g_ruminoaBArea0Entities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea1Doors, sizeof(g_ruminoaBArea1Doors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea1Entities, sizeof(g_ruminoaBArea1Entities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea2Doors, sizeof(g_ruminoaBArea2Doors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea2Entities, sizeof(g_ruminoaBArea2Entities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea3Doors, sizeof(g_ruminoaBArea3Doors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea3Entities, sizeof(g_ruminoaBArea3Entities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea4Doors, sizeof(g_ruminoaBArea4Doors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBArea4Entities, sizeof(g_ruminoaBArea4Entities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaCameras, sizeof(g_ruminoaBAreaCameras)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaDoors, sizeof(g_ruminoaBAreaDoors)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaDrawSettings, sizeof(g_ruminoaBAreaDrawSettings)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaEntities, sizeof(g_ruminoaBAreaEntities)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaUpdates, sizeof(g_ruminoaBAreaUpdates)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaUpdatesStory0To5, sizeof(g_ruminoaBAreaUpdatesStory0To5)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaUpdatesStory10To20, sizeof(g_ruminoaBAreaUpdatesStory10To20)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaUpdatesStory6To8, sizeof(g_ruminoaBAreaUpdatesStory6To8)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreaUpdatesStory9, sizeof(g_ruminoaBAreaUpdatesStory9)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBAreas0To4SpawnTriggers, sizeof(g_ruminoaBAreas0To4SpawnTriggers)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBBackdrops, sizeof(g_ruminoaBBackdrops)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBBackgroundLayers, sizeof(g_ruminoaBBackgroundLayers)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBEmptyModelSubtypes, sizeof(g_ruminoaBEmptyModelSubtypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBEventScenes, sizeof(g_ruminoaBEventScenes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBFogLevels, sizeof(g_ruminoaBFogLevels)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBMapTileTextures, sizeof(g_ruminoaBMapTileTextures)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBModelTypes, sizeof(g_ruminoaBModelTypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBPigSubtypes, sizeof(g_ruminoaBPigSubtypes)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBQuadrantDirectionsPadding, sizeof(g_ruminoaBQuadrantDirectionsPadding)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBQuadrantDirectionsPadding2, sizeof(g_ruminoaBQuadrantDirectionsPadding2)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBSpawnGroup0, sizeof(g_ruminoaBSpawnGroup0)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBSpawnGroups, sizeof(g_ruminoaBSpawnGroups)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBSpawnTriggers, sizeof(g_ruminoaBSpawnTriggers)},
    {"DAT/ST1B01T.BIN", (void *)&g_ruminoaBTownspersonSubtypes, sizeof(g_ruminoaBTownspersonSubtypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBActorTypes, sizeof(g_ruminoaBActorTypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea0Doors, sizeof(g_ruminoaBArea0Doors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea0Entities, sizeof(g_ruminoaBArea0Entities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea1Doors, sizeof(g_ruminoaBArea1Doors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea1Entities, sizeof(g_ruminoaBArea1Entities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea2Doors, sizeof(g_ruminoaBArea2Doors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea2Entities, sizeof(g_ruminoaBArea2Entities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea3Doors, sizeof(g_ruminoaBArea3Doors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea3Entities, sizeof(g_ruminoaBArea3Entities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea4Doors, sizeof(g_ruminoaBArea4Doors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBArea4Entities, sizeof(g_ruminoaBArea4Entities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaCameras, sizeof(g_ruminoaBAreaCameras)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaDoors, sizeof(g_ruminoaBAreaDoors)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaDrawSettings, sizeof(g_ruminoaBAreaDrawSettings)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaEntities, sizeof(g_ruminoaBAreaEntities)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaUpdates, sizeof(g_ruminoaBAreaUpdates)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaUpdatesStory0To5, sizeof(g_ruminoaBAreaUpdatesStory0To5)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaUpdatesStory10To20, sizeof(g_ruminoaBAreaUpdatesStory10To20)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaUpdatesStory6To8, sizeof(g_ruminoaBAreaUpdatesStory6To8)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreaUpdatesStory9, sizeof(g_ruminoaBAreaUpdatesStory9)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBAreas0To4SpawnTriggers, sizeof(g_ruminoaBAreas0To4SpawnTriggers)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBBackdrops, sizeof(g_ruminoaBBackdrops)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBBackgroundLayers, sizeof(g_ruminoaBBackgroundLayers)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBEmptyModelSubtypes, sizeof(g_ruminoaBEmptyModelSubtypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBEventScenes, sizeof(g_ruminoaBEventScenes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBFogLevels, sizeof(g_ruminoaBFogLevels)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBMapTileTextures, sizeof(g_ruminoaBMapTileTextures)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBModelTypes, sizeof(g_ruminoaBModelTypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBPigSubtypes, sizeof(g_ruminoaBPigSubtypes)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBQuadrantDirectionsPadding, sizeof(g_ruminoaBQuadrantDirectionsPadding)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBQuadrantDirectionsPadding2, sizeof(g_ruminoaBQuadrantDirectionsPadding2)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBSpawnGroup0, sizeof(g_ruminoaBSpawnGroup0)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBSpawnGroups, sizeof(g_ruminoaBSpawnGroups)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBSpawnTriggers, sizeof(g_ruminoaBSpawnTriggers)},
    {"DAT/ST1BT.BIN", (void *)&g_ruminoaBTownspersonSubtypes, sizeof(g_ruminoaBTownspersonSubtypes)},
    {0},
};
