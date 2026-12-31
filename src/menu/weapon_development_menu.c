#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "items.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_ids.h"
#include "message_window.h"
#include "player_equipment_levels.h"
#include "player_struct.h"
#include "player_views.h"
#include "quiz.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"

int GetWeaponUpgradeCost(const void *unused, int weapon, int stat);

/* 0x800EB5C4 */
void WeaponDevelopmentMenu_ChooseUpgradeLevel(struct EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int openResult;
    uint32_t choice;
    uint32_t *windowFlags;
    uint32_t flags;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            menu->upgradeStat = 0;
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            ResetMessageBox(0, 0);
            ResetMessageBox(4, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            openResult = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_STAT_MENU);
            windowFlags = &g_messageBoxes[4].flags;
            flags = *windowFlags & ~MSGWIN_CHOICE_MASK;
            *windowFlags = flags | ((uint32_t)(signed char)menu->upgradeStat * 256 & MSGWIN_CHOICE_MASK);
            if (openResult == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            openResult = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_STAT);
            if (openResult == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 4:
            menu->upgradeStat = (g_messageBox4Flags & MSGWIN_CHOICE_MASK) >> 8;
            if ((GetMessageBoxStatus(4) & 4) != 0) {
                choice = g_messageGlobalFlagsUpper16;
                switch (choice & 0xf) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        menu->upgradeStat = (uint8_t)choice & 0xf;
                        menu->progress.menu.pageStep = 2;
                        menu->progress.menu.phases.bytes.phase = 0;
                        break;
                    case 5:
                    case 6:
                        menu->progress.menu.phases.bytes.phase = 10;
                        break;
                }
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(4, 0);
            menu->progress.menu.pageStep = 0;
            menu->progress.menu.phases.bytes.phase = 2;
            break;
    }
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem,
                                          (signed char)menu->upgradeStat | WEAPON_STATS_PREVIEW);
}

/* 0x800EB784 */
void WeaponDevelopmentMenu_BuyUpgrade(struct EventScene *unused, WeaponDevelopmentMenu *menu)
{
    int weapon;
    int opened;
    WeaponLevels *levels;
    Player *player = &g_player;
    weapon = menu->weaponItem - ITEM_FLAG_BASE;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(0, 0);
                    if ((menu->upgradePrice = GetWeaponUpgradeCost(menu, weapon, (signed char)menu->upgradeStat)) < 0) {
                        menu->progress.menu.phases.phases = 4;
                        break;
                    }
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_ZENNY_AMOUNT);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    g_messageBox2Number = menu->upgradePrice;
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_UPGRADE_PRICE);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 3:
                    if (GetMessageBoxStatus(2) != 0)
                        break;
                    switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
                        case 0:
                            if (g_zenny < menu->upgradePrice) {
                                menu->progress.menu.phases.phases = 3;
                            } else {
                                menu->progress.menu.phases.phases = 2;
                            }
                            break;
                        case 1:
                        case 2:
                            menu->progress.menu.phases.phases = 1;
                            break;
                    }
                    break;
            }
            break;
        case 1:
            ResetMessageBox(0, 0);
            ResetMessageBox(2, 0);
            menu->progress.menu.pageStep = 1;
            menu->progress.menu.phases.phases = 1;
            break;
        case 2:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    g_zenny -= menu->upgradePrice;
                    levels = &((PlayerValues *)player)->equipment.weaponLevels[weapon];
                    switch ((signed char)menu->upgradeStat) {
                        case STAT_ATTACK:
                            levels->attack++;
                            break;
                        case STAT_ENERGY:
                            levels->energy++;
                            break;
                        case STAT_RANGE:
                            levels->range++;
                            break;
                        case STAT_RAPID:
                            levels->rapid++;
                            break;
                        default:
                            levels->special++;
                            break;
                    }
                    menu->progress.menu.phases.bytes.subPhase++;
                    break;
                case 1:
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_UPGRADE_DONE);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
        case 3:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened =
                        OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_NOT_ENOUGH_ZENNY);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
        case 4:
            switch (menu->progress.menu.phases.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    menu->progress.menu.phases.bytes.subPhase++;
                case 1:
                    opened = OpenMessageBox(2, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_MAXED_OUT);
                    if (opened == -1)
                        break;
                    menu->progress.menu.phases.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.menu.phases.phases = 1;
                    }
                    break;
            }
            break;
    }
    if (menu->progress.menu.phases.bytes.phase < 2) {
        WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem,
                                              (signed char)menu->upgradeStat | WEAPON_STATS_PREVIEW);
    } else {
        WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    }
}

/* 0x800EBBC8 */
void WeaponDevelopmentMenu_RunCombinePage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    short item;
    uint32_t messageBoxStatus;
    g_weaponDevelopmentMenuCombineSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 64, 6, 1);
    messageBoxStatus = GetMessageBoxStatus(1);
    if ((messageBoxStatus & 4) != 0 && menu->rows.bytes.cursorRow != 0xff && (item = menu->combineItem) >= 0) {
        OpenMessageBox(2, g_itemDescriptions,
                       item >= ITEM_FLAG_BASE ? (short)(menu->combineItem - ITEM_FLAG_BASE) : item);
    }
}
