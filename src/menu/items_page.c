#include "area_signal.h"
#include "controller.h"
#include "display_options.h"
#include "draw_env.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "items_page.h"
#include "libgpu.h"
#include "life_and_energy.h"
#include "main_draw_commands.h"
#include "main_video.h"
#include "math_macros.h"
#include "menu_data.h"
#include "menu_drawing.h"
#include "menu_drawing_data.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "ps1_libgpu.h"
#include "sound_names.h"
#include "state_tables.h"
#include "sub_screen_tables.h"
#include "texture_pages.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x801DA79C */
uint32_t ReadLetter(SubScreenMenu *menu)
{
    uint32_t choice;
    int opened;
    switch (menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
        case 1:
            g_messageItem = (uint16_t)menu->selectedItem;
            opened = OpenMessageBox(1, g_subScreenMessages, MESSAGE_SUB_SCREEN_READ_ASK);
            if (opened == -1)
                break;
            menu->navigation.menu.subStep++;
        case 2:
            if (GetMessageBoxStatus(1) == 0) {
                choice = g_messageGlobalFlags >> 4 & 0xf;
                if (choice == 0) {
                    menu->navigation.menu.subStep++;
                } else if (choice < 3) {
                    return 0xffffffff;
                }
            }
            break;
        case 3:
            switch (menu->selectedItem) {
                case ITEM_FLAG_BASE + ITEM_SERVBOT_LETTER_1:
                    menu->resultMessage = MESSAGE_SUB_SCREEN_SERVBOT_20_LETTER;
                    break;
                case ITEM_FLAG_BASE + ITEM_SERVBOT_LETTER_2:
                    menu->resultMessage = MESSAGE_SUB_SCREEN_SERVBOT_32_LETTER;
                    break;
                case ITEM_FLAG_BASE + ITEM_TWINS_LETTER_1:
                    menu->resultMessage = MESSAGE_SUB_SCREEN_KITO_KIDS_LETTER_1;
                    break;
                case ITEM_FLAG_BASE + ITEM_TWINS_LETTER_2:
                    menu->resultMessage = MESSAGE_SUB_SCREEN_KITO_KIDS_LETTER_2;
                    break;
                case ITEM_FLAG_BASE + ITEM_TWINS_LETTER_3:
                default:
                    menu->resultMessage = MESSAGE_SUB_SCREEN_KITO_KIDS_LETTER_3;
            }
            opened = OpenMessageBox(1, g_subScreenMessages, (short)(signed char)menu->resultMessage);
            if (opened == -1)
                break;
            menu->navigation.menu.subStep++;
        case 4:
            if (GetMessageBoxStatus(1) == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

/* 0x801DA508 */
int UseHyperCartridge(SubScreenMenu *menu)
{
    uint32_t choice;
    int opened;
    switch ((signed char)menu->navigation.menu.subStep) {
        case 0:
            menu->navigation.menu.subStep++;
        case 1:
            g_messageItem = menu->selectedItem;
            opened = OpenMessageBox(1, g_subScreenMessages, MESSAGE_SUB_SCREEN_USE_ENERGY_ITEM_ASK);
            if (opened != -1) {
                menu->navigation.menu.subStep++;
            } else {
                break;
            }
        case 2:
            if (GetMessageBoxStatus(1) != 0) {
                break;
            }
            choice = g_messageGlobalFlags >> 4 & 0xf;
            if (choice == 0) {
                menu->navigation.menu.subStep++;
                break;
            }
            if (choice < 3) {
                return -1;
            }
            break;
        case 3:
            if (g_itemPagePlayer->specialWeaponReserve == g_itemPagePlayer->specialWeaponMaxReserve) {
                menu->resultMessage = MESSAGE_SUB_SCREEN_ENERGY_ALREADY_FULL;
            } else {
                AdjustSpecialWeaponReserve(g_itemPagePlayer, g_itemPagePlayer->specialWeaponMaxReserve);
                ClearGameFlag(ITEM_FLAG_BASE + ITEM_HYPER_CARTRIDGE);
                SetGameFlag(SHOP_STOCK_FLAG_BASE + ITEM_HYPER_CARTRIDGE);
                menu->resultMessage = MESSAGE_SUB_SCREEN_ENERGY_RESTORED;
            }
            menu->navigation.menu.subStep++;
        case 4:
            opened = OpenMessageBox(1, g_subScreenMessages, (short)(signed char)menu->resultMessage);
            if (opened != -1) {
                menu->navigation.menu.subStep++;
            } else {
                break;
            }
            break;
        case 5:
            if (GetMessageBoxStatus(1) != 0) {
                break;
            }
            return 1;
    }
    return 0;
}

/* 0x801D9B90 */
int GetItemUseType(short item)
{
    short index;
    /* Never true: the range test needs || to reject numbers outside the item table. */
    if (item < 0x3D0 && item >= 0x480) {
        return 0;
    }
    if (item >= 0x400) {
        index = item - 0x400;
        return g_specialItemMenuInfo[index].useAction;
    }
    index = item - 0x3D0;
    return g_keyItemMenuInfo[index].useAction;
}

/* 0x801D9BE8 */
int IsItemUsable(short item)
{
    short index;
    /* Never true, as in GetItemUseType. */
    if (item < 0x3D0 && item >= 0x480) {
        return 0;
    }
    if (item >= 0x400) {
        index = item - 0x400;
        return g_specialItemMenuInfo[index].usable;
    }
    index = item - 0x3D0;
    return g_keyItemMenuInfo[index].usable;
}

/* 0x801D9454 */
void DrawItemList(SubScreenMenu *menu, int unused, uint32_t flags)
{
    SaveGameplayState *save = &g_saveGameplayState;
    int16_t *items = g_menuList;
    ScreenRect rect;
    uint32_t *packet, *ot;
    int y, i, x, column;
    short shownCount;
    uint8_t textColor, pulse;
    short listIndex;
    int item;
    short left = 12;
    short top = 50;
    short rows = 7;
    int native; /* native UI */

    DrawMenuWindow(menu, left, top, 296, 120, 1);
    native = DrawItemListUI(menu, flags); /* native UI */
    if (native) /* native UI */
        goto rowsDrawn; /* native UI */
    y = top + 4;
    if (menu->listScrollSlide != 0 && ABS(menu->listScrollSlide) < 3) {
        if (menu->listScrollSlide > 0) {
            switch (menu->listScrollSlide % 3) {
                case 1:
                    y -= 10;
                    break;
                case 2:
                    y -= 5;
                    break;
            }
        } else {
            switch (-menu->listScrollSlide % 3) {
                case 1:
                    y -= 5;
                    break;
                case 2:
                    y -= 10;
                    break;
            }
        }
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    shownCount = menu->itemCount - (menu->listTop << 1);
    shownCount = shownCount < rows * 2 ? shownCount : rows * 2;
    for (i = 0; i < rows * 2 + 2; i++) {
        listIndex = i + menu->listTop * 2;
        if (menu->listScrollSlide < 0)
            listIndex -= 2;
        if (items[listIndex] < 0)
            break;
        item = items[listIndex];
        column = i & 1;
        x = left + 5;
        if (column)
            x = left + 141;
        DrawItemIcon((short)x, y, item, flags & 2);
        textColor = IsItemUsable(item) ? 0 : 8;
        if (flags & 2)
            textColor = 8;
        if (item >= 0) {
            ParseMessageScriptSegment((textColor << 19) | (((y + 1) & 0x1ff) << 10) | ((x + 16) & 0x3FF),
                                      (uint8_t *)g_itemNames, item >= ITEM_FLAG_BASE ? item - ITEM_FLAG_BASE : item,
                                      0x10);
        }
        if (column)
            y += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    rect.x = left;
    rect.y = top + 5 + g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    rect.w = 296;
    rect.h = ((shownCount + 1) >> 1) * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &rect);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    DrawScrollBar(menu, left + 282, 50);
    rowsDrawn: /* native UI */
    if ((flags & 1) && menu->listFocused != 0 && menu->listCount > 0) {
        pulse = (g_frameCounter >> 1) & 0x1f;
        pulse = pulse <= 16 ? (pulse << 3) + 0x7f : 0xff - ((pulse - 16) << 3);
        textColor = pulse;
        x = left + 22 + menu->cursor * 136;
        y = top + 5 + menu->listCursor * 16;
        if (!native) { /* native UI */
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[4];
        packet[0] = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 3);
        PRIM_RGBC((TILE *)packet) = textColor | 0x60000000;
        PRIM_XY((TILE *)packet, 0) = (y << 16) | (x & 0xFFFF);
        PRIM_WH((TILE *)packet) = GPU_WH(120, 14);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += 4;
        g_nextPacket = packet;
        } /* end of native UI */
        listIndex = menu->cursor + (menu->listCursor + menu->listTop) * 2;
        item = g_menuList[listIndex];
        if (item >= 0)
            OpenMessageBox(3, g_itemDescriptions, item < ITEM_FLAG_BASE ? item : item - ITEM_FLAG_BASE);
        switch (item) {
            case 0: /* Any number below 0x400 compiles the same here. */
                break;
            case ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN:
                FormatTwoDigits(g_itemCountText.line.count, save->energyCanteenCharge);
                FormatTwoDigits(g_itemCountText.line.capacity, save->energyCanteenCapacity);
                ParseMessageScriptSegment(0x308E0, g_itemCountText.script, 0, 0);
                break;
            case ITEM_FLAG_BASE + ITEM_MEDICINE_BOTTLE:
                FormatTwoDigits(g_itemCountText.line.count, save->medicineDoses);
                FormatTwoDigits(g_itemCountText.line.capacity, save->medicineCapacity);
                ParseMessageScriptSegment(0x308E0, g_itemCountText.script, 0, 0);
                break;
        }
    }
}

/* 0x801D8F40 */
void ShowItemPage(SubScreenMenu *subScreen)
{
    g_itemPageSteps[subScreen->navigation.menu.page](subScreen);
    DrawPageFrame(subScreen, 1);
    subScreen->cursor = subScreen->savedCursor;
}

/* 0x801E1EF4 */
ItemMenuInfo g_keyItemMenuInfo[48] = {
    { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 11, 0, 0, 0 }, { 11, 0, 0, 0 },
    { 11, 0, 0, 0 }, { 11, 0, 0, 0 }, { 11, 0, 0, 0 }, { 12, 9, 0, 0 }, { 12, 9, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 8, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 8, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },
    { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },
    { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },  { 9, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 10, 8, 1, 0 }, { 10, 8, 1, 0 }, { 10, 8, 1, 0 },
    { 10, 8, 1, 0 }, { 10, 8, 1, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }
};

/* 0x801E1FB4 */
ItemMenuInfo g_specialItemMenuInfo[128] = {
    { 5, 1, 1, 0 },  { 5, 2, 1, 0 },  { 5, 3, 1, 0 }, { 12, 9, 0, 0 }, { 12, 9, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },
    { 6, 4, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 6, 4, 0, 0 },
    { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },
    { 6, 4, 0, 0 },  { 6, 5, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 5, 0, 0 },
    { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },  { 6, 5, 0, 0 },  { 6, 4, 0, 0 }, { 6, 4, 0, 0 },
    { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 5, 0, 0 }, { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 5, 0, 0 }, { 6, 4, 0, 0 },
    { 6, 4, 0, 0 },  { 6, 4, 0, 0 },  { 6, 4, 0, 0 }, { 6, 5, 0, 0 },  { 6, 4, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 7, 7, 0, 0 },  { 7, 7, 0, 0 }, { 13, 6, 0, 0 },
    { 13, 6, 0, 0 }, { 13, 6, 0, 0 }, { 5, 1, 1, 0 }, { 5, 1, 1, 0 },  { 7, 7, 0, 0 },  { 7, 7, 0, 0 }, { 7, 7, 0, 0 },
    { 7, 7, 0, 0 },  { 7, 0, 0, 0 },  { 7, 0, 0, 0 }, { 7, 1, 0, 0 },  { 7, 1, 0, 0 },  { 7, 1, 0, 0 }, { 7, 1, 0, 0 },
    { 8, 0, 0, 0 },  { 8, 0, 0, 0 },  { 8, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 7, 0, 0, 0 },
    { 7, 0, 0, 0 },  { 7, 0, 0, 0 },  { 7, 0, 0, 0 }, { 7, 0, 0, 0 },  { 7, 0, 0, 0 },  { 7, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 5, 0, 0, 0 },  { 5, 0, 0, 0 }, { 5, 0, 0, 0 },  { 0, 0, 0, 0 },  { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },  { 0, 0, 0, 0 }
};

/* 0x801E21B4 */
Player *g_itemPagePlayer = &g_player;

/* 0x801E21B8 */
void (*g_itemPageSteps[5])(SubScreenMenu *menu) = {
    RunItemPageMenu, RunItemPageMenu, RunItemPageMenu, ShowItemList, ShowItemList,
};

/* 0x801D9C40 */
int MoveItemCursor(SubScreenMenu *menu, unsigned int depth, int itemCount, int columnCount)
{
    int result;
    int cursorRow;
    int top;
    int cursor;
    signed char *choice;
    int scroll, pointedRow, pointedColumn = -1; /* native UI */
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
        if (ABS(menu->listScrollSlide) < 3) {
            if (menu->listScrollSlide > 0) {
                if (--menu->listScrollSlide == 0) {
                    menu->listTop++;
                }
            } else {
                if (++menu->listScrollSlide == 0) {
                    menu->listTop--;
                }
            }
        } else if (menu->listScrollSlide > 0) {
            menu->listScrollSlide -= 3;
            menu->listTop++;
        } else {
            menu->listScrollSlide += 3;
            menu->listTop--;
        }
        return 0;
    }
    cursorRow = menu->listCursor;
    top = menu->listTop;
    scroll = SubScreenUIListScroll(); /* native UI */
    if (scroll != 0 && menu->listCount > menu->visibleRows) { /* native UI */
        top += scroll;
        if (top < 0) {
            top = 0;
        }
        if (top > menu->listCount - menu->visibleRows) {
            top = menu->listCount - menu->visibleRows;
        }
    } /* end of native UI */
    if (SubScreenUIPointedItem(&pointedRow, &pointedColumn)) { /* native UI */
        cursorRow = pointedRow;
    } /* end of native UI */
    if ((g_controller0.held & (PAD_L1 | PAD_R1)) != (PAD_L1 | PAD_R1)) {
        if (g_controller0.repeat & PAD_R1) {
            if (cursorRow == menu->visibleRows - 1) {
                top += menu->visibleRows - 1;
            } else {
                cursorRow = menu->visibleRows - 1;
            }
        }
        if (g_controller0.repeat & PAD_L1) {
            if (cursorRow == 0) {
                top -= menu->visibleRows - 1;
            } else {
                cursorRow = 0;
            }
        }
    }
    if (g_controller0.repeat & PAD_UP) {
        cursorRow--;
    }
    if (g_controller0.repeat & PAD_DOWN) {
        cursorRow++;
    }
    if (top < 0) {
        cursorRow = 0;
        top = cursorRow;
    }
    if (cursorRow < 0) {
        if (cursorRow + top < 0) {
            top = 0;
        } else {
            top--;
        }
        cursorRow = 0;
    }
    if (menu->listCount > menu->visibleRows) {
        if (cursorRow + top >= menu->listCount) {
            cursorRow = menu->visibleRows - 1;
            top = menu->listCount - menu->visibleRows;
        } else if (cursorRow >= menu->visibleRows) {
            cursorRow = menu->visibleRows - 1;
            top++;
        }
    } else {
        top = 0;
        if (cursorRow >= menu->listCount) {
            cursorRow = menu->listCount - 1;
        }
    }
    if (cursorRow >= 0 && (cursorRow != menu->listCursor || top != menu->listTop)) {
        if (cursorRow != menu->listCursor) {
            menu->listCursorSlide = cursorRow - menu->listCursor;
            menu->listCursor = cursorRow;
        } else {
            menu->listScrollSlide = top - menu->listTop;
            if (ABS(menu->listScrollSlide) > 1) {
                menu->listScrollSlide *= 3;
            } else {
                menu->listScrollSlide *= 2;
            }
        }
    }
    if (menu->cursorSlide != 0) {
        if (menu->cursorSlide > 0) {
            menu->cursorSlide--;
        } else {
            menu->cursorSlide++;
        }
        return 0;
    }
    cursor = menu->cursor;
    if (pointedColumn >= 0) { /* native UI */
        cursor = pointedColumn;
    } /* end of native UI */
    if (g_controller0.repeat & PAD_LEFT) {
        cursor--;
    }
    if (g_controller0.repeat & PAD_RIGHT) {
        cursor++;
    }
    if (itemCount != 0) {
        itemCount %= columnCount;
        if (itemCount != 0 && menu->listCount == menu->listCursor + menu->listTop + 1) {
            columnCount = itemCount;
        }
    } else {
        columnCount = 1;
    }
    if (cursor < 0) {
        cursor = columnCount - 1;
    }
    if (cursor > columnCount - 1) {
        cursor = 0;
    }
    if (cursor != menu->cursor) {
        if (cursor > menu->cursor) {
            menu->cursorSlide = -4;
        } else {
            menu->cursorSlide = 4;
        }
    }
    menu->savedCursor = cursor;
    menu->cursor = cursor;
    /* Any of the three slide counters (cursorSlide, listCursorSlide, listScrollSlide) is still running. */
    if ((*(uint32_t *)&menu->cursorSlide & 0xffffff) != 0) {
        PlaySound(SOUND_MENU_CURSOR);
    }
    menu->listFocused = 1;
    if (g_controller0.pressed & CONFIRM_BUTTON) {
        PlaySound(SOUND_MENU_CONFIRM);
        result = 1;
    }
    if (g_controller0.pressed & CANCEL_BUTTON) {
        PlaySound(SOUND_MENU_CANCEL);
        choice = menu->navigation.levels;
        while (depth-- > 0) {
            choice++;
        }
        *choice = 2;
        menu->listFocused = 0;
        result = -1;
    }
    if (menu->listScrollSlide != 0) {
        result = 0;
    }
    return result;
}

/* 0x801D90CC */
void ShowItemList(SubScreenMenu *menu)
{
    int result;
    int n;
    IntHandler useItem;
    switch (menu->navigation.menu.step) {
        case 0:
            ListOwnedItems(menu, menu->listKind);
            ResetMenuCursor(menu);
            menu->navigation.menu.step = 1;
            break;
        case 1:
            result = MoveItemCursor(menu, 2, menu->itemCount, 2);
            if (menu->listCount > 0 && result == 1) {
                menu->selectedItem = ((uint16_t *)g_menuList)[menu->cursor + (menu->listCursor + menu->listTop) * 2];
                menu->navigation.menu.step = 10;
            }
            break;
        case 2:
#if !MML2_REGION_JP
            /* The US item page resets the list before returning. */
            menu->listTop = 0;
#endif
            ReturnToPreviousMenu(menu, 2);
            break;
        case 10:
            ResetMessageBox(1, 0);
            menu->navigation.menu.subStep = 0;
            menu->navigation.menu.step++;
        case 11:
            result = GetItemUseType(menu->selectedItem);
            useItem = g_itemUseActions[result];
            if (useItem != 0) {
                result = (*useItem)(menu);
                if (result == 0)
                    break;
                if (result > 0) {
                    menu->navigation.menu.step++;
                    break;
                }
            }
            menu->navigation.menu.step = 1;
            break;
        case 12:
            ListOwnedItems(menu, menu->listKind);
            if (menu->cursor == 1 && ((short *)&g_menuList)[1 | (menu->listCursor + menu->listTop) * 2] == -1) {
                menu->cursor = 0;
            }
            menu->navigation.menu.step = 1;
            break;
    }
    if (menu->navigation.menu.step >= 10)
        n = 3;
    else
        n = 1;
    DrawItemList(menu, menu->listKind, n);
    menu->cursor = menu->savedCursor;
}

/* 0x801DFCB0 */
void SetDisplayOptions(SubScreenMenu *menu)
{
    uint32_t *ot;
    uint32_t *packet;
    ControllerState *controller;
    uint16_t repeat;
    uint16_t pressed;
    int16_t x;
    switch (menu->navigation.menu.step) {
        case 0:
            ResetMenuCursor(menu);
            g_savedScreenX = g_screenPositionX;
            g_chosenScreenX = g_savedScreenX;
            g_savedScreenY = g_screenPositionY;
            g_chosenScreenY = g_savedScreenY;
            menu->navigation.menu.step = 1;
            break;
        case 1:
            controller = &g_controller0;
            repeat = controller->repeat;
            if (repeat & PAD_LEFT) {
                g_chosenScreenX--;
            }
            if (repeat & PAD_RIGHT) {
                g_chosenScreenX++;
            }
            if (repeat & PAD_UP) {
                g_chosenScreenY--;
            }
            if (repeat & PAD_DOWN) {
                g_chosenScreenY++;
            }
            if (g_chosenScreenX < -12) {
                g_chosenScreenX = -12;
            }
            if (g_chosenScreenX > 12) {
                g_chosenScreenX = 12;
            }
            if (g_chosenScreenY < 0) {
                g_chosenScreenY = 0;
            }
            if (g_chosenScreenY > 12) {
                g_chosenScreenY = 12;
            }
            g_screenPositionX = g_chosenScreenX;
            g_screenPositionY = g_chosenScreenY;
            SetDrawBufferScreenPosition(&g_drawBuffers[0]);
            SetDrawBufferScreenPosition(&g_drawBuffers[1]);
            pressed = controller->pressed;
            if (pressed & CANCEL_BUTTON) {
                menu->navigation.menu.step = 2;
            } else if (pressed & CONFIRM_BUTTON) {
                g_savedScreenX = g_chosenScreenX;
                g_savedScreenY = g_chosenScreenY;
                menu->navigation.menu.step = 2;
            } else if (pressed & PAD_SQUARE) {
                g_screenPositionX = 0;
                g_chosenScreenX = 0;
                g_screenPositionY = 0;
                g_chosenScreenY = 0;
                SetDrawBufferScreenPosition(&g_drawBuffers[0]);
                SetDrawBufferScreenPosition(&g_drawBuffers[1]);
            }
            break;
        case 2:
            g_screenPositionX = (signed char)g_savedScreenX;
            g_screenPositionY = (signed char)g_savedScreenY;
            SetDrawBufferScreenPosition(&g_drawBuffers[0]);
            SetDrawBufferScreenPosition(&g_drawBuffers[1]);
            ReturnToPreviousMenu(menu, 2);
            break;
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + 4, 3);
    GPU_PACKET_FIELD(packet, TILE, r0) = 0x62000000;
    GPU_PACKET_FIELD(packet, TILE, x0) = 0;
    GPU_PACKET_FIELD(packet, TILE, w) = GPU_WH(320, 240);
    packet += 4;
    x = 0;
    do {
        GPU_PACKET_FIELD(packet, LINE_F2, tag) = PACKET_TAG(packet + 4, 3);
        GPU_PACKET_FIELD(packet, LINE_F2, r0) = 0x40808080;
        GPU_PACKET_FIELD(packet, LINE_F2, x0) = x & 0xffff;
        GPU_PACKET_FIELD(packet, LINE_F2, x1) =
            g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.h << 16 | x & 0xffff;
        x += 16;
        packet += 4;
    } while (x < 320);
    x = 0;
    do {
        GPU_PACKET_FIELD(packet, LINE_F2, tag) = PACKET_TAG(packet + 4, 3);
        GPU_PACKET_FIELD(packet, LINE_F2, r0) = 0x40808080;
        GPU_PACKET_FIELD(packet, LINE_F2, x0) = x << 16;
        GPU_PACKET_FIELD(packet, LINE_F2, x1) =
            x << 16 | (g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.w & 0xffff);
        x += 16;
        packet += 4;
    } while (x < 240);
    GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(packet + 4, 3);
    GPU_PACKET_FIELD(packet, TILE, r0) = 0x62000000;
#if MML2_REGION_JP
    GPU_PACKET_FIELD(packet, TILE, x0) = GPU_XY(56, 80);
    GPU_PACKET_FIELD(packet, TILE, w) = GPU_WH(212, 57);
#else
    GPU_PACKET_FIELD(packet, TILE, x0) = GPU_XY(56, 60);
    GPU_PACKET_FIELD(packet, TILE, w) = GPU_WH(212, 97);
#endif
    packet += 4;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + 5, 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = GPU_XY(8, 8);
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f1090c0;
    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(16, 16);
    packet += 5;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + 5, 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = GPU_XY(296, 8);
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f1090d0;
    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(16, 16);
    packet += 5;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(packet + 5, 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = GPU_XY(8, 216);
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f1090e0;
    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(16, 16);
    packet += 5;
    GPU_PACKET_FIELD(packet, SPRT, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 4);
    GPU_PACKET_FIELD(packet, SPRT, r0) = 0x64808080;
    GPU_PACKET_FIELD(packet, SPRT, x0) = GPU_XY(296, 216);
    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f1090f0;
    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(16, 16);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    OpenMessageBox(1, g_displayPositionMenuMessages, MESSAGE_DISPLAY_POSITION_ADJUST);
    OpenMessageBox(0, g_displayPositionHelpMessages, MESSAGE_DISPLAY_POSITION_HELP);
    menu->cursor = menu->savedCursor;
}
