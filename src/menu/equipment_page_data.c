#include "equipment_page_controllers.h"
#include "game_globals.h"
#include "menu_data.h"
#include "menu_drawing.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sub_screen_tables.h"

void RunBusterPartsMenu(SubScreenMenu *menu);
void ChangeEquippedBusterParts(SubScreenMenu *subScreen);
void ChangeBusterPartsSortOrder(SubScreenMenu *subScreen);
void SelectOriginalBusterPart(SubScreenMenu *menu);
void SelectNewBusterPart(SubScreenMenu *menu);

/* 0x801E2848 */
void (*g_busterPartsSteps[])(SubScreenMenu *menu) = {
    RunBusterPartsMenu, RunBusterPartsMenu, RunBusterPartsMenu, ChangeEquippedBusterParts, ChangeBusterPartsSortOrder,
};

/* 0x801E2860 */
void (*g_changeBusterPartSteps[6])(SubScreenMenu *menu) = {
    SelectOriginalBusterPart, SelectOriginalBusterPart, SelectOriginalBusterPart,
    SelectNewBusterPart,      SelectNewBusterPart,      SelectNewBusterPart,
};

/* 0x801E2994 */
SpecialWeaponModelSpot g_specialWeaponModelSpots[18] = {
    { 0, 0, 0, 0 },    { 0, 0, 0, 0 },    { 0, 0, 0, 0 },   { 0, 0, -264, 0 }, { 2, 12, 288, 0 },  { 0, 8, 200, 0 },
    { 0, 0, 336, 0 },  { 0, -8, 192, 0 }, { 0, 0, -64, 0 }, { 0, 10, 64, 0 },  { 0, -4, 0, 0 },    { 0, 0, -192, 0 },
    { 0, 0, -128, 0 }, { 0, 0, 0, 0 },    { 0, 0, 64, 0 },  { 0, 8, 0, 0 },    { 0, 10, -128, 0 }, { 0, 8, 64, 0 },
};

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

/* JP 0x801E2748 */
MenuChoice g_sortOrderChoicesJapanese[6] = {
    { .data = { .header = { 5, 3, 1, 0, 0, 0, 1 } } },
    { .data = { .icon = { 104, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 40 } } },
    { .data = { .icon = { 144, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 192, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 224, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};
/* 0x801E2748 */
MenuChoice g_sortOrderChoices[6] = {
    { .data = { .header = { 5, 3, 1, 0, 0, 0, 1 } } },
    { .data = { .icon = { 128, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 164, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 200, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 236, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};

/* 0x801E289C */
uint8_t g_sortMenuSteps[6] = { 3, 4, 5, 6, 7, 2 };

/* 0x801E28A4 - a 3 by 3 frame of 16 by 16 tiles */
RatingBarLabelSprite g_ratingBarLabelSprites[9] = {
    { 0, 0, 0x7F1120D0, 0x00100010 },  { 16, 0, 0x7F1120D8, 0x00100010 },  { 32, 0, 0x7F1120E0, 0x00100010 },
    { 0, 16, 0x7F1120D8, 0x00100010 }, { 16, 16, 0x7F1120D8, 0x00100010 }, { 32, 16, 0x7F1120D8, 0x00100010 },
    { 0, 32, 0x7F1130D0, 0x00100010 }, { 16, 32, 0x7F1130D8, 0x00100010 }, { 32, 32, 0x7F1130E0, 0x00100010 },
};

/* 0x801E2910 */
IconPlacement g_currentEquipmentIconSpots[16] = {
    { 8, 4, 0 },  { 8, 20, 0 }, { 8, 4, 2 }, { 8, 20, 3 },  { 8, 36, 4 }, { 8, 10, 1 },  { 8, 30, 1 }, { 8, 4, 1 },
    { 8, 20, 1 }, { 8, 36, 1 }, { 8, 4, 1 }, { 144, 4, 1 }, { 8, 4, 1 },  { 144, 4, 1 }, { 8, 20, 1 }, { 144, 20, 12 },
};

/* JP 0x801E2950 */
IconPlacement g_currentEquipmentTitleSpritesJapanese[5] = {
    { 192, 80, 56 }, { 192, 64, 64 }, { 192, 88, 48 }, { 192, 72, 56 }, { 168, 104, 88 },
};
/* 0x801E2950 */
IconPlacement g_currentEquipmentTitleSprites[5] = {
    { 192, 80, 64 }, { 192, 64, 64 }, { 184, 88, 72 }, { 192, 72, 64 }, { 168, 104, 88 },
};
