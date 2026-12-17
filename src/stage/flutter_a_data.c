#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flutter_area_doors.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_memory_card.h"
#include "map_render_settings.h"
#include "menu_data.h"
#include "menus.h"
#include "message_ids.h"
#include "player.h"
#include "save_game_menu_status.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_event_state.h"
#include "stage_spawner_data.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "weapon.h"

void UpdateTownsperson_FlutterA_TalkingNpc(Actor *self);
void UpdateLoopingAnimatedModel_FlutterA(Actor *self);
void UpdateWeaponDevelopmentPreview(Actor *self);
void UpdateFlutterBridgeProps(Model *self);
void PlayEventScene4(EventScene *scene);
void RunEventScene9(EventScene *scene);
void UpdateFlutterA_Bridge_Story0(StageEventState *state);
void FlutterA_DoNothing(void *unused);
void FlutterA_DoNothing2(void *unused);
void UpdateFlutterA_Bridge_Story1(StageEventState *state);
void UpdateFlutterA_Deck_Story1(StageEventState *state);
void RunDoorScene0(EventScene *scene);

/* 0x800EF8F4 */
ActorFunc g_flutterATownspersonTalkingNpcSubtypes[] = {
    UpdateTownsperson_FlutterA_TalkingNpc,
};

/* 0x800EF8F8 */
ActorFunc g_flutterALoopingAnimatedModelSubtypes[] = {
    UpdateLoopingAnimatedModel_FlutterA,
};

/* 0x800EF904 */
ActorFunc g_flutterAWeaponDevelopmentPreviewSubtypes[] = {
    UpdateWeaponDevelopmentPreview,
};

/* 0x800EFAA4 */
ModelFunc g_flutterAFlutterBridgePropsSubtypes[] = {
    UpdateFlutterBridgeProps,
};

/* 0x800EFCB8 */
EventSceneStepFunc g_flutterAEventScenes[] = {
    RunDoorScene0, 0, 0, 0, PlayEventScene4, 0, 0, 0, 0, RunEventScene9,
};

/* 0x800EFF40 */
Handler g_flutterAAreaScriptsStory0[] = {
    UpdateFlutterA_Bridge_Story0,
    FlutterA_DoNothing,
    FlutterA_DoNothing2,
};

/* 0x800EFF4C */
Handler g_flutterAAreaScriptsStory1[] = {
    UpdateFlutterA_Bridge_Story1,
    UpdateFlutterA_Deck_Story1,
    DoNothing,
};

extern ActorFunc g_flutterARollSubtypes[];
extern Handler g_flutterAAreaScriptsStory2To20[];

/* 0x800EF908 */
ActorFunc *g_flutterAActorTypes[102] = {
    0,
    g_flutterATownspersonTalkingNpcSubtypes,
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
    g_flutterALoopingAnimatedModelSubtypes,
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
    g_flutterARollSubtypes,
    0,
    0,
    0,
    0,
    g_flutterAWeaponDevelopmentPreviewSubtypes,
};

/* 0x800EFAA0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_flutterAEmptyModelSubtypes[1] = { 0 };

/* 0x800EFAA8 */
ModelFunc *g_flutterAModelTypes[2] = {
    g_flutterAEmptyModelSubtypes,        /* 0x00 */
    g_flutterAFlutterBridgePropsSubtypes /* 0x01 */
};

/* clang-format off */
/* 0x800EFB6C */
GroupSpawn g_flutterASpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800EFB84 */
GroupSpawn *g_flutterASpawnGroups[1] = { g_flutterASpawnGroup0 };

/* 0x800EFB88 */
SpawnTrigger g_flutterAAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EFF64 */
/* Area update functions, by story progress and then by area. */
Handler *g_flutterAAreaScripts[21] = {
    g_flutterAAreaScriptsStory0,     g_flutterAAreaScriptsStory1,     g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
    g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20, g_flutterAAreaScriptsStory2To20,
};

void UpdateRoll_Variant0(Actor *self);
void UpdateRoll_Variant1(Actor *self);
void UpdateFlutterA_Deck_Story2To20(void);
void UpdateFlutterA_Bridge_Story2To20(StageEventState *state);
void FlutterA_DoNothing3();

/* 0x800EF8FC */
ActorFunc g_flutterARollSubtypes[] = {
    UpdateRoll_Variant0,
    UpdateRoll_Variant1,
};

/* 0x800EFF58 */
Handler g_flutterAAreaScriptsStory2To20[] = {
    UpdateFlutterA_Bridge_Story2To20,
    UpdateFlutterA_Deck_Story2To20,
    FlutterA_DoNothing3,
};

