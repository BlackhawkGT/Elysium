#include "frame_counter.h"
#include "ps1_libgpu.h"
#include "menus.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "main_draw_commands.h"
#include "diary_menu_drawing.h"
#include "message_functions.h"
#include "menu_drawing_data.h"
#include "scene_functions.h"
#include "map_window_drawing.h"
#include "draw_env.h"

/* 0x800E7BD4 */
void FlutterEvent74_DrawChoiceList(DiaryMenu *menu)
{
    char active;
    uint8_t attr;
    ScreenRect clipRect;
    int y;
    uint32_t *packet;
    uint32_t *ot;
    int visibleCount;
    int i;
    int k;
    uint8_t entry;
    int x;
    if (DrawDiaryListUI(menu)) /* native UI */
        return; /* native UI */
    x = 94;
    y = 92;
    active = menu->active != 0;
    if ((signed char)menu->scrollSlide != 0 &&
        ((signed char)menu->scrollSlide >= 0 ? (signed char)menu->scrollSlide < 3
                                             : -(signed char)menu->scrollSlide < 3)) {
        if ((signed char)menu->scrollSlide > 0) {
            switch ((signed char)menu->scrollSlide % 3) {
                case 1:
                    y -= 10;
                    break;
                case 2:
                    y -= 5;
                    break;
            }
        } else {
            switch (-(signed char)menu->scrollSlide % 3) {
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
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->itemCount > 6) {
        visibleCount = 6;
    } else {
        visibleCount = menu->itemCount;
    }
    for (i = 0; i < visibleCount + 1; i++) {
        k = menu->topRow + i;
        if ((signed char)menu->scrollSlide < 0) {
            k--;
        }
        entry = g_diaryMenuEntries[k];
        attr = (entry >> 7) * 2;
        if (active) {
            attr |= 8;
        }
        ParseMessageScriptSegment((attr << 19) | ((y & 0x1ff) << 10) | ((x + 3) & 0x3ff), g_diaryEntryTitles,
                                  entry & 0x7f, 0x10);
        y += 16;
    }
    packet = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    clipRect.x = 82;
    clipRect.y = g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y + 91;
    clipRect.w = 276;
    clipRect.h = visibleCount * 16 - 1;
    SetDrawArea((DR_AREA *)packet, &clipRect);
    packet[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(packet);
    if (menu->cursorRow != 0xff) {
        if (active) {
            x = 81;
            attr = 0x60;
        } else {
            x = g_diaryCursorBob[(g_frameCounter >> 1) % 16] + 81;
            attr = 0x80;
        }
        y = menu->cursorRow * 16 + 92;
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[3];
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(0x1f, 1, 0);
        packet += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(packet, SPRT, tag) = *ot | 0x04000000;
        GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | attr << 16 | attr << 8 | attr;
        GPU_PACKET_FIELD(packet, SPRT, x0) = PACK_XY(x, y);
        GPU_PACKET_FIELD(packet, SPRT, u0) = GPU_UV_CLUT(0xc0, 0x90, 0x7f3c);
        GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(12, 12);
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
    }
    FlutterEvent74_DrawMenuWindow(menu, 234, 87);
}
