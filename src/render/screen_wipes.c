#include "ps1_libgpu.h"
#include "render_data.h"
#include "draw_env.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "screen_fade_tasks.h"
#include "rotating_ice_blade_functions.h"
#include "main_task_dispatch.h"
#include "angles.h"

ScreenPoint g_spinningWipeCorners[4];
/* There is one row per wipe version. Each holds the value for most frames, then the one for every fourth frame. */
uint32_t g_spinningWipeColors[2][2] = { { 0x2e888888, 0x2e181818 }, { 0x2e888888, 0x2e282828 } };
uint32_t g_spinningWipeTpages[2][2] = { { 0x100, 0x140 }, { 0x100, 0x160 } };

/* 0x800145DC */
void DrawSpinningScreenWipe(void)
{
    int spinAngle;
    int scale;
    uint32_t tpage;
    uint32_t clut;
    uint32_t color;
    POLY_FT4 *firstPacket;
    POLY_FT4 *packet;
    int elapsed;
    int version;
    int row;
    int col;
    uint32_t *ot;
    switch (g_screenWipeStep) {
        case 0:
            g_freezeDisplay = 0;
            g_screenFadeOverlay = 0;
            g_screenWipeTimer = 63;
            g_screenWipeStep++;
        case 1:
            break;
        default:
            return;
    }
    BeginFISpinningWipe(&g_screenWipeTimer, 0x40 - g_screenWipeTimer, g_screenMode); /* frame interpolation */
    packet = (POLY_FT4 *)g_nextPacket;
    firstPacket = packet;
    PRIM_RGBC(packet) = 0x2e000000;
    PRIM_XY(packet, 0) = 0;
    PRIM_XY(packet, 1) = ((g_screenMode >> 1) + 1) * 320;
    PRIM_XY(packet, 2) = (((g_screenMode + 1) >> 1) + 1) * 0xf00000;
    PRIM_XY(packet, 3) = ((g_screenMode >> 1) + 1) * 320 | (((g_screenMode + 1) >> 1) + 1) * 0xf00000;
    PRIM_UV(packet) = GetClut(256, 496) << 16 | 0xf00f;
    *(uint32_t *)&packet->u1 = GetTPage(0, 3, 256, 256) << 16 | 0xf00f;
    *(uint16_t *)&packet->u2 = 0xf00f;
    *(uint16_t *)&packet->u3 = 0xf00f;
    packet->tag = PACKET_TAG(packet + 1, 9);
    packet++;
    elapsed = 64 - g_screenWipeTimer;
    version = g_screenWipeVersion;
    if (elapsed & 3) {
        color = g_spinningWipeColors[version][0];
        tpage = g_spinningWipeTpages[version][0];
    } else {
        color = g_spinningWipeColors[version][1];
        tpage = g_spinningWipeTpages[version][1];
    }
    clut = GetClut(0, 496);
    spinAngle = elapsed * 128;
    scale = elapsed * 64 + 4096;
    for (row = 0; row < (((g_screenMode + 1) >> 1) + 1) * 12; row++) {
        for (col = 0; col < ((g_screenMode >> 1) + 1) * 10; col++) {
            RotateScreenQuadCorners(col << 5, row * 20, spinAngle, scale);
            PRIM_RGBC(packet) = color;
            PRIM_XY(packet, 0) = (uint16_t)g_spinningWipeCorners[0].x | (uint32_t)g_spinningWipeCorners[0].y << 16;
            PRIM_XY(packet, 1) = (uint16_t)g_spinningWipeCorners[1].x | (uint32_t)g_spinningWipeCorners[1].y << 16;
            PRIM_XY(packet, 2) = (uint16_t)g_spinningWipeCorners[2].x | (uint32_t)g_spinningWipeCorners[2].y << 16;
            PRIM_XY(packet, 3) = (uint16_t)g_spinningWipeCorners[3].x | (uint32_t)g_spinningWipeCorners[3].y << 16;
            PRIM_UV(packet) = clut << 16 | ((col & 1) << 5) | (row * 20) << 8;
            *(uint32_t *)&packet->u1 = ((col >> 1 | tpage) << 16) | ((col & 1) << 5) + 32 | (row * 20) << 8;
            *(uint16_t *)&packet->u2 = (col & 1) << 5 | (row * 20 + 19) << 8;
            *(uint16_t *)&packet->u3 = ((col & 1) << 5) + 32 | (row * 20 + 19) << 8;
            packet->tag = PACKET_TAG(packet + 1, 9);
            packet++;
        }
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    BeginScreenOverlay(ot); /* widescreen */
    packet[-1].tag = (packet[-1].tag & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
    g_nextPacket = (uint32_t *)packet;
    EndFISpinningWipe(); /* frame interpolation */
    EndScreenOverlay(); /* widescreen */
    if (--g_screenWipeTimer == 0) {
        g_screenFadeOverlay = 1;
        g_screenFadePhase++;
        g_screenFadeLevel = 255;
        g_screenWipeStepAndVersion = 0;
    }
}

/* 0x80015728 */
void RotateScreenQuadCorners(short tileX, short tileY, short angle, short scale)
{
    short centerX, centerY;
    int fromCenterX;
    short tileWidth = 32;
    short tileHeight = 20;
    int fromCenterY;
    int j;
    int k;

    centerX = ((g_screenMode >> 1) + 1) * 160;
    centerY = (((g_screenMode + 1) >> 1) + 1) * 120;
    for (j = 0; j < 2; j++) {
        for (k = 0; k < 2; k++) {
            fromCenterX = tileX + k * tileWidth - centerX;
            fromCenterY = tileY + j * tileHeight - centerY;
            g_spinningWipeCorners[j * 2 + k].x = ((scale * ((fromCenterX * g_sinCosPairs[angle & ANGLE_MASK][1] -
                                                             fromCenterY * g_sinCosPairs[angle & ANGLE_MASK][0]) >>
                                                            8)) >>
                                                  16) +
                                                 centerX;
            g_spinningWipeCorners[j * 2 + k].y = ((scale * ((fromCenterX * g_sinCosPairs[angle & ANGLE_MASK][0] +
                                                             fromCenterY * g_sinCosPairs[angle & ANGLE_MASK][1]) >>
                                                            8)) >>
                                                  16) +
                                                 centerY;
        }
    }
}

extern MainTaskFunction g_screenWipeStyle3Steps[];

/* 0x80013E18 */
void RunScreenWipeStyle3(void)
{
    for (;;) {
        g_screenWipeStyle3Steps[g_screenFadePhase]();
        WaitTaskFrames(1);
    }
}

extern MainTaskFunction g_screenWipeStyle4Steps[];

/* 0x80013E60 */
void RunScreenWipeStyle4(void)
{
    for (;;) {
        g_screenWipeStyle4Steps[g_screenFadePhase]();
        WaitTaskFrames(1);
    }
}

extern MainTaskFunction g_screenWipeStyle5Steps[];

/* 0x80013EA8 */
void RunScreenWipeStyle5(void)
{
    for (;;) {
        g_screenWipeStyle5Steps[g_screenFadePhase]();
        WaitTaskFrames(1);
    }
}

extern MainTaskFunction g_spinningScreenWipeSteps[];

/* 0x80013DD0 */
void RunSpinningScreenWipe(void)
{
    for (;;) {
        g_spinningScreenWipeSteps[g_screenFadePhase]();
        WaitTaskFrames(1);
    }
}