extern AreaDoor g_flutterAArea0Doors[];
extern AreaDoor g_flutterAArea2Doors[];
extern EntitySpawn g_flutterAArea0Entities[];
extern EntitySpawn g_flutterAArea1Entities[];
extern EntitySpawn g_flutterAArea2Entities[];
/* 0x800EFB60 */
EntitySpawn *g_flutterAAreaEntities[3] = {
    g_flutterAArea0Entities,
    g_flutterAArea1Entities,
    g_flutterAArea2Entities,
};

/* 0x800EFB98 */
SpawnTrigger *g_flutterASpawnTriggers[3] = {
    g_flutterAAreas0To2SpawnTriggers,
    g_flutterAAreas0To2SpawnTriggers,
    g_flutterAAreas0To2SpawnTriggers,
};

/* 0x800EFCAC */
AreaDoor *g_flutterAAreaDoors[3] = {
    g_flutterAArea0Doors,
    (AreaDoor *)&g_flutterAArea1Doors,
    g_flutterAArea2Doors,
};

/* clang-format on */

void LoadGameMenu_Close(LoadGameMenu *menu);
void RunSaveGameCardPrompt(SaveGameMenu *menu, MainMemoryCardState *card);
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card);
void ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card);
void ChooseSaveGameSlot(LoadGameMenu *menu, MainMemoryCardState *card);
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card);

/* 0x800F1FC0 */
LoadGameMenuStep g_flutterASaveGameMenuSteps[7] = {
    { .menu = LoadGameMenu_Close },        { .menu = LoadGameMenu_Close },   { .withCard = RunSaveGameCardPrompt },
    { .withCard = RunSaveGameCardFormat }, { .withCard = ScanSaveGameCard }, { .withCard = ChooseSaveGameSlot },
    { .withCard = WriteSaveGame },
};

/* 0x800F1FDC */
CollisionShape g_flutterALoopingAnimatedModelCollisionShape = {
    -32, 32, -32, 32, -32, 32,
};

/* 0x800EFAB0 */
SceneObjectFunc g_flutterAObjectTypes[] = {
    0,
};

/* 0x800EFAB4 */
UnitFunc g_flutterAUnitTypes[] = {
    0,
};

/* 0x800EFAB8 */
SmallEntityFunc g_flutterASmallTypes[] = {
    0,
};

/* 0x800EFABC */
BackgroundLayerSettings **g_flutterABackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EFAC8 */
uint32_t *g_flutterABackdrops[] = {
    0,
    0,
    0,
};

/* 0x800EFAD4 */
EntitySpawn g_flutterAArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x47, 0, 0, 0, { 0, 0, 0, 0 }, 0, -104, -212, 0 },
    { LIST_END },
};

/* 0x800EFB10 */
EntitySpawn g_flutterAArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 192, -1, -384, 1024 },
    { LIST_END },
};

/* 0x800EFB38 */
EntitySpawn g_flutterAArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800EFBA4 */
AreaDoor g_flutterAArea0Doors[2] = {
    { 5, 4, 0, 0, MESSAGE_DOOR_LOCKED, 4, 1, { 264, 0, 544, 2048 }, { 128, 0, -448, 2048 } },
    { LIST_END },
};

/* 0x800EFBD4 */
FlutterArea1DoorList g_flutterAArea1Doors = {
    1,
    3,
    0,
    0,
    MESSAGE_DOOR_LOCKED,
    8,
    0,
    { 320, 0, -384, 3072 },
    { { 128, 250, 255, 251, 16, 0, 0, 12 } },
    { { 2, 0, 4, 0, MESSAGE_DOOR_LOCKED, 5, 0, { -64, 0, -256, 1024 }, { 352, 0, -128, 1024 } },
      { 3, 1, 4, 0, MESSAGE_DOOR_LOCKED, 5, 1, { -64, 0, 256, 1024 }, { 352, 0, -128, 1024 } },
      { 4, 2, 4, 0, MESSAGE_DOOR_LOCKED, 5, 2, { -64, 0, 768, 1024 }, { 352, 0, -128, 1024 } },
      { 5, 4, 0, 0, MESSAGE_DOOR_LOCKED, 4, 0, { 128, 0, -576, 0 }, { 264, -1, 320, 0 } },
      { 0, 0, 3, 0, MESSAGE_DOOR_LOCKED, 6, 0, { 240, 0, 944, 3072 }, { 768, -1, 768, 1024 } },
      { LIST_END } },
};

/* 0x800EFC7C */
AreaDoor g_flutterAArea2Doors[2] = {
    { 12, 5, 0, 0, MESSAGE_DOOR_LOCKED, 7, 1, { 128, 0, 448, 2048 }, { 128, 0, -352, 2048 } },
    { LIST_END },
};

