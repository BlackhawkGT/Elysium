#include "ps1_libgpu.h"
#include "libgpu.h"
#include "render_data.h"
#include "draw_env.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "scalar_types.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "render_functions.h"
#include "main_video_task.h"

/* 0x800115B8 */
void SetDrawBufferClear(DrawBuffer *drawBuffer)
{
    drawBuffer->draw.isbg = g_drawClearBackground;
    setRGB0(&drawBuffer->draw, g_backgroundRed, g_backgroundGreen, g_backgroundBlue);
}

/* 0x80014A40 */
void DrawScreenWipeStyle3(void)
{
    int heightScale, widthScale, timer, innerRadius, outerRadius, centerY, centerX, xShift, yShift, i;
    uint32_t *first, *packet, *ot;
    widthScale = (g_screenMode >> 1) + 1;
    heightScale = ((g_screenMode + 1) >> 1) + 1;
    switch (g_screenWipeStep) {
        case 0:
            g_screenWipeTimer = (heightScale << 6) - 1;
            g_freezeDisplay = 0;
            g_screenFadeOverlay = 0;
            g_screenWipeStep++;
            break;
        case 1:
            break;
        default:
            return;
    }
    timer = g_screenWipeTimer;
    if (timer > heightScale * 52) {
        innerRadius = 0;
    } else {
        innerRadius = (heightScale * 52 - timer) * 4;
    }
    outerRadius = ((heightScale << 6) - g_screenWipeTimer) * 4;
    centerX = widthScale * 160;
    centerY = heightScale * 120;
    xShift = yShift = 12;
    if (g_screenMode == 1) {
        yShift = 11;
    }
    packet = first = g_nextPacket;
    if (g_screenWipeVersion != 0) {
        SetDrawMode((DR_MODE *)first, 1, 1, 0x120, 0);
    } else {
        SetDrawMode((DR_MODE *)first, 1, 1, 0x140, 0);
    }
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    i = 0;
    do {
        packet[1] = 0x3a404040;
        packet[3] = 0x404040;
        packet[5] = 0;
        packet[7] = 0;
        packet[2] = (((g_cosTable64[i] * innerRadius) >> xShift) + centerX) & 0xffff |
                    (uint32_t)(((g_sinTable64[i] * innerRadius) >> yShift) + centerY) << 16;
        packet[4] = (((g_cosTable64[(i + 2) & 0x3f] * innerRadius) >> xShift) + centerX) & 0xffff |
                    (uint32_t)(((g_sinTable64[(i + 2) & 0x3f] * innerRadius) >> yShift) + centerY) << 16;
        packet[6] = (((g_cosTable64[i] * outerRadius) >> xShift) + centerX) & 0xffff |
                    (uint32_t)(((g_sinTable64[i] * outerRadius) >> yShift) + centerY) << 16;
        packet[8] = (((g_cosTable64[(i + 2) & 0x3f] * outerRadius) >> xShift) + centerX) & 0xffff |
                    (uint32_t)(((g_sinTable64[(i + 2) & 0x3f] * outerRadius) >> yShift) + centerY) << 16;
        packet[0] = PACKET_TAG(packet + 9, 8);
        packet += 9;
        i += 2;
    } while (i < 64);
    ot = &g_currentDrawBuffer->orderingTable[2];
    BeginScreenOverlay(ot); /* widescreen */
    if (!DrawWipeRingUI(innerRadius, outerRadius, centerX, centerY, yShift, g_screenWipeVersion != 0 ? 0x120 : 0x140, 0x404040, 0)) { /* native UI */
    packet[-9] = (packet[-9] & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(first);
    g_nextPacket = packet;
    } /* end of native UI */
    EndScreenOverlay(); /* widescreen */
    if (--g_screenWipeTimer == 0) {
        g_screenFadeOverlay = 1;
        g_screenFadePhase++;
        g_screenFadeLevel = 255;
        g_screenWipeStepAndVersion = 0;
    }
}

/* 0x800151B8 */
void DrawScreenWipeStyle5(void)
{
    uint32_t *packet;
    uint32_t *base;
    uint32_t *ot;
    int heightScale;
    int widthScale;
    int width;
    int bandY;
    int height;

    widthScale = (g_screenMode >> 1) + 1;
    heightScale = ((g_screenMode + 1) >> 1) + 1;
    switch (g_screenWipeStep) {
        case 0:
            g_screenWipeTimer = heightScale * 64 - 1;
            g_freezeDisplay = 0;
            g_screenFadeOverlay = 0;
            g_screenWipeStep++;
            break;
        case 1:
            break;
        default:
            return;
    }
    bandY = (heightScale * 64 - g_screenWipeTimer) * 3;
    width = widthScale * 320;
    height = heightScale * 240;
    base = packet = g_nextPacket;
    if (g_screenWipeVersion) {
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x120, 0);
    } else {
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x140, 0);
    }
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
    packet += GPU_PACKET_WORDS(DR_MODE);
    PRIM_RGBC((POLY_G4 *)packet) = 0x3a000000;
    PRIM_XY((POLY_G4 *)packet, 0) = bandY << 16;
    PRIM_XY((POLY_G4 *)packet, 1) = width | bandY << 16;
    PRIM_XY((POLY_G4 *)packet, 2) = (bandY - 64) << 16;
    PRIM_XY((POLY_G4 *)packet, 3) = width | (bandY - 64) << 16;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = 0;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = 0x282828;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = 0x282828;
    ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), 8);
    packet += GPU_PACKET_WORDS(POLY_G4);
    PRIM_RGBC((POLY_G4 *)packet) = 0x3a000000;
    PRIM_XY((POLY_G4 *)packet, 0) = (height - bandY) << 16;
    PRIM_XY((POLY_G4 *)packet, 1) = width | (height - bandY) << 16;
    PRIM_XY((POLY_G4 *)packet, 2) = (height - bandY + 64) << 16;
    PRIM_XY((POLY_G4 *)packet, 3) = width | (height - bandY + 64) << 16;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 1) = 0;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 2) = 0x282828;
    PRIM_VERTEX_COLOR((POLY_G4 *)packet, 3) = 0x282828;
    ((POLY_G4 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G4), 8);
    packet += GPU_PACKET_WORDS(POLY_G4);
    ot = &g_currentDrawBuffer->orderingTable[2];
    BeginScreenOverlay(ot); /* widescreen */
    if (!DrawWipeBandsUI(bandY, width, height, g_screenWipeVersion ? 0x120 : 0x140)) { /* native UI */
    ((POLY_G4 *)packet)[-1].tag = (((POLY_G4 *)packet)[-1].tag & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(base);
    g_nextPacket = packet;
    } /* end of native UI */
    EndScreenOverlay(); /* widescreen */
    if (--g_screenWipeTimer == 0) {
        g_screenFadeOverlay = 1;
        g_screenFadeLevel = 255;
        g_screenWipeStepAndVersion = 0;
        g_screenFadePhase++;
    }
}

