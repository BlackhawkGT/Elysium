#include "colors.h"
#include "entity_spawn.h"
#include "menu_data.h"
#include "menus.h"
#include "message_frame_data.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "scene_script.h"
#include "state_tables.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"

void WeaponDevelopmentMenu_BrowseCombineItems(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_CombineItems(struct EventScene *scene, WeaponDevelopmentMenu *menu);

/* 0x800F3A20 in DAT/ST04T.BIN */
WeaponDevelopmentMenuStep g_weaponDevelopmentMenuCombineSteps[] = {
    WeaponDevelopmentMenu_BrowseCombineItems,
    WeaponDevelopmentMenu_CombineItems,
};

/* 0x800F39FC in DAT/ST04T.BIN */
WeaponDevelopmentMenuStep g_weaponDevelopmentMenuPages[] = {
    WeaponDevelopmentMenu_PickOffer,
    WeaponDevelopmentMenu_RunCombinePage,
    WeaponDevelopmentMenu_RunWeaponListPage,
    WeaponDevelopmentMenu_RunUpgradePage,
};

extern WeaponUpgradeCosts g_crusherUpgradeCosts[];
extern WeaponUpgradeCosts g_busterCannonUpgradeCosts[];
extern WeaponUpgradeCosts g_hyperShellUpgradeCosts[];
extern WeaponUpgradeCosts g_homingMissileUpgradeCosts[];
extern WeaponUpgradeCosts g_groundCrawlerUpgradeCosts[];
extern WeaponUpgradeCosts g_vacuumArmUpgradeCosts[];
extern WeaponUpgradeCosts g_reflectorArmUpgradeCosts[];
extern WeaponUpgradeCosts g_shieldArmUpgradeCosts[];
extern WeaponUpgradeCosts g_bladeArmUpgradeCosts[];
extern WeaponUpgradeCosts g_shiningLaserUpgradeCosts[];
extern WeaponUpgradeCosts g_machineGunArmUpgradeCosts[];
extern WeaponUpgradeCosts g_spreadBusterUpgradeCosts[];
extern WeaponUpgradeCosts g_aquaBlasterUpgradeCosts[];
extern WeaponUpgradeCosts g_hunterSeekerUpgradeCosts[];
extern WeaponUpgradeCosts g_drillArmUpgradeCosts[];

/* 0x800F3870 in DAT/ST04T.BIN, DAT/ST1902T.BIN and DAT/ST19T.BIN */
WeaponUpgradeCosts *g_weaponUpgradeCosts[18] = {
    0,
    0,
    0,
    g_crusherUpgradeCosts,
    g_busterCannonUpgradeCosts,
    g_hyperShellUpgradeCosts,
    g_homingMissileUpgradeCosts,
    g_groundCrawlerUpgradeCosts,
    g_vacuumArmUpgradeCosts,
    g_reflectorArmUpgradeCosts,
    g_shieldArmUpgradeCosts,
    g_bladeArmUpgradeCosts,
    g_shiningLaserUpgradeCosts,
    g_machineGunArmUpgradeCosts,
    g_spreadBusterUpgradeCosts,
    g_aquaBlasterUpgradeCosts,
    g_hunterSeekerUpgradeCosts,
    g_drillArmUpgradeCosts,
};

/* 0x800E739C in DAT/ST04T.BIN */
MessageBorderColors g_bevelBoxBorderColors = { { COLOR_NEUTRAL, 0xF8F8F8, 0x606060 } };

/* 0x800F3A28 in DAT/ST04T.BIN */
signed char g_menuCursorSway[16] = {
    2, 2, 2, 1, 1, 0, -1, -1, -2, -2, -2, -1, -1, 0, 1, 1,
};

/* 0x800F3A38 in DAT/ST04T.BIN */
PaddedShortVector g_weaponPreviewPositions[19] = {
    { 0, 0, 0, 0 },     { 0, 0, 0, 0 },    { 0, 0, 0, 0 },     { 0, 4, 788, 0 },  { 0, 10, 1466, 0 },
    { 0, 8, 1160, 0 },  { 0, 0, 1432, 0 }, { 0, -8, 1192, 0 }, { 0, 0, 832, 0 },  { 0, 0, 1100, 0 },
    { 0, -4, 1062, 0 }, { 0, 0, 800, 0 },  { 0, 0, 976, 0 },   { 0, 0, 1096, 0 }, { 0, 4, 1160, 0 },
    { 0, 14, 1042, 0 }, { 0, 14, 944, 0 }, { 0, 8, 1200, 0 },  { 0, 0, 960, 0 },
};

/* 0x800F3AD8 */
EntitySpawn g_flutterWeaponDevelopmentSpawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 1, 0, { 0, 0, 1, 11 }, 160, -1, -49, 1232 },
};

