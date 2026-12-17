#include "game_functions.h"
#include "angles.h"
#include "controller.h"
#include "equipment_menu.h"
#include "message_ids.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menus.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_signal.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "minimap_runtime_state.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "equipment_page_controllers.h"
#include "wrapped_weapon_updates.h"
#include "game_player_animation.h"
#include "sera.h"
#include "sub_screen_tables.h"
#include "sound_names.h"
#include "weapon.h"
#include "item_life_menu.h"
void *CreateMenuActor();


/* 0x801DA99C */
void RunEquipmentPageMenu(SubScreenMenu *menu)
{
    signed char step;
    int i;

    step = menu->navigation.menu.page;
    switch (step) {
        case 0:
            for (i = 0; i < 5; i++) {
                menu->barLengths[i] = 0;
                menu->oldBarLengths[i] = 0;
            }
            menu->barGrowth = 0;
            menu->transition = 0;
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            ResetMenuCursor(menu);
            menu->navigation.menu.page++;
            break;
        case 1:
            MoveMenuCursor(menu, 1);
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0) {
                menu->navigation.menu.page = g_equipmentPageNextSteps[menu->cursor];
            }
            break;
        case 2:
            g_modelBufferIndex = menu->savedRenderBuffer;
            SelectActorRenderBuffer();
            ReturnToPreviousMenu(menu, 1);
            break;
    }
    DrawCurrentEquipment(menu, 128, 38, 2, 0x701);
    DrawCurrentEquipment(menu, 128, 82, 3, 0x703);
    DrawCurrentEquipment(menu, 16, 140, 3, 0x80000702);
    DrawMenuWindow(menu, 12, 177, 296, 39, 0);
}

/* 0x801DAFD8 */
void ViewSpecialWeaponStatus(SubScreenMenu *menu)
{
    short *items;
    signed char step;
    int i;
    step = menu->navigation.menu.subStep;
    switch (step) {
        case 0:
            ResetMenuCursor(menu);
            menu->choicesSliding = 0;
            menu->navigation.menu.subStep = 1;
            ListOwnedEquipment(menu, 3, 1, PARTS_LIST_CURSOR | PARTS_LIST_DESCRIPTION);
            for (i = 0; i < (int)(uint8_t)menu->listCount; i++) {
                if (((short *)&g_menuList)[i] == (short)(signed char)g_equipmentPagePlayer->equippedSpecialWeapon) {
                    if ((int)(uint8_t)menu->visibleRows <= i) {
                        if ((int)((uint8_t)menu->listCount - (uint8_t)menu->visibleRows) > i) {
                            menu->listCursor = 0;
                            menu->listTop = (signed char)i;
                        } else {
                            menu->listTop = menu->listCount - (uint8_t)menu->visibleRows;
                            menu->listCursor = (signed char)i - menu->listTop;
                        }
                    } else {
                        menu->listCursor = (signed char)i;
                        menu->listTop = 0;
                    }
                    break;
                }
            }
            break;
        case 1:
            i = MoveListCursor(menu);
            if (i == -1) {
                menu->navigation.menu.subStep = 2;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
    }
    DrawPartsList(menu, 128, 54, 3, 1, PARTS_LIST_CURSOR | PARTS_LIST_DESCRIPTION);
    items = (short *)&g_menuList;
    DrawRatingBars(menu, 128, 114, items[(uint32_t)(uint8_t)menu->listTop + (uint32_t)(uint8_t)menu->listCursor],
                   RATING_BARS_SPECIAL_WEAPON | RATING_BARS_WEAPON_LEVELS);
    menu->cursor = menu->savedCursor;
}

/* 0x801DB890 */
void SelectOriginalBusterPart(SubScreenMenu *menu)
{
    signed char step;
    signed char oldCursor;
    step = menu->navigation.menu.subStep;
    switch (step) {
        case 0:
            ResetMenuCursor(menu);
            menu->choicesSliding = 0;
            menu->navigation.menu.subStep = 1;
            break;
        case 1:
            oldCursor = menu->cursor;
            menu->listTop = 0;
            menu->listCursor = 0;
            MoveMenuCursor(menu, 3);
            if (!IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ADAPTER_PLUG) && menu->cursor == 2) {
                if (oldCursor == 0)
                    menu->cursor = 1;
                else
                    menu->cursor = 0;
                menu->savedCursor = menu->cursor;
            }
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0) {
                menu->navigation.menu.subStep = g_originalBusterPartNextSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
    }
    DrawCurrentEquipment(menu, 128, 54, 3, 0x10702);
    DrawPartsList(menu, 128, 114, 3, 2, PARTS_LIST_HIDE_EQUIPPED);
    DrawRatingBars(menu, 16, 122, ITEM_MEGA_BUSTER, RATING_BARS_WEAPON_LEVELS);
}

/* 0x801DA940 */
void ShowEquipmentPage(SubScreenMenu *subScreen)
{
    g_equipmentPageSteps[subScreen->navigation.menu.page](subScreen);
    DrawPageFrame(subScreen, 2);
    subScreen->cursor = subScreen->savedCursor;
}

