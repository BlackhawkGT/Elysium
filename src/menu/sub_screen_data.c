#include "sub_screen_tables.h"
#include "scalar_types.h"

/* Message files of the pause screen's help texts. */
extern uint8_t g_mapPageHelpMessages[];
extern uint8_t g_itemPageHelpMessages[];
extern uint8_t g_specialWeaponMenuHelpMessages[];
extern uint8_t g_bodyPartsMenuHelpMessages[];
extern uint8_t g_equipmentPageHelpMessages[];
extern uint8_t g_equipmentChoice1HelpMessages[];
extern uint8_t g_controlsMenuHelpMessages[];
extern uint8_t g_controlsChoiceHelpMessages[];
extern uint8_t g_displayPositionMenuMessages[];
extern uint8_t g_optionsChoice1HelpMessages[];
extern uint8_t g_optionsChoice3HelpMessages[];
extern uint8_t g_optionsChoice4HelpMessages[];
extern uint8_t g_optionsChoice5HelpMessages[];
extern uint32_t g_busterPartsSortMessages[];
extern uint32_t g_restoreDefaultsMessages[];

/* The choices drawn at the top of each page. */
extern MenuChoice g_mapPageChoices[];
extern MenuChoice g_itemPageChoices[];
extern MenuChoice g_equipmentPageChoices[];
extern MenuChoice g_optionsPageChoices[];

void RunBodyPartsMenu(SubScreenMenu *menu);
void ChangeEquippedBodyPart(SubScreenMenu *menu);

/* 0x801E11F8 - the map page's menu nodes */
MenuTreeNode g_mapPageMenuNodes[4] = {
    { 0, 0, 0, 4, g_mapPageHelpMessages },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
};

/* 0x801E13D4 */
MenuChoice *g_pageTitleChoices[4] = { g_mapPageChoices, g_itemPageChoices, g_equipmentPageChoices,
                                      g_optionsPageChoices };

/* 0x801E1EB4 - the item page's menu nodes */
MenuTreeNode g_itemPageMenuNodes[3] = {
    { 0, 1, 0, 3, g_itemPageHelpMessages },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 2, 0, 2, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 2, 0, 7, 0 },
};

/* 0x801E2650 - the menu nodes of the Buster parts list */
MenuTreeNode g_busterPartsMenuNodes[6] = {
    { 0, 1, 0, 5, g_busterPartsSortMessages },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 0, 0 },
};

/* 0x801E2680 - the menu nodes of the special weapon menu */
MenuTreeNode g_specialWeaponMenuNodes[3] = {
    { 0, 1, 0, 2, g_specialWeaponMenuHelpMessages },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 2, 0 },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 2, 0 },
};

/* 0x801E2698 - the menu nodes of the body parts menu */
MenuTreeNode g_bodyPartsMenuNodes[3] = {
    { 0, 1, 0, 2, g_bodyPartsMenuHelpMessages },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 0, 0, 3, 0 },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_busterPartsMenuNodes },
};

/* 0x801E26B0 - the equipment page's menu nodes */
MenuTreeNode g_equipmentPageMenuNodes[4] = {
    { 0, 0, 0, 4, g_equipmentPageHelpMessages },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_specialWeaponMenuNodes },
    { 0, 1, 0, 3, g_equipmentChoice1HelpMessages },
    { MENU_NODE_CHILDREN, 0, 0, 0, g_bodyPartsMenuNodes },
};

/* 0x801E282C */
void (*g_bodyPartsSteps[6])(SubScreenMenu *menu) = {
    RunBodyPartsMenu,       RunBodyPartsMenu,       RunBodyPartsMenu,
    ChangeEquippedBodyPart, ChangeEquippedBodyPart, ChangeEquippedBodyPart,
};

/* 0x801E3414 - the menu nodes of the controls settings */
MenuTreeNode g_controlsMenuNodes[3] = {
    { 0, 1, 0, 2, g_controlsMenuHelpMessages },
    { 0, 1, 0, 2, g_controlsChoiceHelpMessages },
    { 0, 1, 0, 2, g_controlsChoiceHelpMessages },
};

