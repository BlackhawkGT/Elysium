#include "ps1_libgpu.h"
#include "render_data.h"
#include "main_flow_functions.h"
#include "screen_fade_tasks.h"
#include "main_draw_commands.h"
#include "angles.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_video.h"
#include "packet_tags.h"
#include "player.h"
#include "scalar_types.h"
#include "render_functions.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"

uint8_t g_savedDrawClearBackground;
WipeRect g_screenWipeRects[2];

/* 0x8001150C */
void InitializeDrawBuffer(DrawBuffer *drawBuffer)
{
    ClearOTagR((unsigned long *)drawBuffer->orderingTable, 8);
    drawBuffer->draw.dtd = 1;
    drawBuffer->draw.dfe = 0;
    SetDrawBufferScreenPosition(drawBuffer);
    SetDrawBufferClear(drawBuffer);
}

/* 0x80015444 */
void EndScreenWipe(void)
{
    if (g_drawBufferIndex == 0 && g_screenWipeActive != 0) {
        g_screenWipeActive = 0;
        if (g_screenFadeKeepPacketBank == 0) {
            g_primPacketBank = g_savedPrimPacketBank;
        }
    }
    if (g_drawBufferIndex != 0 && g_screenWipeActive == 0) {
        if (g_screenMode == 0) {
            g_drawBuffers[0].draw.clip.y = 0;
            g_drawBuffers[0].draw.ofs[1] = 0;
            g_drawBuffers[0].display.disp.y = 256;
            g_drawBuffers[1].draw.clip.y = 256;
            g_drawBuffers[1].draw.ofs[1] = 256;
            g_drawBuffers[1].display.disp.y = 0;
        }
        g_freezeDisplay = 0;
        g_screenWipeActive = 0;
        g_drawClearBackground = g_savedDrawClearBackground;
        SetDrawBuffersClear();
        g_screenFadeDirection = 0;
        EndCurrentTask();
    }
}

/* 0x80015530 */
void QueueDrawBufferCopy(void)
{
    uint8_t clearBackground = g_drawClearBackground;
    uint32_t *packet;
    uint32_t packetAddress;
    DrawBuffer *drawBuffer;

    g_screenFadeOverlay = 0;
    g_drawClearBackground = 0;
    g_savedDrawClearBackground = clearBackground;
    SetDrawBuffersClear();
    packet = g_nextPacket;
    if (g_drawBufferIndex != 0) {
        SetDrawMove((DR_MOVE *)packet, &g_screenModeDrawAreas[0][0].rectangle, 0, 256);
    } else {
        SetDrawMove((DR_MOVE *)packet, &g_screenModeDrawAreas[0][1].rectangle, 0, 0);
    }
    drawBuffer = g_currentDrawBuffer;
    packetAddress = PACKET_ADDRESS(packet);
    packet[0] = (packet[0] & 0xFF000000u) | (drawBuffer->orderingTable[7] & 0xFFFFFFu);
    packet += 6;
    g_nextPacket = packet;
    drawBuffer->orderingTable[7] = (drawBuffer->orderingTable[7] & 0xFF000000u) | packetAddress;
}

/* 0x80015600 */
void DrawFullScreenClearRect(void)
{
    uint32_t *packet = g_nextPacket;
    uint32_t packetAddress;
    DrawBuffer *drawBuffer;
    POLY_F4 *fill;

    /* The draw-area command takes three words. */
    SetDrawArea((DR_AREA *)packet, &g_screenWipeRects[g_drawBufferIndex]);
    drawBuffer = g_currentDrawBuffer;
    BeginScreenOverlay(&drawBuffer->orderingTable[7]); /* widescreen */
    if (!DrawWipeAreaUI((const uint32_t *)&g_screenWipeRects[g_drawBufferIndex])) { /* native UI */
    packetAddress = PACKET_ADDRESS(packet);
    packet[0] = (packet[0] & 0xFF000000u) | (drawBuffer->orderingTable[7] & 0xFFFFFFu);
    packet += 3;
    g_nextPacket = packet;
    drawBuffer->orderingTable[7] = (drawBuffer->orderingTable[7] & 0xFF000000u) | packetAddress;
    } /* end of native UI */
    EndScreenOverlay(); /* widescreen */
    packet = g_nextPacket; /* widescreen */
    if (g_savedDrawClearBackground != 0) {
        fill = (POLY_F4 *)packet;
        PRIM_RGBC(fill) = 0x28000000u;
        PRIM_XY(fill, 0) = GPU_XY(0, 0);
        PRIM_XY(fill, 1) = GPU_XY(320, 0);
        PRIM_XY(fill, 2) = GPU_XY(0, 240);
        PRIM_XY(fill, 3) = GPU_XY(320, 240);
        packet[0] = drawBuffer->orderingTable[6] | 0x05000000u;
        g_currentDrawBuffer->orderingTable[6] = PACKET_ADDRESS(packet);
        g_nextPacket = packet + sizeof(*fill) / sizeof(*packet);
    }
}