/* 0x801DB840 */
void ChangeEquippedBusterParts(SubScreenMenu *subScreen)
{
    g_changeBusterPartSteps[subScreen->navigation.menu.subStep](subScreen);
    subScreen->cursor = subScreen->savedCursor;
}

/* 0x801DBC94 */
void ChangeBusterPartsSortOrder(SubScreenMenu *subScreen)
{
    g_busterPartsSortSteps[subScreen->navigation.menu.subStep](subScreen);
}

/* 0x801DE3CC */
void CalculateBusterRatings(const void *unused, uint8_t *parts)
{
    char *ratings;
    char *partRatings;
    int16_t i;
    ratings = (char *)&g_equipmentPagePlayer->weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK];
    ratings[0] = 0;
    ratings[1] = 0;
    ratings[2] = 0;
    ratings[3] = 0;
    ratings[4] = 0;
    i = 0;
    do {
        partRatings = (char *)g_busterPartRatings[parts[i]];
        ratings[0] += partRatings[0];
        ratings[1] += partRatings[1];
        ratings[2] += partRatings[2];
        ratings[3] += partRatings[3];
        ratings[4] += partRatings[4];
    } while (++i < 3);
    if ((signed char)ratings[0] > 7)
        ratings[0] = 7;
    if ((signed char)ratings[1] > 7)
        ratings[1] = 7;
    if ((signed char)ratings[2] > 7)
        ratings[2] = 7;
    if ((signed char)ratings[3] > 7)
        ratings[3] = 7;
    if ((signed char)ratings[4] > 7)
        ratings[4] = 7;
}

/* 0x801DB4BC */
void ChangeBusterParts(SubScreenMenu *menu)
{
    g_busterPartsSteps[menu->navigation.menu.step](menu);
    DrawMenuChoices(menu, g_busterPartsChoices, 0xffffffff);
    DrawMenuWindow(menu, 12, 168, 296, 48, 0);
    menu->cursor = menu->savedCursor;
}

/* 0x801DC03C */
void SortBusterPartsManually(SubScreenMenu *menu)
{
    int move;
    short target;
    Player *player;
    short *items;
    uint16_t swapped;
    switch (menu->navigation.menu.innerStep) {
        case 0:
            menu->choicesSliding = 0;
            menu->swapping = 0;
            menu->selectedItem = -1;
            menu->navigation.menu.innerStep = 1;
            break;
        case 1:
            move = MoveListCursor(menu);
            switch (menu->swapping) {
                case 0:
                    if (move != 0) {
                        if (move > 0) {
                            PlaySoundAlways(SOUND_MENU_CONFIRM);
                            if ((uint8_t)menu->listCount > 0) {
                                menu->selectedItem =
                                    (uint16_t)(uint8_t)menu->listCursor + (uint16_t)(uint8_t)menu->listTop;
                                menu->swapping++;
                            }
                        } else {
                            menu->navigation.menu.innerStep = 2;
                        }
                    }
                    break;
                case 1:
                    if (move != 0) {
                        if (move > 0) {
                            PlaySoundAlways(SOUND_MENU_CONFIRM);
                            target = (short)((uint16_t)(uint8_t)menu->listCursor + (uint16_t)(uint8_t)menu->listTop);
                            player = g_equipmentPagePlayer;
                            swapped = player->ownedBusterParts[menu->selectedItem];
                            player->ownedBusterParts[menu->selectedItem] =
                                g_equipmentPagePlayer->ownedBusterParts[target];
                            g_equipmentPagePlayer->ownedBusterParts[target] = (uint8_t)swapped;
                            menu->selectedItem = -1;
                            menu->swapping = 0;
                        } else {
                            menu->selectedItem = -1;
                            menu->swapping = 0;
                        }
                    }
                    break;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 4);
            break;
    }
    DrawMenuChoices(menu, g_englishVersion ? g_sortBusterPartsChoices : g_sortBusterPartsChoicesJapanese, 0xffffffff);
    DrawPartsList(menu, 128, 66, 6, 2, PARTS_LIST_CURSOR | PARTS_LIST_MARK_SELECTED);
    items = (short *)&g_menuList;
    DrawRatingBars(menu, 16, 122, items[(uint32_t)(uint8_t)menu->listCursor + (uint32_t)(uint8_t)menu->listTop],
                   RATING_BARS_BUSTER_PART);
    if (menu->swapping != 0) {
        OpenMessageBox(0, g_busterPartsSortMessages, MESSAGE_BUSTER_PARTS_SORT_SELECT_SECOND);
        menu->cursor = menu->savedCursor;
        return;
    }
    OpenMessageBox(0, g_busterPartsSortMessages, MESSAGE_BUSTER_PARTS_SORT_SELECT_FIRST);
    menu->cursor = menu->savedCursor;
}