/* 0x800EFCE0 */
AreaCamera g_flutterAAreaCameras[3] = {
    { 0, 2, 192, 160, 2048, 480, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 160, 2048, 480, 0 },
};

/* 0x800EFD04 */
MapTileTextures g_flutterAMapTileTextures = {
    { { 0x20, 0x00, 0x3F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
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

/* 0x800EFE04 */
uint32_t g_flutterAFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EFE84 */
MapRenderSettings g_flutterAAreaDrawSettings[3] = {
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
      0,
      13107,
      0,
      2,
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

/* 0x800EFEF0 */
const SceneVariantPair g_flutterAExitArrivals[10] = {
    { { 128, 250, 255, 251, 16, 0, 0, 12 } }, { { 0, 8, 143, 252, 0, 204, 0, 8 } },
    { { 0, 4, 255, 249, 128, 1, 0, 12 } },    { { 0, 24, 255, 255, 0, 21, 0, 4 } },
    { { 240, 248, 255, 247, 0, 253, 0, 4 } }, { { 0, 0, 127, 254, 0, 19, 0, 4 } },
    { { 0, 11, 224, 253, 0, 250, 0, 8 } },    { { 0, 8, 143, 252, 0, 205, 0, 8 } },
    { { 64, 0, 207, 253, 0, 247, 0, 4 } },    { { 64, 0, 255, 255, 0, 1, 0, 4 } },
};

/* clang-format off */
/* 0x800EFFE0 */
EntitySpawn g_flutterABridgeNpc[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_FLUTTER_A_DATA_TALK }, -144, -1, -96, 2048 },
};
/* clang-format on */

/* 0x800EFFF4 */
EntitySpawn g_flutterEvent4CSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x60, 1, 1, 0, { 0, 0, 0, 0 }, 176, -1, 32, 2048 },
};

/* 0x800F0008 */
EntitySpawn g_flutterEvent4CSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 701, -40, 39, 3072 },
};

/* 0x800F34EC */
extern WeaponUpgradeCosts g_crusherUpgradeCosts[3];

/* 0x800F3528 */
extern WeaponUpgradeCosts g_busterCannonUpgradeCosts[3];

/* 0x800F3564 */
extern WeaponUpgradeCosts g_hyperShellUpgradeCosts[3];

/* 0x800F35A0 */
extern WeaponUpgradeCosts g_homingMissileUpgradeCosts[3];

/* 0x800F35DC */
extern WeaponUpgradeCosts g_groundCrawlerUpgradeCosts[3];

/* 0x800F3618 */
extern WeaponUpgradeCosts g_vacuumArmUpgradeCosts[3];

/* 0x800F3654 */
extern WeaponUpgradeCosts g_reflectorArmUpgradeCosts[3];

/* 0x800F3690 */
extern WeaponUpgradeCosts g_shieldArmUpgradeCosts[3];

/* 0x800F36CC */
extern WeaponUpgradeCosts g_bladeArmUpgradeCosts[3];

/* 0x800F3708 */
extern WeaponUpgradeCosts g_shiningLaserUpgradeCosts[3];

/* 0x800F3744 */
extern WeaponUpgradeCosts g_machineGunArmUpgradeCosts[3];

/* 0x800F3780 */
extern WeaponUpgradeCosts g_spreadBusterUpgradeCosts[3];

/* 0x800F37BC */
extern WeaponUpgradeCosts g_aquaBlasterUpgradeCosts[3];

/* 0x800F37F8 */
extern WeaponUpgradeCosts g_hunterSeekerUpgradeCosts[3];

/* 0x800F3834 */
extern WeaponUpgradeCosts g_drillArmUpgradeCosts[3];

/* 0x800F3AD0 */
extern PaddedShortVector g_weaponPreviewInsetPoint;

/* 0x800F3BB4 */
extern signed char g_quadrantDirections[5];

/* 0x800F3BB9 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x800F3CD4 */
WeaponDevelopmentMenu g_flutterWeaponDevelopmentMenu = { 0 };

/* 0x800F3D0C - unused bytes after the menu, which its clears never reach */
uint8_t g_unusedFlutterWeaponDevelopmentMenuBytes[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_flutter_a_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_flutterALoopingAnimatedModelCollisionShape, sizeof(g_flutterALoopingAnimatedModelCollisionShape)},
    {"DAT/ST04T.BIN", (void *)&g_flutterASaveGameMenuSteps, sizeof(g_flutterASaveGameMenuSteps)},
    {"DAT/ST08T.BIN", (void *)&g_flutterASaveGameMenuSteps, sizeof(g_flutterASaveGameMenuSteps)},
    {0},
};
