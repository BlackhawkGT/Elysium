#include "sub_screen_tables.h"
#include "menu_data.h"
#include "scalar_types.h"

extern uint8_t g_subScreenTabHelpMessages[];
extern MenuTreeNode g_mapPageMenuNodes[];
extern MenuTreeNode g_itemPageMenuNodes[];
extern MenuTreeNode g_equipmentPageMenuNodes[];
extern MenuTreeNode g_optionsPageMenuNodes[];

/* 0x8006C1E8 */
/* The pause screen's menu tree (MoveMenuCursor) with its 4 pages, whose nodes are in COMMON/SUBSCN.BIN. Each node
   points to its child nodes or to its help text. */
MenuTreeNode g_subScreenMenuTree[5] = {
    { 0, 0, 0, 5, g_subScreenTabHelpMessages },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_mapPageMenuNodes },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_itemPageMenuNodes },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_equipmentPageMenuNodes },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_optionsPageMenuNodes },
};

/* 0x801E2300 */
uint8_t g_armorStrengthLevels[12] = {
    0, 2, 1, 3, 2, 5, 0, 7, 0, 0, 0, 0,
};

/* 0x801E285C */
uint8_t g_busterPartsMenuSteps[4] = { 3, 4, 2, 0 };

/* The US aim choices sit four pixels lower. */
#if MML2_REGION_JP
#define AIM_CHOICE_Y 70
#else
#define AIM_CHOICE_Y 74
#endif

/* 0x801E3560 */
MenuChoice g_mainWeaponAimChoices[3] = {
    { .data = { .header = { 2, 3, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 136, AIM_CHOICE_Y, 0x7060, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 160, AIM_CHOICE_Y, 0x7078, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
};

/* 0x801E3584 */
MenuChoice g_specialWeaponAimChoices[3] = {
    { .data = { .header = { 2, 3, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 232, AIM_CHOICE_Y, 0x7060, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
    { .data = { .icon = { 256, AIM_CHOICE_Y, 0x7078, 0x7F12, ((uint32_t)16 << 16) | 24 } } },
};

/* 0x801E36A0 */
signed char g_weaponAimChoiceValues[4] = { 3, 4, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_equipment_page_2_data[] = {
    {"COMMON/SUBSCN.BIN", (void *)&g_armorStrengthLevels, sizeof(g_armorStrengthLevels)},
    {"COMMON/SUBSCN.BIN", (void *)&g_busterPartsMenuSteps, sizeof(g_busterPartsMenuSteps)},
    {"COMMON/SUBSCN.BIN", (void *)&g_mainWeaponAimChoices, sizeof(g_mainWeaponAimChoices)},
    {"COMMON/SUBSCN.BIN", (void *)&g_specialWeaponAimChoices, sizeof(g_specialWeaponAimChoices)},
    {"COMMON/SUBSCN.BIN", (void *)&g_weaponAimChoiceValues, sizeof(g_weaponAimChoiceValues)},
    {0},
};
