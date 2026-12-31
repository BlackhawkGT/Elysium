#include "angles.h"
#include "area_signal.h"
#include "audio_voice_parameters.h"
#include "colors.h"
#include "controller.h"
#include "default_options.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "equipment_page_controllers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_runtime_records.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "item_life_menu.h"
#include "items.h"
#include "items_page.h"
#include "libgpu.h"
#include "main_disc_file_requests.h"
#include "map_page_menu.h"
#include "map_screen.h"
#include "map_window_constants.h"
#include "menu_data.h"
#include "menu_drawing.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_layout.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_page.h"
#include "sub_screen_page_data.h"
#include "sub_screen_state.h"
#include "sub_screen_tables.h"
#include "texture_pages.h"
#include "units.h"
#include "world_map_setup.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x80051218 */
void StartOnOptionsPage(void)
{
    g_subScreen.navigation.menu.screen = 1;
    g_subScreen.navigation.menu.page = 3;
    g_subScreen.savedCursor = 3;
    g_subScreen.cursor = 3;
}

/* 0x801DB214 */
void RunBodyPartsMenu(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            menu->listTop = 0;
            menu->listCursor = 0;
            MoveMenuCursor(menu, 2);
            if (g_controller0Pressed & CONFIRM_BUTTON) {
                menu->navigation.menu.step = g_bodyPartsMenuNextSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawCurrentEquipment(menu, 128, 54, 3, 0x703);
    DrawPartsList(menu, 128, 114, 3, menu->cursor + 3, 0);
}

/* 0x801D8F9C */
void RunItemPageMenu(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.page) {
        case 0:
            menu->transition = 0;
            ResetMenuCursor(menu);
            menu->listKind = 0;
            menu->navigation.menu.page = 1;
            break;
        case 1:
            MoveMenuCursor(menu, 1);
            if (g_controller0Pressed & CONFIRM_BUTTON) {
                switch (g_itemPageNextSteps[menu->cursor]) {
                    case 3:
                        menu->listKind = 0;
                        break;
                    case 4:
                        menu->listKind = 1;
                        break;
                }
                menu->navigation.menu.page = g_itemPageNextSteps[menu->cursor];
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 1);
            break;
    }
    ListOwnedItems(menu, g_itemPageListKinds[menu->cursor]);
    DrawItemList(menu, menu->listKind, 0);
}

