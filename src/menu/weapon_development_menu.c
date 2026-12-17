#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_ids.h"
#include "message_window.h"
#include "quiz.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"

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
