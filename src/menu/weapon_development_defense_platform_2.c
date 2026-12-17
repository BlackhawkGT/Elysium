#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "linked_entity_watcher.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "world_functions.h"
#include "world_units.h"
#include "menus.h"
#include "townsperson.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "math_macros.h"
#include "sound_names.h"
#include "main_video_task.h"
#include "weapon_development_scene.h"

/* 0x800F3BCC */
void DefensePlatformCWeaponDevelopmentEvent_TurnActor(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cuePhase == 0) {
        g_secondStageEntity.body->rotation.heading = 2264;
        player->flags &= ~ENTITY_VISIBLE;
        scene->cuePhase++;
    }
    if ((signed char)g_screenFadeDirection == 0) {
        scene->cuePhase = 0;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EAEEC */
void WeaponDevelopmentMenu_RunWeaponListPage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int item;
    uint32_t messageBoxStatus;
    g_weaponDevelopmentMenuWeaponListSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 56, 3, 0);
    WeaponDevelopmentMenu_DrawWeaponStats(menu, 16, 117, menu->weaponItem, 0);
    if (menu->rows.bytes.cursorRow != 0xff) {
        messageBoxStatus = GetMessageBoxStatus(1);
        if ((messageBoxStatus & 4) != 0 && (item = menu->weaponItem) >= 0) {
            OpenMessageBox(2, g_itemDescriptions,
                           item >= ITEM_FLAG_BASE ? (short)(menu->weaponItem - ITEM_FLAG_BASE) : item);
        }
    }
}

/* Selecting the empty-item marker forces a cancel. */
/* 0x800EBC7C */
void WeaponDevelopmentMenu_BrowseCombineItems(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int choice;
    short itemId;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            ResetMessageBox(1, 0);
            ResetMessageBox(0, 0);
            menu->rows.bytes.cursorRow = 0;
            menu->rows.bytes.topRow = 0;
            menu->movement.slides = 0;
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_PARTS);
            UpdateListCursorInput(menu);
            if (menu->counts.bytes.itemCount <= 0) {
                menu->rows.bytes.cursorRow = 0xff;
            }
            menu->combineItem =
                g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            choice = OpenMessageBox(1, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_BLANK_PANEL);
            if (choice == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            choice = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHOOSE_ITEM);
            if (choice == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 3:
            BuildWeaponDevelopmentItemList(menu, DEVELOPMENT_LIST_PARTS);
            choice = UpdateListCursorInput(menu);
            itemId = g_weaponDevelopmentItems[(signed char)menu->rows.bytes.topRow + menu->rows.bytes.cursorRow];
            menu->combineItem = itemId;
            if (choice != 0) {
                if (itemId == ITEM_LIST_END)
                    choice = -1;
                if (choice > 0) {
                    menu->progress.menu.pageStep = 1;
                    menu->progress.menu.phases.bytes.phase = 0;
                    return;
                }
                menu->progress.menu.phases.bytes.phase = 10;
                return;
            }
            break;
        case 10:
            ResetMessageBox(0, 0);
            ResetMessageBox(1, 0);
            menu->progress.steps = 0;
    }
}

/* 0x800F3A0C */
WeaponDevelopmentMenuStep g_weaponDevelopmentMenuWeaponListSteps[2] = {
    WeaponDevelopmentMenu_BrowseWeapons,
    WeaponDevelopmentMenu_ReadChoice,
};