/* 0x801E21E0 */
uint8_t g_busterPartRatings[36][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 }, { 2, 0, 0, 0, 0, 0, 0, 0 }, { 4, 0, 0, 0, 0, 0, 0, 0 }, { 7, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 2, 0, 0, 0, 0, 0, 0 }, { 0, 4, 0, 0, 0, 0, 0, 0 }, { 0, 7, 0, 0, 0, 0, 0, 0 }, { 0, 0, 2, 0, 0, 0, 0, 0 },
    { 0, 0, 4, 0, 0, 0, 0, 0 }, { 0, 0, 7, 0, 0, 0, 0, 0 }, { 0, 0, 0, 2, 0, 0, 0, 0 }, { 0, 0, 0, 4, 0, 0, 0, 0 },
    { 0, 0, 0, 7, 0, 0, 0, 0 }, { 1, 2, 0, 0, 0, 0, 0, 0 }, { 1, 0, 2, 0, 0, 0, 0, 0 }, { 2, 0, 0, 1, 0, 0, 0, 0 },
    { 0, 1, 2, 0, 0, 0, 0, 0 }, { 0, 2, 0, 1, 0, 0, 0, 0 }, { 2, 3, 0, 0, 0, 0, 0, 0 }, { 2, 0, 3, 0, 0, 0, 0, 0 },
    { 3, 0, 0, 2, 0, 0, 0, 0 }, { 0, 2, 3, 0, 0, 0, 0, 0 }, { 0, 3, 0, 2, 0, 0, 0, 0 }, { 1, 1, 1, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 1, 0, 0, 0, 0 }, { 0, 1, 1, 1, 0, 0, 0, 0 }, { 1, 3, 3, 0, 0, 0, 0, 0 }, { 3, 3, 0, 1, 0, 0, 0, 0 },
    { 0, 3, 1, 3, 0, 0, 0, 0 }, { 1, 1, 1, 1, 0, 0, 0, 0 }, { 2, 2, 2, 1, 0, 0, 0, 0 }, { 7, 7, 7, 7, 7, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* 0x801E27F4 */
void (*g_equipmentPageSteps[6])(SubScreenMenu *menu) = { RunEquipmentPageMenu, RunEquipmentPageMenu,
                                                         RunEquipmentPageMenu, ChangeSpecialWeaponStatus,
                                                         ChangeBodyParts,      ChangeBusterParts };

/* 0x801E280C */
uint8_t g_equipmentPageNextSteps[4] = { 3, 4, 5, 2 };

/* 0x801E2878 */
uint8_t g_originalBusterPartNextSteps[4] = { 3, 4, 5, 0 };

/* 0x801E2724 */
MenuChoice g_busterPartsChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 1 } } },
    { .data = { .icon = { 128, 32, 0x4030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 200, 32, 0x5030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E2790 */
MenuChoice g_sortBusterPartsChoices[6] = {
    { .data = { .header = { 5, 3, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 128, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 164, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 200, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 236, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};

/* JP 0x801E2790 */
MenuChoice g_sortBusterPartsChoicesJapanese[6] = {
    { .data = { .header = { 5, 3, 0, 0, 0, 0, 0 } } },
    { .data = { .icon = { 104, 47, 0x80C0, 0x7F12, ((uint32_t)16 << 16) | 40 } } },
    { .data = { .icon = { 144, 47, 0x8000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 192, 47, 0x8030, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
    { .data = { .icon = { 224, 47, 0x8050, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 272, 47, 0x8080, 0x7F12, ((uint32_t)16 << 16) | 32 } } },
};

/* JP 0x801E287C; US 0x801E2A6C */
void (*g_busterPartsSortSteps[8])(SubScreenMenu *menu) = {
    RunSortOrderMenu, RunSortOrderMenu, RunSortOrderMenu, SortBusterPartsManually,
    RunSortOrderMenu, RunSortOrderMenu, RunSortOrderMenu, RunSortOrderMenu,
};

/* 0x801DE85C */
void ShowSpecialWeaponModel(SubScreenMenu *subScreen, uint8_t weapon)
{
    signed char *oldModel;
    Actor *weaponModel;

    if (weapon != subScreen->shownWeapon) {
        oldModel = *(signed char **)&subScreen->shownActor;
        if ((oldModel != (signed char *)0) && (*oldModel != 0)) {
            RemoveActor(oldModel);
        }
        subScreen->shownActor = 0;
        if (weapon != 0) {
            weaponModel = (Actor *)CreateMenuActor();
            subScreen->shownActor = weaponModel;
            if (weaponModel != 0) {
                weaponModel->flags = ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_NO_FOG;
                /* The original ORs in zero here. */
                subScreen->shownActor->spawnFlags |= 0;
                subScreen->shownActor->type = 0x65;
                subScreen->shownActor->variant = weapon - 1;
                subScreen->shownActor->position.components.x.value = (int)g_specialWeaponModelSpots[weapon].x << 16;
                subScreen->shownActor->position.components.y.value = (int)g_specialWeaponModelSpots[weapon].y << 16;
                subScreen->shownActor->position.components.z.value = (int)g_specialWeaponModelSpots[weapon].z << 16;
                subScreen->shownActor->rotation.pitch = ANGLE_45;
                subScreen->shownActor->rotation.heading = -ANGLE_90;
                subScreen->shownActor->rotation.roll = 0;
            }
        }
        subScreen->shownWeapon = weapon;
    }
}
