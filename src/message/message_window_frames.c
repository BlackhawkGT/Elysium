#include "ps1_libgpu.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_drawing_data.h"
#include "message_data.h"
#include "message_frame_data.h"
#include "message_window.h"
#include "packet_tags.h"
#include "texture_pages.h"

/* 0x8004A420 */
void DrawBlueMessageFrame(MessageWindow *window)
{
    uint32_t *ot;
    ScreenPoint corners[9];
    MessageBorderColors borderColors;
    uint32_t *packet;
    uint32_t i;
    uint32_t j;
    borderColors = g_messageBoxBorderColors;
    corners[8].x = (window->frameSize.w >> 1) + window->framePos.x;
    corners[8].y = (window->frameSize.h >> 1) + window->framePos.y;
    corners[0].x = corners[7].x = window->framePos.x;
    corners[1].x = corners[6].x = window->framePos.x + 3;
    corners[2].x = corners[5].x = window->framePos.x + window->frameSize.w - 3;
    corners[3].x = corners[4].x = window->framePos.x + window->frameSize.w;
    corners[0].y = corners[3].y = window->framePos.y + 3;
    corners[1].y = corners[2].y = window->framePos.y;
    corners[4].y = corners[7].y = window->framePos.y + window->frameSize.h - 3;
    corners[5].y = corners[6].y = window->framePos.y + window->frameSize.h;
    ot = g_currentDrawBuffer->orderingTable + window->layer;
    packet = g_nextPacket;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe100021f;
    packet += 2;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 2; j++) {
            packet[0] = PACKET_TAG(packet + 7, 6);
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 0) = 0x32603030;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = 0x603030;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0x181010;
            PRIM_XY((POLY_G3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((POLY_G3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((POLY_G3 *)packet, 2) = *(uint32_t *)&corners[8];
            packet += 7;
        }
    }
    corners[0].x--;
    corners[1].x--;
    corners[6].x--;
    corners[7].x--;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 8; i += 2) {
            packet[0] = PACKET_TAG(packet + 6, 5);
            PRIM_RGBC((LINE_F3 *)packet) = borderColors.colors[j] | 0x48000000;
            PRIM_XY((LINE_F3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((LINE_F3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((LINE_F3 *)packet, 2) = *(uint32_t *)&corners[(i + 2) & 7];
            ((LINE_F3 *)packet)->pad = 0x55555555;
            packet += 6;
        }
        corners[0].x--;
        corners[7].x--;
        corners[3].x++;
        corners[4].x++;
        corners[1].y--;
        corners[2].y--;
        corners[5].y++;
        corners[6].y++;
    }
    *(packet - 6) = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x8004A7E8 */
void DrawSolidMessageFrame(MessageWindow *window)
{
    uint32_t *ot;
    ScreenPoint corners[9];
    MessageBorderColors borderColors;
    uint32_t *packet;
    uint32_t i;
    uint32_t j;
    borderColors = g_messageBoxBorderColors;
    corners[8].x = (window->frameSize.w >> 1) + window->framePos.x;
    corners[8].y = (window->frameSize.h >> 1) + window->framePos.y;
    corners[0].x = corners[7].x = window->framePos.x;
    corners[1].x = corners[6].x = window->framePos.x + 3;
    corners[2].x = corners[5].x = window->framePos.x + window->frameSize.w - 3;
    corners[3].x = corners[4].x = window->framePos.x + window->frameSize.w;
    corners[0].y = corners[3].y = window->framePos.y + 3;
    corners[1].y = corners[2].y = window->framePos.y;
    corners[4].y = corners[7].y = window->framePos.y + window->frameSize.h - 3;
    corners[5].y = corners[6].y = window->framePos.y + window->frameSize.h;
    ot = g_currentDrawBuffer->orderingTable + window->layer;
    packet = g_nextPacket;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe100001f;
    packet += 2;
    for (i = 0; i < 8; i++) {
        packet[0] = PACKET_TAG(packet + 7, 6);
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 0) = 0x30504048;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = 0x504048;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0x504048;
        PRIM_XY((POLY_G3 *)packet, 0) = *(uint32_t *)&corners[i];
        PRIM_XY((POLY_G3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
        PRIM_XY((POLY_G3 *)packet, 2) = *(uint32_t *)&corners[8];
        packet += 7;
    }
    corners[0].x--;
    corners[1].x--;
    corners[6].x--;
    corners[7].x--;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 8; i += 2) {
            packet[0] = PACKET_TAG(packet + 6, 5);
            PRIM_RGBC((LINE_F3 *)packet) = borderColors.colors[j] | 0x48000000;
            PRIM_XY((LINE_F3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((LINE_F3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((LINE_F3 *)packet, 2) = *(uint32_t *)&corners[(i + 2) & 7];
            ((LINE_F3 *)packet)->pad = 0x55555555;
            packet += 6;
        }
        corners[0].x--;
        corners[7].x--;
        corners[3].x++;
        corners[4].x++;
        corners[1].y--;
        corners[2].y--;
        corners[5].y++;
        corners[6].y++;
    }
    *(packet - 6) = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x8004AB90 */
void DrawShadedMessageFrame(MessageWindow *window)
{
    uint32_t *packet;
    POLY_G4 *poly;
    MessageFrameColors colors;
    packet = g_nextPacket;
    colors = g_messageFrameColors;
    poly = (POLY_G4 *)packet;
    packet += GPU_PACKET_WORDS(POLY_G4);
    PRIM_VERTEX_COLOR(poly, 0) = colors.topLeft;
    PRIM_VERTEX_COLOR(poly, 1) = colors.topRight;
    PRIM_VERTEX_COLOR(poly, 2) = colors.bottomLeft;
    PRIM_VERTEX_COLOR(poly, 3) = colors.bottomRight;
    setPolyG4(poly);
    setXYWH(poly, window->framePos.x, window->framePos.y, window->frameSize.w, window->frameSize.h);
    addPrims(g_currentDrawBuffer->orderingTable + window->layer, poly, poly);
    g_nextPacket = packet;
}

/* 0x8004ACE0 */
void DrawThinMessageFrame(MessageWindow *window)
{
    uint32_t *ot;
    ScreenPoint corners[9];
    uint32_t colors[2] = { 0x504048, 0x584830 };
    uint32_t *packet;
    uint32_t i;
    uint32_t j;
    corners[8].x = (window->frameSize.w >> 1) + window->framePos.x;
    corners[8].y = (window->frameSize.h >> 1) + window->framePos.y;
    corners[0].x = corners[7].x = window->framePos.x;
    corners[1].x = corners[6].x = window->framePos.x + 2;
    corners[2].x = corners[5].x = window->framePos.x + window->frameSize.w - 2;
    corners[3].x = corners[4].x = window->framePos.x + window->frameSize.w;
    corners[0].y = corners[3].y = window->framePos.y + 2;
    corners[1].y = corners[2].y = window->framePos.y;
    corners[4].y = corners[7].y = window->framePos.y + window->frameSize.h - 2;
    corners[5].y = corners[6].y = window->framePos.y + window->frameSize.h;
    ot = g_currentDrawBuffer->orderingTable + window->layer;
    packet = g_nextPacket;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    for (i = 0; i < 8; i++) {
        packet[0] = PACKET_TAG(packet + 7, 6);
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 0) = colors[0] | 0x30000000;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = colors[0];
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = colors[0];
        PRIM_XY((POLY_G3 *)packet, 0) = *(uint32_t *)&corners[i];
        PRIM_XY((POLY_G3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
        PRIM_XY((POLY_G3 *)packet, 2) = *(uint32_t *)&corners[8];
        packet += 7;
    }
    corners[0].x--;
    corners[1].x--;
    corners[6].x--;
    corners[7].x--;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 8; i += 2) {
            packet[0] = PACKET_TAG(packet + 6, 5);
            PRIM_RGBC((LINE_F3 *)packet) = colors[1] | 0x48000000;
            PRIM_XY((LINE_F3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((LINE_F3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((LINE_F3 *)packet, 2) = *(uint32_t *)&corners[(i + 2) & 7];
            ((LINE_F3 *)packet)->pad = 0x55555555;
            packet += 6;
        }
        corners[0].x--;
        corners[7].x--;
        corners[3].x++;
        corners[4].x++;
        corners[1].y--;
        corners[2].y--;
        corners[5].y++;
        corners[6].y++;
    }
    *(packet - 6) = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x8004B088 */
void DrawDarkBlueMessageFrame(MessageWindow *window)
{
    uint32_t *ot;
    ScreenPoint corners[9];
    MessageBorderColors borderColors;
    uint32_t *packet;
    uint32_t i;
    uint32_t j;
    borderColors = g_messageBoxBorderColors;
    corners[8].x = (window->frameSize.w >> 1) + window->framePos.x;
    corners[8].y = (window->frameSize.h >> 1) + window->framePos.y;
    corners[0].x = corners[7].x = window->framePos.x;
    corners[1].x = corners[6].x = window->framePos.x + 3;
    corners[2].x = corners[5].x = window->framePos.x + window->frameSize.w - 3;
    corners[3].x = corners[4].x = window->framePos.x + window->frameSize.w;
    corners[0].y = corners[3].y = window->framePos.y + 3;
    corners[1].y = corners[2].y = window->framePos.y;
    corners[4].y = corners[7].y = window->framePos.y + window->frameSize.h - 3;
    corners[5].y = corners[6].y = window->framePos.y + window->frameSize.h;
    ot = g_currentDrawBuffer->orderingTable + window->layer;
    packet = g_nextPacket;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = 0xe100021f;
    packet += 2;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 2; j++) {
            packet[0] = PACKET_TAG(packet + 7, 6);
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 0) = 0x32301818;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = 0x301818;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0xc0808;
            PRIM_XY((POLY_G3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((POLY_G3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((POLY_G3 *)packet, 2) = *(uint32_t *)&corners[8];
            packet += 7;
        }
    }
    corners[0].x--;
    corners[1].x--;
    corners[6].x--;
    corners[7].x--;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 8; i += 2) {
            packet[0] = PACKET_TAG(packet + 6, 5);
            PRIM_RGBC((LINE_F3 *)packet) = borderColors.colors[j] | 0x48000000;
            PRIM_XY((LINE_F3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((LINE_F3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((LINE_F3 *)packet, 2) = *(uint32_t *)&corners[(i + 2) & 7];
            ((LINE_F3 *)packet)->pad = 0x55555555;
            packet += 6;
        }
        corners[0].x--;
        corners[7].x--;
        corners[3].x++;
        corners[4].x++;
        corners[1].y--;
        corners[2].y--;
        corners[5].y++;
        corners[6].y++;
    }
    *(packet - 6) = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}