/* 0x801E342C - the menu nodes of the display settings */
MenuTreeNode g_displayMenuNodes[3] = {
    { 0, 1, 0, 2, g_volumeMessages },
    { MENU_NODE_RANGE, 1, 0, 17, 0 },
    { MENU_NODE_RANGE, 1, 0, 17, 0 },
};

/* 0x801E3444 - the options page's menu nodes. Only the Japanese version has the ruby text setting (choice 4). */
#if MML2_REGION_JP
MenuTreeNode g_optionsPageMenuNodes[10] = {
    { 0, 0, 0, 10, g_displayPositionMenuMessages },
#else
MenuTreeNode g_optionsPageMenuNodes[9] = {
    { 0, 0, 0, 9, g_displayPositionMenuMessages },
#endif
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 1, 0, 9, 0 }, { 0, 1, 0, 2, g_optionsChoice1HelpMessages },
    { MENU_NODE_CHILDREN, 1, 0, 0, g_controlsMenuNodes }, { 0, 1, 0, 2, g_optionsChoice3HelpMessages },
#if MML2_REGION_JP
    { 0, 1, 0, 2, g_optionsChoice4HelpMessages },
#endif
    { 0, 1, 0, 2, g_optionsChoice5HelpMessages },         { MENU_NODE_CHILDREN, 1, 0, 0, g_displayMenuNodes },
    { MENU_NODE_CHILDREN | MENU_NODE_RANGE, 1, 0, 0, 0 }, { 0, 1, 0, 0, g_restoreDefaultsMessages },
};

/* 0x801E1004 */
MenuChoice g_itemPageChoices[4] = {
    { .data = { .header = { 3, 1, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 80, 32, 0x4000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 136, 32, 0x5000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 192, 32, 0x6000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E1034 */
MenuChoice g_equipmentPageChoices[5] = {
    { .data = { .header = { 4, 1, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 19, 38, 0x4000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 58, 0x6000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 78, 0x5000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 98, 0x6030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

#if MML2_REGION_JP
/* 0x801E1070 */
MenuChoice g_optionsPageChoices[11] = {
    { .data = { .header = { 10, 1, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 19, 38, 0x4000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 54, 0x4030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 70, 0x4060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 86, 0x4090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 102, 0x40C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 118, 0x5000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 134, 0x5030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 150, 0x5060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 166, 0x5090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 182, 0x50C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};
#else
/* 0x801E1070 */
MenuChoice g_optionsPageChoices[10] = {
    { .data = { .header = { 9, 1, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 19, 38, 0x4000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 56, 0x4030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 74, 0x4060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 92, 0x4090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 110, 0x5000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 128, 0x5030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 146, 0x5060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 164, 0x5090, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 19, 182, 0x50C0, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};
#endif

/* 0x801E37B0 */
int16_t g_menuList[130] = { 0 };

/* 0x801E38B4 - unused bytes; nothing reads them in either version */
uint8_t g_unusedSubScreenBytes[5] = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_sub_screen_data[] = {
    {"COMMON/SUBSCN.BIN", &g_bodyPartsMenuNodes, sizeof(g_bodyPartsMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_busterPartsMenuNodes, sizeof(g_busterPartsMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_controlsMenuNodes, sizeof(g_controlsMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_displayMenuNodes, sizeof(g_displayMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_equipmentPageMenuNodes, sizeof(g_equipmentPageMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_itemPageMenuNodes, sizeof(g_itemPageMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_mapPageMenuNodes, sizeof(g_mapPageMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_menuList, sizeof(g_menuList)},
    {"COMMON/SUBSCN.BIN", &g_optionsPageMenuNodes, sizeof(g_optionsPageMenuNodes)},
    {"COMMON/SUBSCN.BIN", &g_specialWeaponMenuNodes, sizeof(g_specialWeaponMenuNodes)},
    {0},
};
