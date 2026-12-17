#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "game_functions.h"
#include "game_globals.h"
#include "menus.h"
#include "gpu_primitives.h"
#include "main_draw_commands.h"
#include "menu_drawing_data.h"
#include "game_runtime_records.h"
#include "menu_drawing.h"
#include "minimap_runtime_state.h"
#include "math_macros.h"

/* 0x801D77E0 */
void DrawDestinationList(SubScreenMenu *menu, short x, short y)
{
    AutoNav *runtime = &g_autoNav;
    int textX, rowY, listIndex;
    uint32_t *packet;
    uint32_t *ot;
    short rowCount;
    short j;
    uint8_t stage, brightness, area, pulse;
    ScreenRect clipRect;
    uint32_t *visited;

    textX = x + 24;
    rowY = y + 4;
    if (menu->listScrollSlide != 0) {
        if (ABS(menu->listScrollSlide) < 3) {
            if (menu->listScrollSlide > 0) {
                switch (menu->listScrollSlide % 3) {
                    case 1:
                        rowY -= 10;
                        break;
                    case 2:
                        rowY -= 5;
                        break;
                }
            } else {
                switch (-menu->listScrollSlide % 3) {
                    case 1:
                        rowY -= 5;
                        break;
                    case 2:
                        rowY -= 10;
                        break;
                }
            }
        }
    }
    BEGIN_DESTINATION_LIST_SLIDE(menu, y, rowY); /* widescreen */
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->listCount < menu->visibleRows) {
        rowCount = menu->listCount;
    } else {
        rowCount = menu->visibleRows;
    }
    for (j = 0; j < rowCount + 1; j++) {
        listIndex = menu->listTop + j;
        if (menu->listScrollSlide < 0) {
            listIndex--;
        }
        listIndex = g_menuList[listIndex];
        if (listIndex >= 0) {
            visited = runtime->areas + listIndex;
            stage = *visited;
            area = *visited >> 8 & 0xf;
        } else {
            stage = 0xff;
            area = 0xff;
        }
        DrawAutoNavDestinationName((rowY & 0x1ff) << 10 | (textX & 0x3ff), stage, area);
        rowY += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    clipRect.x = x + 8;
    clipRect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + (y + 5);
    clipRect.w = 268;
    clipRect.h = rowCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    *packet = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    EndScrollSlide(); /* widescreen */
    DrawListRowsUI(x + 8, y + 4, 0x10c, rowCount, menu->listFocused != 0 && menu->listCount > 0); /* native UI */
    if (menu->listFocused != 0 && menu->listCount > 0) {
        pulse = g_frameCounter >> 1 & 0x1f;
        if (pulse <= 16) {
            brightness = pulse * 8 + 0x7f;
        } else {
            brightness = ~((pulse - 16) * 8);
        }
        textX = x + 16;
        rowY = y + 3 + menu->listCursor * 16;
        ot = &g_currentDrawBuffer->orderingTable[4];
        packet = g_nextPacket;
        GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 3);
        GPU_PACKET_FIELD(packet, TILE, r0) = brightness | 0x60000000;
        GPU_PACKET_FIELD(packet, TILE, x0) = rowY << 16 | (uint16_t)textX;
        GPU_PACKET_FIELD(packet, TILE, w) = GPU_WH(250, 14);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(TILE);
        g_nextPacket = packet;
        listIndex = menu->listTop + menu->listCursor;
        if (menu->listScrollSlide < 0) {
            listIndex--;
        }
        listIndex = g_menuList[listIndex];
        if (listIndex >= 0) {
            visited = runtime->areas + listIndex;
            stage = *visited;
            area = *visited >> 8 & 0xf;
            g_mapScreenRuntimeState.selectedMarker = FindAutoNavMarker(stage, area);
        } else {
            g_mapScreenRuntimeState.selectedMarker = 0;
        }
    }
    DrawScrollBar(menu, x + 272, y);
    DrawMenuWindow(menu, x, y, 288, 56, 1);
}