/* 0x800156EC */
void FinishScreenFade(void)
{
    g_screenFadeDirection = 0;
    g_drawClearBackground = g_savedDrawClearBackground;
    SetDrawBuffersClear();
    EndCurrentTask();
}

/* 0x80013EF0 */
void RunHorizontalScreenWipe(void)
{
    int i;
    int isCurrent;

    do {
        switch (g_screenFadePhase) {
            case 0:
                for (i = 0; i < 2; i++) {
                    isCurrent = i == g_drawBufferIndex;
                    g_screenWipeRects[i].y = i * 256;
                    g_screenWipeRects[i].h = 240;
                    if (g_screenWipeVersion == 0) {
                        g_screenWipeRects[i].x = 0;
                        g_screenWipeRects[i].w = isCurrent << 4;
                    } else {
                        g_screenWipeRects[i].x = 320 - (isCurrent << 4);
                        g_screenWipeRects[i].w = isCurrent << 4;
                    }
                }
                QueueDrawBufferCopy();
                DrawFullScreenClearRect();
                g_screenFadePhase++;
                break;
            case 1:
                i = g_drawBufferIndex;
                if (g_screenWipeVersion != 0) {
                    g_screenWipeRects[i].x -= 32;
                }
                g_screenWipeRects[i].w += 32;
                if (g_screenWipeRects[i].w < 320) {
                    DrawFullScreenClearRect();
                } else {
                    FinishScreenFade();
                }
                break;
        }
        WaitTaskFrames(1);
    } while (1);
}

/* 0x80014050 */
void RunVerticalScreenWipe(void)
{
    int i;
    signed char wipeVersion;

    do {
        switch (g_screenFadePhase) {
            case 0:
                for (i = 0; i < 2; i++) {
                    int isCurrent = i == g_drawBufferIndex;
                    g_screenWipeRects[i].x = 0;
                    g_screenWipeRects[i].w = 320;
                    wipeVersion = g_screenWipeVersion;
                    if (wipeVersion == 0) {
                        g_screenWipeRects[i].y = i * 256;
                        g_screenWipeRects[i].h = isCurrent * 14;
                    } else {
                        g_screenWipeRects[i].y = (i << 8) - isCurrent * 14 + 240;
                        g_screenWipeRects[i].h = isCurrent * 14;
                    }
                }
                QueueDrawBufferCopy();
                DrawFullScreenClearRect();
                g_screenFadePhase++;
                break;
            case 1:
                i = g_drawBufferIndex;
                if (g_screenWipeVersion == 0) {
                    g_screenWipeRects[i].y -= 28;
                }
                g_screenWipeRects[i].h += 28;
                if (g_screenWipeRects[i].h < 240) {
                    DrawFullScreenClearRect();
                } else {
                    FinishScreenFade();
                }
                break;
        }
        WaitTaskFrames(1);
    } while (1);
}

/* 0x8001430C */
void PrepareScreenWipe(void)
{
    if (g_drawBufferIndex != 0) {
        if (g_screenMode == 0) {
            g_drawBuffers[0].draw.clip.y = 0;
            g_drawBuffers[0].draw.ofs[1] = 0;
            g_drawBuffers[0].display.disp.y = 0;
            g_drawBuffers[1].draw.clip.y = 0;
            g_drawBuffers[1].draw.ofs[1] = 0;
            g_drawBuffers[1].display.disp.y = 0;
        }
        g_freezeDisplay = 1;
        g_screenWipeActive = 1;
        g_savedDrawClearBackground = g_drawClearBackground;
        g_drawClearBackground = 0;
        g_savedPrimPacketBank = g_primPacketBank;
        g_primPacketBank = 2;
        g_screenFadePhase++;
        g_screenWipeStep = 0;
        SetDrawBuffersClear();
    }
}

