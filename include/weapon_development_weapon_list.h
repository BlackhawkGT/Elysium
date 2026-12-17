#ifndef MML2_WEAPON_DEVELOPMENT_WEAPON_LIST_H
#define MML2_WEAPON_DEVELOPMENT_WEAPON_LIST_H

#include "menus.h"
#include "state_tables.h"

typedef struct ItemCombination {
    int16_t result;
    int16_t firstItem;
    int16_t secondItem;
    uint8_t kind;
    uint8_t unused;
    int16_t messageForSecond;
    int16_t messageForFirst;
} ItemCombination;

typedef void (*WeaponDevelopmentMenuStep)(struct EventScene *scene, WeaponDevelopmentMenu *menu);
extern WeaponDevelopmentMenuStep g_weaponDevelopmentMenuPages[4];
extern WeaponDevelopmentMenuStep g_weaponDevelopmentMenuWeaponListSteps[2];
extern WeaponDevelopmentMenuStep g_weaponDevelopmentMenuCombineSteps[];
extern WeaponDevelopmentMenuStep g_weaponDevelopmentMenuUpgradeSteps[3];
extern ItemCombination g_itemCombinations[];
extern signed char g_menuCursorSway[16];
void WeaponDevelopmentMenu_BrowseWeapons(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_CombineItems(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_ReadChoice(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_BrowseUpgrades(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_ChooseUpgradeLevel(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_BuyUpgrade(struct EventScene *unused, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_RunUpgradePage(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_PickOffer(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_RunCombinePage(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_RunWeaponListPage(struct EventScene *scene, WeaponDevelopmentMenu *menu);
void WeaponDevelopmentMenu_DrawItemList(WeaponDevelopmentMenu *menu, int x, int y, int rows, int flags);
int UpdateListCursorInput(WeaponDevelopmentMenu *list);
void DrawMenuListScrollBar(WeaponDevelopmentMenu *list, short x, short y);
void WeaponDevelopmentMenu_DrawWeaponStats(WeaponDevelopmentMenu *menu, short x, short y, short item, int flags);

#endif
