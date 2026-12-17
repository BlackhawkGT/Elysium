#include "controller.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "menus.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "gpu_primitives.h"
#include "display_options.h"
#include "main_video.h"
#include "libgpu.h"
#include "menu_drawing_data.h"
#include "texture_pages.h"
#include "items_page.h"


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