/* 0x80014E08 */
void DrawScreenWipeStyle4(void)
{
    int widthScale, heightScale, innerRadius, outerRadius, xShift, yShift, centerX, centerY, i;
    uint32_t *start, *prim, *ot;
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
    if (g_screenWipeTimer > 5) {
        innerRadius = g_screenWipeTimer * 3 - 16;
        outerRadius = innerRadius + 80;
    } else {
        innerRadius = 0;
        outerRadius = g_screenWipeTimer * 6;
    }
    centerX = widthScale * 160;
    centerY = heightScale * 120;
    xShift = yShift = 12;
    if (g_screenMode == 1) {
        yShift = 11;
    }
    prim = start = g_nextPacket;
    if (g_screenWipeVersion != 0)
        SetDrawMode((DR_MODE *)start, 1, 1, 0x120, 0);
    else
        SetDrawMode((DR_MODE *)start, 1, 1, 0x140, 0);
    prim[0] = PACKET_TAG(prim + 3, 2);
    prim += 3;
    for (i = 0; i < 64; i += 2) {
        prim[1] = 0x3a000000;
        prim[3] = 0;
        prim[5] = 0xffffff;
        prim[7] = 0xffffff;
        prim[2] = ((g_cosTable64[i] * innerRadius >> xShift) + centerX) & 0xffff |
                  (uint32_t)((g_sinTable64[i] * innerRadius >> yShift) + centerY) << 16;
        prim[4] = ((g_cosTable64[(i + 2) & 0x3f] * innerRadius >> xShift) + centerX) & 0xffff |
                  (uint32_t)((g_sinTable64[(i + 2) & 0x3f] * innerRadius >> yShift) + centerY) << 16;
        prim[6] = ((g_cosTable64[i] * outerRadius >> xShift) + centerX) & 0xffff |
                  (uint32_t)((g_sinTable64[i] * outerRadius >> yShift) + centerY) << 16;
        prim[8] = ((g_cosTable64[(i + 2) & 0x3f] * outerRadius >> xShift) + centerX) & 0xffff |
                  (uint32_t)((g_sinTable64[(i + 2) & 0x3f] * outerRadius >> yShift) + centerY) << 16;
        prim[0] = PACKET_TAG(prim + 9, 8);
        prim += 9;
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    BeginScreenOverlay(ot); /* widescreen */
    if (!DrawWipeRingUI(innerRadius, outerRadius, centerX, centerY, yShift, g_screenWipeVersion != 0 ? 0x120 : 0x140, 0, 0xffffff)) { /* native UI */
    prim[-9] = (prim[-9] & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(start);
    g_nextPacket = prim;
    } /* end of native UI */
    EndScreenOverlay(); /* widescreen */
    if (--g_screenWipeTimer == 0) {
        g_screenFadeOverlay = 1;
        g_screenFadePhase++;
        g_screenFadeLevel = 0xff;
        g_screenWipeStepAndVersion = 0;
    }
}

/* 0x800141C4 */
void RunCenterBoxScreenWipe(void)
{
    int i;
    int isCurrent;
    do {
        switch (g_screenFadePhase) {
            case 0:
                for (i = 0; i < 2; i++) {
                    isCurrent = i == g_drawBufferIndex;
                    g_screenWipeRects[i].x = 160 - isCurrent * 4;
                    g_screenWipeRects[i].y = (i << 8) - isCurrent * 3 + 120;
                    g_screenWipeRects[i].w = isCurrent * 8;
                    g_screenWipeRects[i].h = isCurrent * 6;
                }
                QueueDrawBufferCopy();
                DrawFullScreenClearRect();
                g_screenFadePhase++;
                break;
            case 1:
                i = g_drawBufferIndex;
                g_screenWipeRects[i].x -= 8;
                g_screenWipeRects[i].y -= 6;
                g_screenWipeRects[i].w += 16;
                g_screenWipeRects[i].h += 12;
                if (g_screenWipeRects[i].w < 320) {
                    DrawFullScreenClearRect();
                } else {
                    FinishScreenFade();
                }
                break;
        }
        WaitTaskFrames(1);
    } while (1);
}