/* 0x800143C8 */
void DrawScreenWipeStyle1(void)
{
    uint32_t *packet;
    uint32_t *first;
    uint32_t *ot;
    packet = first = g_nextPacket;
    switch (g_screenWipeStep) {
        case 0:
            g_freezeDisplay = 0;
            g_screenFadeOverlay = 0;
            if (g_screenWipeVersion & 2) {
                g_screenWipeTimer = 31;
            } else {
                g_screenWipeTimer = 63;
            }
            g_screenWipeStep++;
        case 1:
            break;
        default:
            return;
    }
    if ((g_screenWipeVersion & 1) != 0) {
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x120, 0);
    } else {
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x140, 0);
    }
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    if (g_screenWipeVersion & 2) {
        PRIM_RGBC((TILE *)packet) = 0x62101010;
    } else {
        PRIM_RGBC((TILE *)packet) = 0x62080808;
    }
    PRIM_XY((TILE *)packet, 0) = 0;
    ((TILE *)packet)->tag = 3 << 24;
    PRIM_WH((TILE *)packet) = ((g_screenMode >> 1) + 1) * 320 | (((g_screenMode + 1) >> 1) + 1) * 0xf00000;
    packet += 4;
    ot = &g_currentDrawBuffer->orderingTable[2];
    if (!DrawWipeDimUI(first)) { /* native UI */
    setaddr(packet - 4, getaddr(ot));
    *ot = (*ot & 0xff000000) | PACKET_LINK(first);
    g_nextPacket = packet;
    } /* end of native UI */
    if (--g_screenWipeTimer == 0) {
        g_screenFadeOverlay = 1;
        g_screenFadeLevel = 255;
        g_screenWipeStepAndVersion = 0;
        g_screenFadePhase++;
    }
}
