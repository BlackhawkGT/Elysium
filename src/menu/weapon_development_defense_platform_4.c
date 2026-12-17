#include "dialogue_event.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "items.h"
#include "message_ids.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "menus.h"
#include "packet_tags.h"
#include "quiz.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "weapon_development_scene.h"
#include "weapon_development_weapon_list.h"


/* 0x800EB370 */
void WeaponDevelopmentMenu_BrowseUpgrades(struct EventScene *scene, WeaponDevelopmentMenu *menu)
{
    short item;
    int choice;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            ResetMessageBox(0, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(1, 0);
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_WEAPONS);
            UpdateListCursorInput(menu);
            if (menu->counts.bytes.itemCount <= 0) {
                menu->rows.bytes.cursorRow = -1;
            }
            menu->rows.bytes.cursorRow = 0;
            menu->rows.bytes.topRow = 0;
            menu->movement.slides = 0;
            menu->previewModel = -1;
            menu->weaponItem =
                g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            choice = OpenMessageBox(1, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_BLANK_PANEL);
            if (choice == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            choice = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_UPGRADE_WEAPON);
            if (choice == -1) {
                break;
            }
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_WEAPONS);
            choice = UpdateListCursorInput(menu);
            item = g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->weaponItem = item;
            if (choice == 0) {
                break;
            }
            if (item == ITEM_LIST_END) {
                choice = -1;
            }
            if (choice > 0) {
                menu->progress.menu.pageStep = 1;
                menu->progress.menu.phases.bytes.phase = 0;
            } else {
                menu->progress.menu.phases.bytes.phase = 10;
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(1, 0);
            menu->progress.steps = 0;
    }
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    if (menu->rows.bytes.cursorRow != 0xff && (GetMessageBoxStatus(1) & 4) != 0) {
        item = menu->weaponItem;
        if (item >= 0) {
            OpenMessageBox(2, g_itemDescriptions,
                           item >= ITEM_FLAG_BASE ? (short)(menu->weaponItem - ITEM_FLAG_BASE) : item);
        }
    }
}
