#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"
#include "weapon_development_weapon_list.h"

/* 0x800F38B8 in DAT/ST04T.BIN */
ItemCombination g_itemCombinations[27] = {
    { 0x383, 0x429, 0x42A, 0, 0, 0x3A, 0x3B },
    { 0x384, 0x421, 0x423, 0, 0, 0x34, 0x35 },
    { 0x385, 0x431, 0x432, 0, 0, 0x40, 0x41 },
    { 0x386, 0x41C, 0x41E, 0, 0, 0x30, 0x31 },
    { 0x387, 0x41A, 0x41B, 0, 0, 0x2E, 0x2F },
    { 0x388, 0x414, 0x415, 0, 0, 0x28, 0x29 },
    { 0x389, 0x41F, 0x420, 0, 0, 0x32, 0x33 },
    { 0x38A, 0x42E, 0x430, 0, 0, 0x3E, 0x3F },
    { 0x38B, 0x42B, 0x42D, 0, 0, 0x3C, 0x3D },
    { 0x38C, 0x424, 0x425, 0, 0, 0x36, 0x37 },
    { 0x38D, 0x416, 0x417, 0, 0, 0x2A, 0x2B },
    { 0x38E, 0x426, 0x428, 0, 0, 0x38, 0x39 },
    { 0x390, 0x433, 0x435, 0, 0, 0x42, 0x43 },
    { 0x391, 0x418, 0x419, 0, 0, 0x2C, 0x2D },
    { 0x3C9, 0x409, 0x40A, 3, 0, 0x10, 0x10 },
    { 0x3CA, 0x40B, -1, 1, 0, 0, 0 },
    { 0x3CB, 0x40C, -1, 1, 0, 0, 0 },
    { 0x3CC, 0x40D, -1, 1, 0, 0, 0 },
    { 0x3CD, 0x40E, -1, 1, 0, 0, 0 },
    { 0x41E, 0x41D, -1, 2, 0, 0x44, 0 },
    { 0x423, 0x422, -1, 2, 0, 0x45, 0 },
    { 0x428, 0x427, -1, 2, 0, 0x46, 0 },
    { 0x42D, 0x42C, -1, 2, 0, 0x47, 0 },
    { 0x430, 0x42F, -1, 2, 0, 0x48, 0 },
    { 0x435, 0x434, -1, 2, 0, 0x49, 0 },
    { 0x3D9, 0x408, -1, 1, 0, 0, 0 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

/* 0x800F3D14 in DAT/ST04T.BIN */
short g_weaponDevelopmentItems[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80101944 */
SceneWord g_defensePlatformCWeaponDevelopmentCameraScript[11] = {
    0, 0x22000000, 0x10000000, 0xFF2C0000, 0xF7760000, 0xFA4A0000, 0x13000000, 0x8000000, 0x140000, 0, 0xFFFFFFFF,
};

void RunSkippableEventTimeline(EventScene *scene);
void StartDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);
void FinishDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);

/* 0x80101988 */
EventSceneStepFunc g_defensePlatformCWeaponDevelopmentEventSteps[] = {
    StartDefensePlatformCWeaponDevelopmentEvent,
    RunSkippableEventTimeline,
    FinishDefensePlatformCWeaponDevelopmentEvent,
};

/* 0x80101994 */
EntitySpawn g_ninoEvent32Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -14336, 8192, 0 },
};

/* 0x80101F94 */
WeaponDevelopmentMenu g_defensePlatformCWeaponDevelopmentMenu = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_weapon_development_defense_platform_data[] = {
    {"DAT/ST04T.BIN", &g_weaponDevelopmentItems, sizeof(g_weaponDevelopmentItems)},
    {"DAT/ST1902T.BIN", &g_defensePlatformCWeaponDevelopmentMenu, sizeof(g_defensePlatformCWeaponDevelopmentMenu)},
    {"DAT/ST1902T.BIN", &g_weaponDevelopmentItems, sizeof(g_weaponDevelopmentItems)},
    {"DAT/ST19T.BIN", &g_defensePlatformCWeaponDevelopmentMenu, sizeof(g_defensePlatformCWeaponDevelopmentMenu)},
    {"DAT/ST19T.BIN", &g_weaponDevelopmentItems, sizeof(g_weaponDevelopmentItems)},
    {0},
};