/* 0x800EC1E0 */
int UpdateListCursorInput(WeaponDevelopmentMenu *list)
{
    signed char slide;
    short newRow;
    short newTop;
    signed char d;
    int clicked; /* native UI */
    slide = list->movement.bytes.cursorSlide;
    if (slide != 0) {
        if (slide > 0) {
            list->movement.bytes.cursorSlide--;
        } else {
            list->movement.bytes.cursorSlide++;
        }
        return 0;
    }
    if (list->movement.bytes.scrollSlide != 0) {
        if (ABS(list->movement.bytes.scrollSlide) < 3) {
            if (list->movement.bytes.scrollSlide > 0) {
                if ((--list->movement.bytes.scrollSlide) == 0) {
                    list->rows.bytes.topRow++;
                }
            } else {
                if ((++list->movement.bytes.scrollSlide) == 0) {
                    list->rows.bytes.topRow--;
                }
            }
            return 0;
        }
        if (list->movement.bytes.scrollSlide > 0) {
            list->movement.bytes.scrollSlide -= 3;
            list->rows.bytes.topRow++;
        } else {
            list->movement.bytes.scrollSlide += 3;
            list->rows.bytes.topRow--;
        }
        return 0;
    }
    if (g_controller0Pressed & CANCEL_BUTTON) {
        PlaySound(SOUND_MENU_CANCEL);
        return -1;
    }
    if (list->counts.bytes.itemCount == 0) {
        list->rows.bytes.cursorRow = 0xff;
        return 0;
    }
    if ((signed char)list->rows.bytes.topRow + list->counts.bytes.visibleRows > list->counts.bytes.itemCount) {
        if ((signed char)list->rows.bytes.topRow > 0) {
            list->rows.bytes.topRow -=
                (signed char)list->rows.bytes.topRow + list->counts.bytes.visibleRows - list->counts.bytes.itemCount;
            if ((signed char)list->rows.bytes.topRow < 0) {
                d = list->rows.bytes.topRow;
                list->rows.bytes.topRow = 0;
                list->rows.bytes.cursorRow -= d;
                if (list->rows.bytes.cursorRow >= list->counts.bytes.itemCount) {
                    list->rows.bytes.cursorRow = list->counts.bytes.itemCount - 1;
                }
            }
        } else if (list->rows.bytes.cursorRow >= list->counts.bytes.itemCount) {
            list->rows.bytes.cursorRow = list->counts.bytes.itemCount - 1;
        }
    }
    newRow = list->rows.bytes.cursorRow;
    newTop = (signed char)list->rows.bytes.topRow;
    if ((g_controller0.held & PAD_R1) == 0 || (g_controller0.held & PAD_L1) == 0) {
        if (g_controller0.repeat & PAD_R1) {
            if (newRow == list->counts.bytes.visibleRows - 1) {
                newTop = list->counts.bytes.visibleRows + newTop - 1;
            } else {
                newRow = list->counts.bytes.visibleRows - 1;
            }
        }
        if (g_controller0.repeat & PAD_L1) {
            if (newRow == 0) {
                newTop += 1 - list->counts.bytes.visibleRows;
            } else {
                newRow = 0;
            }
        }
    }
    if (g_controller0.repeat & PAD_UP) {
        newRow--;
    }
    if (g_controller0.repeat & PAD_DOWN) {
        newRow++;
    }
    clicked = ListPointer(list, &newRow, &newTop); /* native UI */
    if (newTop < 0) {
        newRow = 0;
        newTop = 0;
    }
    if (newRow < 0) {
        if (newRow + newTop < 0) {
            newTop = 0;
        } else {
            newTop--;
        }
        newRow = 0;
    }
    if (list->counts.bytes.itemCount > list->counts.bytes.visibleRows) {
        if (newRow + newTop >= list->counts.bytes.itemCount) {
            newRow = list->counts.bytes.visibleRows - 1;
            newTop = list->counts.bytes.itemCount - newRow - 1;
        } else if (newRow >= list->counts.bytes.visibleRows) {
            newRow = list->counts.bytes.visibleRows - 1;
            newTop++;
        }
    } else {
        newTop = 0;
        if (newRow >= list->counts.bytes.itemCount) {
            newRow = list->counts.bytes.itemCount - 1;
        }
    }
    if (newRow != list->rows.bytes.cursorRow || newTop != (signed char)list->rows.bytes.topRow) {
        if (newRow != list->rows.bytes.cursorRow) {
            list->movement.bytes.cursorSlide = newRow - list->rows.bytes.cursorRow;
            list->rows.bytes.cursorRow = newRow;
        } else {
            list->movement.bytes.scrollSlide = newTop - (signed char)list->rows.bytes.topRow;
            d = list->movement.bytes.scrollSlide;
            if (ABS(d) > 1) {
                d = list->movement.bytes.scrollSlide * 3;
            } else {
                d = list->movement.bytes.scrollSlide * 2;
            }
            list->movement.bytes.scrollSlide = d;
        }
        PlaySound(SOUND_MENU_CURSOR);
        return 0;
    }
    if ((g_controller0Pressed & CONFIRM_BUTTON) || clicked) { /* native UI */
        PlaySound(SOUND_MENU_CONFIRM);
        return 1;
    }
    return 0;
}