/* 0x800F3AEC */
SceneWord g_flutterWeaponDevelopmentCameraScript[11] = {
    0, 0x22000000, 0x10000000, 0xFFD40000, 0xFF780000, 0xFFFC0000, 0x13000000, 0x4000000, 0x140000, 0, 0xFFFFFFFF,
};

/* 0x800DC698 in COMMON/GAME.BIN */
WeaponMaximumLevels g_weaponMaxLevels[15] = {
    { 3, 3, 0, 0, 3, { 0, 0, 0 } }, { 3, 3, 3, 0, 0, { 0, 0, 0 } }, { 3, 3, 3, 0, 3, { 0, 0, 0 } },
    { 3, 3, 3, 3, 3, { 0, 0, 0 } }, { 3, 3, 3, 3, 3, { 0, 0, 0 } }, { 0, 3, 3, 0, 3, { 0, 0, 0 } },
    { 3, 3, 3, 3, 0, { 0, 0, 0 } }, { 0, 3, 0, 0, 0, { 0, 0, 0 } }, { 3, 3, 3, 0, 0, { 0, 0, 0 } },
    { 3, 3, 3, 0, 0, { 0, 0, 0 } }, { 3, 3, 3, 3, 0, { 0, 0, 0 } }, { 3, 3, 3, 3, 1, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, { 0, 0, 0 } }, { 3, 3, 0, 0, 3, { 0, 0, 0 } }, { 3, 3, 0, 0, 0, { 0, 0, 0 } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_weapon_development_flutter_data[] = {
    {"COMMON/GAME.BIN", (void *)&g_weaponMaxLevels, sizeof(g_weaponMaxLevels)},
    {"DAT/ST04T.BIN", (void *)&g_bevelBoxBorderColors, sizeof(g_bevelBoxBorderColors)},
    {"DAT/ST04T.BIN", (void *)&g_flutterWeaponDevelopmentCameraScript, sizeof(g_flutterWeaponDevelopmentCameraScript)},
    {"DAT/ST04T.BIN", (void *)&g_flutterWeaponDevelopmentSpawn, sizeof(g_flutterWeaponDevelopmentSpawn)},
    {"DAT/ST04T.BIN", (void *)&g_menuCursorSway, sizeof(g_menuCursorSway)},
    {"DAT/ST04T.BIN", (void *)&g_weaponDevelopmentMenuCombineSteps, sizeof(g_weaponDevelopmentMenuCombineSteps)},
    {"DAT/ST04T.BIN", (void *)&g_weaponDevelopmentMenuPages, sizeof(g_weaponDevelopmentMenuPages)},
    {"DAT/ST04T.BIN", (void *)&g_weaponPreviewPositions, sizeof(g_weaponPreviewPositions)},
    {"DAT/ST04T.BIN", (void *)&g_weaponUpgradeCosts, sizeof(g_weaponUpgradeCosts)},
    {"DAT/ST1902T.BIN", (void *)&g_bevelBoxBorderColors, sizeof(g_bevelBoxBorderColors)},
    {"DAT/ST1902T.BIN", (void *)&g_menuCursorSway, sizeof(g_menuCursorSway)},
    {"DAT/ST1902T.BIN", (void *)&g_weaponDevelopmentMenuCombineSteps, sizeof(g_weaponDevelopmentMenuCombineSteps)},
    {"DAT/ST1902T.BIN", (void *)&g_weaponDevelopmentMenuPages, sizeof(g_weaponDevelopmentMenuPages)},
    {"DAT/ST1902T.BIN", (void *)&g_weaponPreviewPositions, sizeof(g_weaponPreviewPositions)},
    {"DAT/ST1902T.BIN", (void *)&g_weaponUpgradeCosts, sizeof(g_weaponUpgradeCosts)},
    {"DAT/ST19T.BIN", (void *)&g_bevelBoxBorderColors, sizeof(g_bevelBoxBorderColors)},
    {"DAT/ST19T.BIN", (void *)&g_menuCursorSway, sizeof(g_menuCursorSway)},
    {"DAT/ST19T.BIN", (void *)&g_weaponDevelopmentMenuCombineSteps, sizeof(g_weaponDevelopmentMenuCombineSteps)},
    {"DAT/ST19T.BIN", (void *)&g_weaponDevelopmentMenuPages, sizeof(g_weaponDevelopmentMenuPages)},
    {"DAT/ST19T.BIN", (void *)&g_weaponPreviewPositions, sizeof(g_weaponPreviewPositions)},
    {"DAT/ST19T.BIN", (void *)&g_weaponUpgradeCosts, sizeof(g_weaponUpgradeCosts)},
    {0},
};