/* 0x801DA0F0 */
int RechargeLifeGauge(SubScreenMenu *menu)
{
    int refill;
    int result;
    SaveGameplayState *state = &g_saveGameplayState;
    switch (menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
        case 1:
            g_messageItem = menu->selectedItem;
            result = OpenMessageBox(1, g_subScreenMessages, MESSAGE_SUB_SCREEN_USE_HEALING_ITEM_ASK);
            if (result == -1) {
                break;
            }
            menu->navigation.menu.subStep++;
        case 2:
            if (GetMessageBoxStatus(1) != 0) {
                break;
            }
            switch ((g_messageGlobalFlags >> 4) & 0xf) {
                case 0:
                    menu->navigation.menu.subStep++;
                    break;
                case 1:
                case 2:
                    return -1;
            }
            break;
        case 3:
            refill = (int16_t)g_itemPagePlayer->maxLife - g_itemPagePlayer->life;
            if (refill <= 0) {
                menu->resultMessage = MESSAGE_SUB_SCREEN_LIFE_ALREADY_FULL;
            } else {
                switch (menu->selectedItem) {
                    case ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN:
                        if ((signed char)state->energyCanteenCharge == 0) {
                            refill = 0;
                            menu->resultMessage = MESSAGE_SUB_SCREEN_HEALING_ITEM_EMPTY;
                        } else {
                            refill = (refill + 15) >> 4;
                            if ((signed char)state->energyCanteenCharge <= refill) {
                                refill = (signed char)state->energyCanteenCharge;
                            }
                            state->energyCanteenCharge -= refill;
                            refill <<= 4;
                        }
                        break;
                    case 0x441:
                    case 0x442:
                    case 0x449:
                        refill = (int16_t)g_itemPagePlayer->maxLife;
                        ClearGameFlag(menu->selectedItem);
                        break;
                    case 0x44a:
                    case 0x44b:
                    case 0x44c:
                        refill = (int16_t)g_itemPagePlayer->maxLife >> 1;
                        ClearGameFlag(menu->selectedItem);
                        break;
                }
                if (refill > 0) {
                    AdjustEntityLife(g_itemPagePlayer, refill);
                    if (g_itemPagePlayer->life >= (int16_t)g_itemPagePlayer->maxLife) {
                        menu->resultMessage = MESSAGE_SUB_SCREEN_LIFE_FULLY_RESTORED;
                    } else {
                        menu->resultMessage = MESSAGE_SUB_SCREEN_LIFE_RESTORED;
                    }
                }
            }
            menu->navigation.menu.subStep++;
            break;
        case 4:
            result = OpenMessageBox(1, g_subScreenMessages, (signed char)menu->resultMessage);
            if (result != -1) {
                menu->navigation.menu.subStep++;
            }
            break;
        case 5:
            if (GetMessageBoxStatus(1) == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x801DA364 */
uint32_t UseMedicineBottle(SubScreenMenu *menu)
{
    uint32_t choice;
    int result;
    SaveGameplayState *state = &g_saveGameplayState;
    switch (menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
        case 1:
            g_messageItem = (uint16_t)menu->selectedItem;
            result = OpenMessageBox(1, g_subScreenMessages, MESSAGE_SUB_SCREEN_USE_CURE_ITEM_ASK);
            if (result == -1)
                break;
            menu->navigation.menu.subStep++;
        case 2:
            if (GetMessageBoxStatus(1) == 0) {
                choice = (uint8_t)g_messageGlobalFlags >> 4;
                if (choice != 0) {
                    if (choice <= 2) {
                        return 0xffffffff;
                    }
                } else {
                    menu->navigation.menu.subStep++;
                }
            }
            break;
        case 3:
            if ((signed char)state->medicineDoses != 0) {
                if ((uint8_t)g_itemPagePlayer->status != 0) {
                    state->medicineDoses--;
                    menu->resultMessage = MESSAGE_SUB_SCREEN_SPECIAL_DAMAGE_CURED;
                    g_itemPagePlayer->status &= ~(PLAYER_STATUSES | PLAYER_FLOOR_STATUSES);
                } else {
                    menu->resultMessage = MESSAGE_SUB_SCREEN_NO_NEED_TO_USE;
                }
            } else {
                menu->resultMessage = MESSAGE_SUB_SCREEN_CURE_ITEM_EMPTY;
            }
            menu->navigation.menu.subStep++;
        case 4:
            result = OpenMessageBox(1, g_subScreenMessages, (short)(signed char)menu->resultMessage);
            if (result != -1) {
                menu->navigation.menu.subStep++;
            }
            break;
        case 5:
            if (GetMessageBoxStatus(1) == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x8004F450 */
void StartSubScreen(SubScreenMenu *subScreen)
{
    subScreen->navigation.menu.screen = 1;
    subScreen->navigation.menu.page = 0;
    DrawSubScreenMenu(subScreen);
}

/* 0x8004F1EC */
void DrawAreaLocationName(uint32_t textPosition, uint8_t stage, uint8_t area)
{
    const int textFlags = g_englishVersion ? 3 : 1;
    int x;
    int y;
    int col;
    int placeName;
    int roomName;
    uint16_t key;
    AreaName *areaName;
    uint16_t nameIds;
    placeName = 0;
    roomName = 0;
    x = textPosition & 0x3ff;
    y = (textPosition >> 10) & 0x1ff;
    col = (textPosition >> 19) & 0xf;
    key = area << 8 | stage;
    areaName = g_areaNames;
    while (1) {
        if (*(uint8_t *)areaName == 0xff)
            break;
        if (areaName->key == key) {
            nameIds = areaName->nameIds;
            placeName = (uint8_t)(nameIds >> 8) & 0x1f;
            roomName = nameIds & 0xff;
            break;
        }
        areaName++;
    }
    ParseMessageScriptSegment(PackMessagePos(x, y, col), (uint8_t *)g_locationNames, placeName, textFlags);
    ParseMessageScriptSegment(PackMessagePos(x, y + 14, col), (uint8_t *)g_locationNames, roomName + 0x20, textFlags);
}

/* 0x801D6EC4 */
void SetAutoNavOptions(SubScreenMenu *menu)
{
    int destination;
    int16_t *destinations;
    int *area;
    int choice;
    MapScreenRuntimeState *map = &g_mapScreenRuntimeState;
    AutoNav *areas = &g_autoNav;
    int step = menu->navigation.menu.step;
    switch (step) {
        case 0:
            map->selectedMarker = 0;
            map->windowRect = GPU_XY(88, 36);
            map->windowW = GPU_WH(212, 80);
            ListAutoNavDestinations(menu);
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            choice = MoveListCursor(menu);
            if (choice == 1) {
                menu->navigation.menu.step = 3;
            }
            if (choice == -1) {
                menu->navigation.menu.step = 2;
            }
            break;
        case 2:
            break;
        case 3:
            menu->listFocused = 0;
            destinations = g_menuList;
            destination = destinations[(short)(menu->listCursor + menu->listTop)];
            if (destination >= 0) {
                area = (int *)areas->areas + destination;
                SetAutoNavDestination(*area & 0xff, *area >> 8 & 0xf);
            } else {
                CancelAutoNav();
            }
            menu->navigation.menu.step = 2;
            break;
    }
    DrawDestinationList(menu, 16, 123);
    menu->cursor = menu->savedCursor;
    if (menu->navigation.menu.step == 2) {
        map->selectedMarker = 0;
        map->windowRect = GPU_XY(88, 36);
        map->windowW = MAP_WINDOW_DEFAULT_SIZE;
        ReturnToPreviousMenu(menu, 2);
    }
    DrawStageLocationName();
}

/* Writes digit glyph numbers, not ASCII. */
/* 0x801D92B8 */
void FormatTwoDigits(char *text, uint8_t value)
{
    uint8_t tens;
    tens = (uint8_t)(value / 10U);
    if (tens > 0) {
        text[0] = tens;
    } else {
        text[0] = MENU_BLANK_GLYPH;
    }
    text[1] = value % 10U;
}

/* 0x801DA688 */
int CommentOnItem(SubScreenMenu *menu)
{
    short message;
    switch (menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
        case 1:
            switch (GetItemUseType(menu->selectedItem)) {
                case 4:
                    message = MESSAGE_SUB_SCREEN_ROLL_COULD_MAKE_SOMETHING;
                    break;
                case 5:
                    message = MESSAGE_SUB_SCREEN_ROLL_WOULD_KNOW;
                    break;
                case 6:
                    message = MESSAGE_SUB_SCREEN_ROLL_WOULD_LIKE_IT;
                    break;
                case 7:
                    message = MESSAGE_SUB_SCREEN_WHO_TO_GIVE_IT_TO;
                    break;
                case 0:
                    message = MESSAGE_SUB_SCREEN_CANNOT_USE;
                    break;
                case 8:
                case 9:
                default:
                    message = MESSAGE_SUB_SCREEN_ALWAYS_ACTIVE;
                    break;
            }
            if (OpenMessageBox(1, g_subScreenMessages, message) == -1)
                break;
            menu->navigation.menu.subStep++;
        case 2:
            if (GetMessageBoxStatus(1) == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x801D9A40 */
uint32_t DrawItemIcon(uint32_t screenX, short screenY, short item, int dimmed)
{
    uint8_t icon;
    short index;
    uint32_t *primitive;
    uint32_t *orderingTable;
    uint32_t color;
    /* Never true, as in GetItemUseType. */
    if (item < ITEM_FLAG_BASE && item >= 0x480) {
        return 0;
    }
    if (item < ITEM_FLAG_BASE + ITEM_FIRST_BUSTER_PART) {
        icon = 0;
    } else if (item < ITEM_FLAG_BASE + ITEM_FIRST_HELMET) {
        icon = 1;
    } else if (item < ITEM_FLAG_BASE + ITEM_FIRST_ARMOR) {
        icon = 2;
    } else if (item < ITEM_FLAG_BASE + ITEM_FIRST_SHOES) {
        icon = 3;
    } else if (item < ITEM_FLAG_BASE + ITEM_FIRST_KEY) {
        icon = 4;
    } else if (item < 0x400) {
        index = item - (ITEM_FLAG_BASE + ITEM_FIRST_KEY);
        icon = g_keyItemMenuInfo[index].icon;
        if (icon == 0) {
            return 0;
        }
    } else {
        index = item - 0x400;
        icon = g_specialItemMenuInfo[index].icon;
        if (icon == 0) {
            return 0;
        }
    }
    primitive = g_nextPacket;
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    if (dimmed != 0)
        color = 0x606060;
    else
        color = COLOR_NEUTRAL;
    *g_nextPacket = PACKET_TAG(primitive + 2, 1);
    primitive[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
    primitive[2] = PACKET_TAG(PACKET_AT(*orderingTable & 0xffffff), 3);
    primitive[3] = color & 0xffffff | 0x7c000000;
    primitive[4] = (int)screenY << 16 | screenX & 0xffff;
    primitive[5] = g_itemIconTextures[icon];
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    primitive += 6;
    g_nextPacket = primitive;
    return 1;
}

/* 0x801D8354 */
int MoveListCursor(SubScreenMenu *menu)
{
    short result;
    short x;
    short y;
    signed char slide;
    result = 0;
    if (menu->listCursorSlide != 0) {
        if (menu->listCursorSlide > 0) {
            menu->listCursorSlide--;
        } else {
            menu->listCursorSlide++;
        }
        return 0;
    }
    if (menu->listScrollSlide != 0) {
        if ((menu->listScrollSlide < 0 ? -menu->listScrollSlide : menu->listScrollSlide) < 3) {
            if (menu->listScrollSlide > 0) {
                if (--menu->listScrollSlide == 0) {
                    menu->listTop++;
                }
            } else {
                if (++menu->listScrollSlide == 0) {
                    menu->listTop--;
                }
            }
        } else {
            if (menu->listScrollSlide > 0) {
                menu->listScrollSlide -= 3;
                menu->listTop++;
            } else {
                menu->listScrollSlide += 3;
                menu->listTop--;
            }
        }
        return 0;
    }
    x = menu->listCursor;
    y = menu->listTop;
    { /* native UI */
        int scroll = SubScreenUIListScroll(), pointedRow, pointedColumn;
        if (scroll != 0 && menu->listCount > menu->visibleRows) {
            y += scroll;
            if (y < 0) {
                y = 0;
            }
            if (y > menu->listCount - menu->visibleRows) {
                y = menu->listCount - menu->visibleRows;
            }
        } else if (SubScreenUIPointedItem(&pointedRow, &pointedColumn)) {
            x = pointedRow;
        }
    } /* end of native UI */
    {
        if ((g_controller0.held & PAD_R1) == 0 || (g_controller0.held & PAD_L1) == 0) {
            if (g_controller0.repeat & PAD_R1) {
                if (x == menu->visibleRows - 1) {
                    y = menu->visibleRows + y - 1;
                } else {
                    x = menu->visibleRows - 1;
                }
            }
            if (g_controller0.repeat & PAD_L1) {
                if (x == 0) {
                    y += 1 - menu->visibleRows;
                } else {
                    x = 0;
                }
            }
        }
        if (g_controller0.repeat & PAD_UP) {
            x--;
        }
        if (g_controller0.repeat & PAD_DOWN) {
            x++;
        }
        if (y < 0) {
            x = 0;
            y = 0;
        }
        if (x < 0) {
            if (x + y < 0) {
                y = 0;
            } else {
                y--;
            }
            x = 0;
        }
        if (menu->listCount > menu->visibleRows) {
            if (x + y >= menu->listCount) {
                x = menu->visibleRows - 1;
                y = menu->listCount - x - 1;
            } else if (x >= menu->visibleRows) {
                x = menu->visibleRows - 1;
                y++;
            }
        } else {
            y = 0;
            if (x >= menu->listCount) {
                x = menu->listCount - 1;
            }
        }
    }
    menu->listFocused = 1;
    if (x >= 0 && (x != menu->listCursor || y != menu->listTop)) {
        if (x != menu->listCursor) {
            menu->listCursorSlide = x - menu->listCursor;
            menu->listCursor = x;
        } else {
            slide = y - menu->listTop;
            menu->listScrollSlide = slide;
            if ((menu->listScrollSlide < 0 ? -menu->listScrollSlide : menu->listScrollSlide) > 1) {
                menu->listScrollSlide *= 3;
            } else {
                menu->listScrollSlide *= 2;
            }
        }
        PlaySound(SOUND_MENU_CURSOR);
    }
    if (g_controller0.pressed & CONFIRM_BUTTON) {
        result = 1;
    }
    if (g_controller0.pressed & CANCEL_BUTTON) {
        PlaySoundAlways(SOUND_MENU_CANCEL);
        menu->listFocused = 0;
        result = -1;
    }
    if (menu->listScrollSlide != 0) {
        result = 0;
    }
    return result;
}

/* 0x801D82B8 */
void ResetMenuCursor(SubScreenMenu *menu)
{
    menu->listFocused = 0;
    menu->cursor = 0;
    menu->listCursor = 0;
    menu->listTop = 0;
    menu->savedCursor = menu->cursor;
    menu->choicesSliding = 1;
    menu->choicesSlideStep = 0;
    menu->listCursorSlide = 0;
    menu->listScrollSlide = 0;
}

/* 0x801DAB24 */
void ChangeSpecialWeaponStatus(SubScreenMenu *menu)
{
    g_specialWeaponStatusSteps[menu->navigation.menu.step](menu);
    DrawMenuChoices(menu, g_specialWeaponStatusChoices, -1);
    DrawMenuWindow(menu, 12, 168, 296, 48, 0);
    if (menu->shownActor != 0 && (signed char)menu->shownActor->flags == 0) {
        menu->shownActor = 0;
    }
    ShowMenuActors(menu, 2, 3);
    menu->cursor = menu->savedCursor;
}

/* 0x801DB180 */
void ChangeBodyParts(SubScreenMenu *menu)
{
    g_bodyPartsSteps[menu->navigation.menu.step](menu);
    DrawMenuChoices(menu, g_bodyPartsChoices, -1);
    DrawBarriers(menu, 16, 122);
    DrawMenuWindow(menu, 12, 168, 296, 48, 0);
    menu->cursor = menu->savedCursor;
}

/* 0x800506B4 */
/* Loads the page's sector range from the disc. */
void LoadPageData(SubScreenMenu *subScreen, signed char page)
{
    const SubScreenPageData *pageData;
    if ((subScreen->pageDataState & 0xF) == page) {
        if (subScreen->pageDataState == (signed char)(page | 0x40)) {
            subScreen->pageDataState = page | 0x30;
            return;
        }
    } else {
        g_modelBufferIndex = subScreen->savedRenderBuffer;
        SelectActorRenderBuffer();
        pageData = &g_subScreenPageData[page - 1];
        QueueDiscFileRange(0x38, pageData->sectorOffset, pageData->sizeBytes);
        subScreen->pageDataState = page | 0x20;
    }
}

/* 0x801D6CE0 */
void ViewCurrentLocation(SubScreenMenu *menu)
{
    MapMenuData *map = (MapMenuData *)&g_mapScreenRuntimeState;
    ControllerState *controller;
    uint8_t speed;
    uint8_t floor;
    uint32_t scrollEdges;
    scrollEdges = 0;
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            controller = &g_controller0;
            speed = (controller->held & PAD_SQUARE) ? 8 : 2;
            if (controller->held & PAD_LEFT) {
                map->screen.scrollX -= speed;
            }
            if (controller->held & PAD_RIGHT) {
                map->screen.scrollX += speed;
            }
            if (controller->held & PAD_UP) {
                map->screen.scrollY -= speed;
            }
            if (controller->held & PAD_DOWN) {
                map->screen.scrollY += speed;
            }
            { /* native UI */
                int right, lower;
                if (SubScreenUIMapDrag(&right, &lower)) {
                    map->screen.scrollX -= right;
                    map->screen.scrollY -= lower;
                }
            } /* end of native UI */
            scrollEdges = ClampMapScroll();
            if (controller->pressed & PAD_TRIANGLE) {
                map->runtime.initialized = 0;
            } else {
                if (controller->pressed & PAD_R1) {
                    if (map->screen.floor == 0)
                        floor = 0;
                    else
                        floor = map->screen.floor - 1;
                    map->screen.floor = floor;
                }
                if (g_controller0.pressed & PAD_L1) {
                    if (map->screen.floor == map->screen.floorCount - 1) {
                        floor = map->screen.floorCount - 1;
                    } else {
                        floor = map->screen.floor + 1;
                    }
                    map->screen.floor = floor;
                }
            }
            if (g_controller0.pressed & CONFIRM_BUTTON)
                break;
            if (g_controller0.pressed & CANCEL_BUTTON)
                menu->navigation.menu.step = 2;
            break;
        case 2:
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    DrawMapScrollArrows(0x80, scrollEdges);
    menu->cursor = menu->savedCursor;
    DrawStageLocationName();
}

/* 0x801E2844 */
uint8_t g_bodyPartsMenuNextSteps[4] = { 3, 4, 5, 2 };

/* 0x801E21CC */
uint8_t g_itemPageNextSteps[4] = { 3, 4, 2, 0 };

/* 0x801E21D0 */
uint8_t g_itemPageListKinds[4] = { 0, 1, 2, 0 };

/* 0x801E0F90 */
uint32_t g_itemIconTextures[14] = {
    0x7F1100C0, 0x7F110080, 0x7F1100A0, 0x7F1100B0, 0x7F110090, 0x7F1100D0, 0x7F1100E0,
    0x7F1100F0, 0x7F111070, 0x7F521080, 0x7F121090, 0x7F1110A0, 0x7F5310B0, 0x7F9310C0
};

/* JP 0x801E2810; US 0x801E2A00 */
void (*g_specialWeaponStatusSteps[5])(SubScreenMenu *menu) = {
    RunSpecialWeaponStatusMenu, RunSpecialWeaponStatusMenu, RunSpecialWeaponStatusMenu,
    SwitchHandAndSpecialWeapon, ViewSpecialWeaponStatus,
};

/* 0x801E26D0 */
MenuChoice g_specialWeaponStatusChoices[3] = {
    { .data = { .header = { 2, 2, 0, 0, 0, 0, 1 } } },
    { .data = { .icon = { 128, 32, 0x4060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 200, 32, 0x5060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x801E26F4 */
MenuChoice g_bodyPartsChoices[4] = {
    { .data = { .header = { 3, 2, 0, 0, 0, 0, 1 } } },
    { .data = { .icon = { 128, 32, 0x7060, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 184, 32, 0x7030, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
    { .data = { .icon = { 240, 32, 0x7000, 0x7F12, ((uint32_t)16 << 16) | 48 } } },
};

/* 0x80070C44 */
AreaName g_areaNames[394] = {
    { 0x0002, 0x0100 }, { 0x0003, 0x0100 }, { 0x0004, 0x0201 }, { 0x0104, 0x8202 }, { 0x0204, 0x0203 },
    { 0x0005, 0x0204 }, { 0x0105, 0x0205 }, { 0x0205, 0x0206 }, { 0x0006, 0x0207 }, { 0x0106, 0x0208 },
    { 0x0206, 0x0209 }, { 0x0306, 0x020a }, { 0x0406, 0x020b }, { 0x0506, 0x020c }, { 0x0007, 0x020d },
    { 0x0107, 0x020e }, { 0x0207, 0x020f }, { 0x0008, 0x0b22 }, { 0x0108, 0x0b24 }, { 0x0009, 0x0310 },
    { 0x000a, 0x0b20 }, { 0x010a, 0x0b21 }, { 0x020a, 0x0b40 }, { 0x030a, 0x0b20 }, { 0x040a, 0x0b40 },
    { 0x000b, 0x0b26 }, { 0x010b, 0x0b26 }, { 0x000c, 0x0b25 }, { 0x010c, 0x0b23 }, { 0x020c, 0x0b23 },
    { 0x000d, 0x0318 }, { 0x010d, 0x0318 }, { 0x000e, 0x0318 }, { 0x010e, 0x0318 }, { 0x020e, 0x0318 },
    { 0x000f, 0x9448 }, { 0x010f, 0x1448 }, { 0x020f, 0x1448 }, { 0x030f, 0x1448 }, { 0x040f, 0x1448 },
    { 0x050f, 0x1449 }, { 0x060f, 0x1449 }, { 0x070f, 0x1449 }, { 0x080f, 0x1449 }, { 0x090f, 0x1449 },
    { 0x0a0f, 0x144a }, { 0x0b0f, 0x144a }, { 0x0c0f, 0x144a }, { 0x0010, 0x0419 }, { 0x0110, 0x0419 },
    { 0x0011, 0x0419 }, { 0x0012, 0x904a }, { 0x0112, 0x104a }, { 0x0212, 0x104a }, { 0x0312, 0x104a },
    { 0x0412, 0x104a }, { 0x0512, 0x104a }, { 0x0013, 0x1049 }, { 0x0113, 0x1049 }, { 0x0213, 0x1049 },
    { 0x0313, 0x1049 }, { 0x0413, 0x1049 }, { 0x0513, 0x1049 }, { 0x0613, 0x1049 }, { 0x0713, 0x1049 },
    { 0x0813, 0x1049 }, { 0x0913, 0x1049 }, { 0x0a13, 0x1049 }, { 0x0014, 0x1048 }, { 0x0114, 0x1048 },
    { 0x0214, 0x1048 }, { 0x0314, 0x1048 }, { 0x0414, 0x1048 }, { 0x0015, 0x0729 }, { 0x0016, 0x0729 },
    { 0x0017, 0x0727 }, { 0x0018, 0x0728 }, { 0x0118, 0x0728 }, { 0x0218, 0x070e }, { 0x0019, 0x0729 },
    { 0x0119, 0x0712 }, { 0x001a, 0x0d2a }, { 0x011a, 0x0d21 }, { 0x001b, 0x0d20 }, { 0x011b, 0x0d2b },
    { 0x021b, 0x0d2c }, { 0x031b, 0x0d23 }, { 0x041b, 0x0d2d }, { 0x001d, 0x0419 }, { 0x011d, 0x0419 },
    { 0x021d, 0x0419 }, { 0x001e, 0x0207 }, { 0x011e, 0x020a }, { 0x021e, 0x020b }, { 0x001f, 0x082e },
    { 0x0020, 0x0813 }, { 0x0120, 0x0e23 }, { 0x0021, 0x081b }, { 0x0022, 0x081b }, { 0x0023, 0x081b },
    { 0x0024, 0x061a }, { 0x0124, 0x0611 }, { 0x0224, 0x0c2f }, { 0x0025, 0x0611 }, { 0x0125, 0x0c20 },
    { 0x0225, 0x0c21 }, { 0x0325, 0x0c23 }, { 0x0425, 0x0c23 }, { 0x0625, 0x0611 }, { 0x0026, 0x9248 },
    { 0x0126, 0x1248 }, { 0x0226, 0x1248 }, { 0x0326, 0x1248 }, { 0x0426, 0x1248 }, { 0x0526, 0x1249 },
    { 0x0626, 0x124a }, { 0x0027, 0x124a }, { 0x0127, 0x124a }, { 0x0227, 0x124a }, { 0x0327, 0x124a },
    { 0x0427, 0x124a }, { 0x0527, 0x124a }, { 0x0627, 0x124a }, { 0x0727, 0x124a }, { 0x0827, 0x124a },
    { 0x0028, 0x1248 }, { 0x0128, 0x1248 }, { 0x0228, 0x1248 }, { 0x0328, 0x1248 }, { 0x0428, 0x1248 },
    { 0x0528, 0x1248 }, { 0x0029, 0x0914 }, { 0x0129, 0x0f32 }, { 0x002a, 0x0914 }, { 0x012a, 0x0914 },
    { 0x022a, 0x0914 }, { 0x032a, 0x0914 }, { 0x042a, 0x0914 }, { 0x002b, 0x0914 }, { 0x012b, 0x0914 },
    { 0x022b, 0x0914 }, { 0x032b, 0x0914 }, { 0x002c, 0x0914 }, { 0x002d, 0x9348 }, { 0x012d, 0x1348 },
    { 0x022d, 0x1348 }, { 0x032d, 0x1348 }, { 0x042d, 0x1348 }, { 0x052d, 0x1348 }, { 0x062d, 0x1348 },
    { 0x072d, 0x1348 }, { 0x082d, 0x1348 }, { 0x002e, 0x1349 }, { 0x012e, 0x1349 }, { 0x022e, 0x1349 },
    { 0x032e, 0x1349 }, { 0x042e, 0x1349 }, { 0x052e, 0x1349 }, { 0x062e, 0x1349 }, { 0x072e, 0x1349 },
    { 0x082e, 0x1349 }, { 0x092e, 0x1349 }, { 0x0a2e, 0x1349 }, { 0x0b2e, 0x134a }, { 0x002f, 0x134b },
    { 0x012f, 0x134b }, { 0x022f, 0x134b }, { 0x032f, 0x134b }, { 0x042f, 0x134b }, { 0x052f, 0x134b },
    { 0x062f, 0x134c }, { 0x072f, 0x134c }, { 0x082f, 0x134c }, { 0x0030, 0x0830 }, { 0x0130, 0x0830 },
    { 0x0230, 0x0830 }, { 0x0031, 0x0830 }, { 0x0131, 0x0830 }, { 0x0032, 0x0c31 }, { 0x0033, 0x124a },
    { 0x0034, 0x124a }, { 0x0134, 0x124a }, { 0x0234, 0x124a }, { 0x0334, 0x124a }, { 0x0434, 0x124a },
    { 0x0534, 0x124a }, { 0x0035, 0x9148 }, { 0x0135, 0x1148 }, { 0x0235, 0x1148 }, { 0x0335, 0x114c },
    { 0x0435, 0x114c }, { 0x0535, 0x114c }, { 0x0036, 0x1149 }, { 0x0136, 0x1149 }, { 0x0236, 0x1149 },
    { 0x0336, 0x1149 }, { 0x0436, 0x1149 }, { 0x0536, 0x1149 }, { 0x0636, 0x1149 }, { 0x0736, 0x1149 },
    { 0x0836, 0x1149 }, { 0x0936, 0x1149 }, { 0x0a36, 0x1149 }, { 0x0b36, 0x1149 }, { 0x0c36, 0x1149 },
    { 0x0d36, 0x1149 }, { 0x0037, 0x114a }, { 0x0137, 0x114a }, { 0x0237, 0x114a }, { 0x0337, 0x114a },
    { 0x0437, 0x114a }, { 0x0537, 0x114a }, { 0x0637, 0x114a }, { 0x0737, 0x114a }, { 0x0837, 0x114a },
    { 0x0937, 0x114a }, { 0x0a37, 0x114a }, { 0x0b37, 0x114a }, { 0x0c37, 0x114a }, { 0x0d37, 0x114a },
    { 0x0e37, 0x114a }, { 0x0f37, 0x114a }, { 0x0038, 0x114b }, { 0x0138, 0x114b }, { 0x0238, 0x114b },
    { 0x0338, 0x114b }, { 0x0438, 0x114b }, { 0x0538, 0x114b }, { 0x0638, 0x114b }, { 0x0738, 0x114b },
    { 0x0838, 0x114b }, { 0x0938, 0x114b }, { 0x0a38, 0x114b }, { 0x0b38, 0x114b }, { 0x0c38, 0x114b },
    { 0x0d38, 0x114b }, { 0x003b, 0x0914 }, { 0x013b, 0x0914 }, { 0x003c, 0x0914 }, { 0x013c, 0x0914 },
    { 0x023c, 0x0f41 }, { 0x033c, 0x0f22 }, { 0x043c, 0x0914 }, { 0x003d, 0x0533 }, { 0x013d, 0x0534 },
    { 0x023d, 0x0534 }, { 0x033d, 0x0534 }, { 0x003e, 0x0535 }, { 0x013e, 0x0536 }, { 0x023e, 0x0537 },
    { 0x033e, 0x0534 }, { 0x043e, 0x0534 }, { 0x053e, 0x0534 }, { 0x003f, 0x0527 }, { 0x013f, 0x0520 },
    { 0x0040, 0x0a38 }, { 0x0140, 0x0a39 }, { 0x0240, 0x0a3a }, { 0x0340, 0x0a3a }, { 0x0440, 0x0a3a },
    { 0x0540, 0x0a3a }, { 0x0640, 0x0a3a }, { 0x0740, 0x0a3a }, { 0x0840, 0x0a3a }, { 0x0940, 0x0a3a },
    { 0x0a40, 0x0a3a }, { 0x0b40, 0x0a3a }, { 0x0c40, 0x0a3a }, { 0x0d40, 0x0a3a }, { 0x0041, 0x1949 },
    { 0x0141, 0x1949 }, { 0x0241, 0x1949 }, { 0x0341, 0x1949 }, { 0x0441, 0x1949 }, { 0x0541, 0x1949 },
    { 0x0641, 0x1949 }, { 0x0741, 0x1949 }, { 0x0841, 0x1949 }, { 0x0941, 0x1949 }, { 0x0a41, 0x1949 },
    { 0x0b41, 0x1949 }, { 0x0c41, 0x1949 }, { 0x0d41, 0x1949 }, { 0x0e41, 0x1949 }, { 0x0042, 0x1948 },
    { 0x0142, 0x1948 }, { 0x0242, 0x1948 }, { 0x0342, 0x1948 }, { 0x0442, 0x1948 }, { 0x0542, 0x1948 },
    { 0x0642, 0x1948 }, { 0x0742, 0x1948 }, { 0x0842, 0x1948 }, { 0x0942, 0x1948 }, { 0x0a42, 0x1948 },
    { 0x0b42, 0x1948 }, { 0x0c42, 0x1948 }, { 0x0d42, 0x1948 }, { 0x0e42, 0x1948 }, { 0x0f42, 0x1948 },
    { 0x0043, 0x1a4b }, { 0x0143, 0x1a4b }, { 0x0243, 0x1a4b }, { 0x0343, 0x1a4b }, { 0x0443, 0x1a4b },
    { 0x0044, 0x1a4d }, { 0x0144, 0x1a4d }, { 0x0244, 0x1a4d }, { 0x0344, 0x1a4d }, { 0x0444, 0x1a4d },
    { 0x0045, 0x1a4e }, { 0x0145, 0x1a4e }, { 0x0245, 0x1a4e }, { 0x0345, 0x1a4e }, { 0x0445, 0x1a4e },
    { 0x0545, 0x1a4e }, { 0x0047, 0x0b3b }, { 0x0147, 0x0b3b }, { 0x0247, 0x0b3c }, { 0x0048, 0x093d },
    { 0x0148, 0x091c }, { 0x004a, 0x1b50 }, { 0x014a, 0x1b50 }, { 0x024a, 0x1b50 }, { 0x034a, 0x1b50 },
    { 0x044a, 0x1b50 }, { 0x054a, 0x1b50 }, { 0x064a, 0x1b50 }, { 0x054b, 0x053e }, { 0x004c, 0x1a4f },
    { 0x014c, 0x1a4f }, { 0x024c, 0x1a4f }, { 0x034c, 0x1a4f }, { 0x044c, 0x1a42 }, { 0x004d, 0x9848 },
    { 0x014d, 0x1848 }, { 0x024d, 0x1848 }, { 0x034d, 0x1848 }, { 0x044d, 0x1848 }, { 0x054d, 0x1848 },
    { 0x064d, 0x1848 }, { 0x074d, 0x1848 }, { 0x084d, 0x1848 }, { 0x004e, 0x9548 }, { 0x014e, 0x1548 },
    { 0x024e, 0x1548 }, { 0x034e, 0x1548 }, { 0x044e, 0x1548 }, { 0x054e, 0x1548 }, { 0x064e, 0x1548 },
    { 0x074e, 0x1548 }, { 0x084e, 0x1548 }, { 0x094e, 0x1548 }, { 0x004f, 0x9648 }, { 0x014f, 0x1648 },
    { 0x024f, 0x1648 }, { 0x034f, 0x1648 }, { 0x044f, 0x1648 }, { 0x054f, 0x1648 }, { 0x064f, 0x1648 },
    { 0x074f, 0x1648 }, { 0x084f, 0x1648 }, { 0x094f, 0x1648 }, { 0x0a4f, 0x1648 }, { 0x0b4f, 0x1648 },
    { 0x0c4f, 0x1648 }, { 0x0d4f, 0x1649 }, { 0x0050, 0x9748 }, { 0x0150, 0x1748 }, { 0x0250, 0x1748 },
    { 0x0350, 0x1748 }, { 0x0450, 0x1748 }, { 0x0550, 0x1748 }, { 0x0650, 0x1748 }, { 0x0750, 0x1748 },
    { 0x0850, 0x1748 }, { 0x0950, 0x1748 }, { 0x0a50, 0x1748 }, { 0x0b50, 0x1748 }, { 0x0c50, 0x1748 },
    { 0x0d50, 0x1748 }, { 0x0e50, 0x1748 }, { 0x0f50, 0x1748 }, { 0x0051, 0x1549 }, { 0x0151, 0x1549 },
    { 0x0251, 0x1549 }, { 0x0056, 0x0a3f }, { 0x0058, 0x1a4c }, { 0x0158, 0x1a4c }, { 0x0258, 0x1a4c },
    { 0x0358, 0x1a4c }, { 0x0458, 0x1a4c }, { 0x005c, 0x1a00 }, { 0x00ff, 0x0000 },
};

/* 0x80050758 */
uint32_t WaitForPageData(SubScreenMenu *subScreen)
{
    switch (subScreen->pageDataState & 0xF0) {
        /* Any number from 1 to 0x1F compiles the same here. */
        case 0x10:
            break;
        case 0x20:
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED) {
                break;
            }
            subScreen->pageDataState = (subScreen->pageDataState & 0xF) | 0x30;
        case 0x30:
            subScreen->pageDataState = (subScreen->pageDataState & 0xF) | 0x40;
            return 1;
        default:
            break;
    }
    return 0;
}

/* 0x8005123C */
uint32_t ClampMapScroll(void)
{
    MapScreen *map = &g_mapScreenState;
    short cx, cy;
    short dx, dy;
    short l, r, t, b;
    uint32_t scrollEdges;
    scrollEdges = 0xf;
    cx = (map->scrollMaxX + map->scrollMinX) >> 1;
    cy = (map->scrollMaxY + map->scrollMinY) >> 1;
    dx = map->scrollMaxX - map->scrollMinX < 0 ? map->scrollMinX - map->scrollMaxX : map->scrollMaxX - map->scrollMinX;
    dy = map->scrollMaxY - map->scrollMinY < 0 ? map->scrollMinY - map->scrollMaxY : map->scrollMaxY - map->scrollMinY;
    dx = (dx - map->windowW) >> 1;
    if (dx < 0) {
        dx = 0;
    }
    dy = (dy - map->windowH) >> 1;
    if (dy < 0) {
        dy = 0;
    }
    l = cx - dx;
    r = cx + dx;
    t = cy - dy;
    b = cy + dy;
    if (l == r) {
        map->scrollX = l;
        scrollEdges &= ~0xc;
    } else {
        if (map->scrollX <= l) {
            map->scrollX = l;
            scrollEdges &= ~4;
        }
        if (map->scrollX >= r) {
            map->scrollX = r;
            scrollEdges &= ~8;
        }
    }
    if (t == b) {
        map->scrollY = t;
        scrollEdges &= ~3;
    } else {
        if (map->scrollY <= t) {
            map->scrollY = t;
            scrollEdges &= ~1;
        }
        if (map->scrollY >= b) {
            map->scrollY = b;
            scrollEdges &= ~2;
        }
    }
    return scrollEdges;
}

/* 0x801E0264 */
void RestoreDefaultOptions(SubScreenMenu *menu)
{
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            OpenMessageBox(0, g_restoreDefaultsMessages, MESSAGE_RESTORE_DEFAULTS_CONFIRM);
            menu->navigation.menu.step = 4;
        case 4:
            if (GetMessageBoxStatus(0) == 0) {
                switch (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) {
                    case 0:
                    case 2:
                        menu->navigation.menu.step = 2;
                        break;
                    case 1:
                        menu->navigation.menu.step = 3;
                        break;
                }
            }
            break;
        case 3: {
            GameplayState *settings = &g_gameplayState;
            settings->buttonSettings.values.analogButtonLayout = 0;
            settings->buttonSettings.values.buttonLayout = 0;
            settings->buttonSettings.values.invertLook = 0;
            settings->autoLockSettings.values.mainWeaponAutoLockOn = 0;
            settings->autoLockSettings.values.specialWeaponAutoLockOn = 0;
            settings->buttonSettings.values.vibrationOff = 0;
#if MML2_REGION_JP
            settings->messageRubyEnabled = 1;
#else
            settings->messageRubyEnabled = 0;
#endif
            settings->monoSound = 0;
            if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
                CopyDefaultButtonLayout(&g_player, 3);
            } else {
                CopyDefaultButtonLayout(&g_player, 0);
            }
            g_musicVolume = AUDIO_MAX_VOLUME;
            g_effectsVolume = AUDIO_MAX_VOLUME;
            g_screenPositionX = 0;
            g_screenPositionY = 0;
            SetDrawBufferScreenPosition(&g_drawBuffers[0]);
            SetDrawBufferScreenPosition(&g_drawBuffers[1]);
        }
        case 2:
            ReturnToPreviousMenu(menu, 2);
    }
    menu->cursor = menu->savedCursor;
}

/* 0x8004F478 */
void RunSubScreenMenu(SubScreenMenu *menu)
{
    Player *player = &g_player;
    int i;

    switch (menu->navigation.menu.page) {
        case 0:
            menu->navigation.menu.page = 1;
        case 1:
            MoveMenuCursor(menu, 1);
            if (g_controller0Pressed & (g_englishVersion ? PAD_CIRCLE : PAD_TRIANGLE))
            {
                if (player->specialWeaponMode != 0) {
                    menu->navigation.menu.page = 50;
                    menu->navigation.menu.step = 0;
                    break;
                }
            } else if (g_controller0Pressed & CONFIRM_BUTTON) {
                if (g_subScreenPages[menu->cursor] == 2) {
                    menu->navigation.menu.page = 2;
                } else {
                    menu->navigation.menu.page = 3;
                }
                break;
            } else if (g_controller0Pressed & CANCEL_BUTTON) {
                menu->cursor = 6;
                break;
            }
            break;
        case 2:
            RedrawLastFrame(menu);
            menu->navigation.menu.screen = 2;
            menu->navigation.menu.page = 0;
            break;
        case 3:
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED) {
                break;
            }
            menu->navigation.menu.page = 4;
        case 4:
            LoadPageData(menu, menu->cursor + 1);
            menu->navigation.menu.page = 10;
        case 10:
            if (WaitForPageData(menu) != 0) {
                *(uint32_t *)&menu->navigation = 0;
                menu->navigation.menu.screen = g_subScreenPages[menu->cursor];
            }
            break;
        case 50:
            MoveMenuCursor(menu, 1);
            switch (menu->navigation.menu.step) {
                case 0:
                    menu->navigation.menu.step++;
                case 1:
                    for (i = 3; i < 18; i++) {
                        if (IsGameFlagSet(i + ITEM_FLAG_BASE) != 0) {
                            break;
                        }
                    }
                    if (i == 18) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_NONE_TO_SWAP);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    if (player->variant != 0) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_LOCKED_FOR_CHARACTER);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    if (player->carryFlags != 0 || player->action == PLAYER_ACTION_LIFT) {
                        OpenMessageBox(1, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_LOCKED_WHILE_LIFTING);
                        menu->navigation.menu.step = 10;
                        break;
                    }
                    menu->navigation.menu.step++;
                case 2:
                    if (player->specialWeaponAllowed != 0) {
                        player->specialWeaponAllowed = 0;
                    } else {
                        player->specialWeaponAllowed = 1;
                    }
                    SelectSpecialWeaponMode(player->specialWeaponMode);
                    PlaySoundAlways(SOUND_MENU_CONFIRM);
                    menu->navigation.menu.page = 1;
                    menu->navigation.menu.step = 0;
                    break;
                case 10:
                    if (GetMessageBoxStatus(1) == 0) {
                        menu->navigation.menu.page = 1;
                        menu->navigation.menu.step = 0;
                    }
            }
    }
    DrawSubScreenMenu(menu);
}

/* 0x80050F64 */
void MoveMenuCursor(SubScreenMenu *menu, unsigned int depth)
{
    signed char *choice;
    MenuTreeNode *node;
    MenuTreeNode *nodes;
    void *helpText;
    signed char clampCursor;
    int cursor;
    unsigned int i;
    node = 0;
    helpText = 0;
    clampCursor = 0;
    menu->confirmed = 0;
    cursor = menu->cursor;
    nodes = g_subScreenMenuTree;
    i = depth;
    choice = menu->navigation.levels;
    while (i-- > 0) {
        if (*choice <= 2) {
            break;
        }
        node = &nodes[*choice - 2];
        if (node->flags != 0) {
            nodes = node->ptr;
        } else {
            helpText = node->ptr;
        }
        if (helpText != 0) {
            nodes = node;
            break;
        }
        choice++;
    }
    if (helpText == 0) {
        if (node != 0 && (node->flags & 2)) {
            nodes = node;
            if (!(node->flags & 1)) {
                clampCursor = 1;
            }
        } else {
            helpText = nodes->ptr;
        }
    }
    if (menu->cursorSlide != 0) {
        if (menu->cursorSlide > 0) {
            menu->cursorSlide--;
        } else {
            menu->cursorSlide++;
        }
        if (helpText != 0) {
            OpenMessageBox(0, helpText, cursor);
        }
    } else {
        { /* native UI */
            int level = 0, pointed;
            while (level < (int)depth && menu->navigation.levels[level] > 2) {
                level++;
            }
            pointed = SubScreenUIPointedChoice(level);
            if (pointed >= nodes->first && pointed < nodes->end) {
                cursor = pointed;
            }
        } /* end of native UI */
        if (nodes->horizontal != 0) {
            if (g_controller0.repeat & PAD_LEFT) {
                cursor--;
            }
            if (g_controller0.repeat & PAD_RIGHT) {
                cursor++;
            }
        } else {
            if (g_controller0.repeat & PAD_UP) {
                cursor--;
            }
            if (g_controller0.repeat & PAD_DOWN) {
                cursor++;
            }
        }
        if (clampCursor) {
            if (cursor < nodes->first) {
                cursor = nodes->first;
            }
            if (cursor > nodes->end - 1) {
                cursor = nodes->end - 1;
            }
        } else {
            if (cursor < nodes->first) {
                cursor = nodes->end - 1;
            }
            if (cursor > nodes->end - 1) {
                cursor = nodes->first;
            }
        }
        if (cursor != menu->cursor) {
            if (cursor > menu->cursor) {
                menu->cursorSlide = -4;
            } else {
                menu->cursorSlide = 4;
            }
            PlaySound(SOUND_MENU_CURSOR);
        }
        menu->cursor = menu->savedCursor = cursor;
        if (helpText != 0) {
            OpenMessageBox(0, helpText, cursor);
        }
        if (g_controller0.pressed & CONFIRM_BUTTON) {
            PlaySoundAlways(SOUND_MENU_CONFIRM);
            menu->confirmed = 1;
        }
        if (g_controller0.pressed & CANCEL_BUTTON) {
            PlaySoundAlways(SOUND_MENU_CANCEL);
            choice = menu->navigation.levels;
            while (depth-- > 0) {
                choice++;
            }
            *choice = 2;
            menu->confirmed = -1;
        }
    }
}
