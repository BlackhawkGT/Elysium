#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "main_flow_functions.h"
#include "main_thread_shutdown.h"
#include "main_threads.h"
#include "packet_tags.h"
#include "runtime_startup.h"
#include "screen_fade_start.h"
#include "screen_fade_state.h"
#include "screen_fade_tasks.h"
#include "screen_fades.h"
#include "ps1_libgpu.h"

/* 0x80013610 */
void UpdateScreenFadeOverlay(void)
{
    int level;
    ScreenFadeState *fade = &g_screenFadeState;
    if (g_displayTransitionCounter != 0) {
        if (g_displayTransitionCounter++ > ((g_screenMode >> 1) + 1) * 4) {
            g_displayTransitionCounter = 0;
            SetDispMask(1);
        } else {
            ClearImage(&g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle, 0, 0, 0);
            SetDispMask(0);
        }
    }
    if (fade->overlay != 0) {
        level = fade->level;
        PRIM_RGBC(&g_screenFadePackets[g_drawBufferIndex]) = ((level << 16) | 0x62000000) | (level << 8) | level;
        PRIM_WH(&g_screenFadePackets[g_drawBufferIndex]) =
            ((g_screenMode >> 1) + 1) * 320 | (((g_screenMode + 1) >> 1) + 1) * 0xf00000;
        g_screenFadeModePackets[g_drawBufferIndex].tag = PACKET_TAG(&g_screenFadePackets[g_drawBufferIndex], 2);
        g_screenFadeModePackets[g_drawBufferIndex].code[0] = g_screenFadeState.texturePage | 0xe1000000;
        if (!DrawScreenFadeUI(level, fade->texturePage, ((g_screenMode >> 1) + 1) * 0x140, /* native UI */
                              (((g_screenMode + 1) >> 1) + 1) * 0xf0)) { /* native UI */
        addPrims(&g_currentDrawBuffer->orderingTable[1], &g_screenFadeModePackets[g_drawBufferIndex],
                 &g_screenFadePackets[g_drawBufferIndex]);
                 } /* end of native UI */
    }
}

/* 0x80013820 */
void InitScreenFillPackets(void)
{
    uint32_t i;

    for (i = 0; i < 2; i++) {
        setTile(&g_screenFadePackets[i]);
        setXY0(&g_screenFadePackets[i], 0, 0);
        setWH(&g_screenFadePackets[i], ((g_screenMode >> 1) + 1) * 320, (((g_screenMode + 1) >> 1) + 1) * 240);
        setlen(&g_screenFadeModePackets[i], 2);
        *g_screenFadeModePackets[i].code = GPU_DRAW_MODE(GetTPage(2, 2, 0, 0) & 0x9ff, 0, 0);
        *(g_screenFadeModePackets[i].code + 1) = 0;
    }
}

/* 0x80013C3C */
void ScreenFadeColorTask(void)
{
    ScreenFadeState *fade = &g_screenFadeState;

    if (fade->direction > 0) {
        fade->phase = 0;
        fade->level = 255;
    } else {
        fade->phase = 1;
        fade->level = 0;
    }
    fade->wipeTimer = 0;
    fade->overlay = 1;
    for (;;) {
        switch (fade->phase) {
            case 0:
                fade->level -= fade->speed;
                if (fade->level <= 0) {
                    fade->level = 0;
                    fade->speed = g_ticksPerFrame;
                    fade->phase = 2;
                }
                break;
            case 1:
                fade->level += fade->speed;
                if (fade->level >= 256) {
                    fade->level = 255;
                    fade->speed = g_ticksPerFrame;
                    fade->phase = 2;
                }
                break;
            case 2:
                if (fade->speed == 0) {
                    if (fade->direction == 1) {
                        fade->overlay = 0;
                    }
                    fade->direction = 0;
                    EndCurrentTask();
                } else {
                    fade->speed--;
                }
                break;
        }
        WaitTaskFrames(1);
    }
}

/* 0x80078D20 */
int16_t g_screenFadeDirections[2] = { 1, -1 };

/* 0x80078D24 */
uint16_t g_screenFadeSpeeds[6] = { 255, 64, 16, 8, 4, 0 };

/* 0x80013928 */
void StartScreenFade(uint32_t fade, uint8_t keepPacketBank)
{
    int additive;

    if (g_screenFadeState.direction != 0) {
        return;
    }
    if (fade > 52) {
        return;
    }
    switch (fade) {
        case 0:
            g_displayTransitionCounter = 1;
            g_screenFadeState.overlay = 0;
            return;
        case 1:
        case 2:
        case 3:
        case 4:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
            g_screenFadeState.kind = 0;
            g_screenFadeState.direction = g_screenFadeDirections[(int)fade >> 4];
            g_screenFadeState.speed = g_screenFadeSpeeds[fade & 7];
            additive = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 25:
        case 26:
        case 27:
        case 28:
            g_screenFadeState.kind = 1;
            g_screenFadeState.direction = g_screenFadeDirections[(int)fade >> 4];
            g_screenFadeState.speed = g_screenFadeSpeeds[fade & 7];
            additive = 1;
            break;
        case 32:
        case 33:
        case 34:
        case 35:
            g_screenFadeState.kind = 2;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            g_screenFadeState.wipeVersion = fade - 32;
            /* This file clears the timer as a whole word, with the three bytes after it. */
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = -1;
            additive = fade - 32;
            break;
        case 36:
        case 37:
            g_screenFadeState.kind = 4;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            g_screenFadeState.wipeVersion = fade - 36;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = -1;
            additive = fade - 36;
            break;
        case 38:
        case 39:
            g_screenFadeState.kind = 5;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            g_screenFadeState.wipeVersion = fade - 38;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = -1;
            additive = fade - 38;
            break;
        case 40:
        case 41:
            g_screenFadeState.kind = 6;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            g_screenFadeState.wipeVersion = fade - 40;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = -1;
            additive = fade - 40;
            break;
        case 42:
        case 43:
            g_screenFadeState.kind = 3;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            g_screenFadeState.wipeVersion = fade - 42;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = -1;
            additive = fade - 42;
            break;
        case 48:
        case 49:
            additive = 0;
            g_screenFadeState.kind = 7;
            g_screenFadeState.wipeVersion = fade - 48;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = 1;
            break;
        case 50:
        case 51:
            additive = 0;
            g_screenFadeState.kind = 8;
            g_screenFadeState.wipeVersion = fade - 50;
            g_screenFadeState.phase = 0;
            g_screenFadeState.wipeStep = 0;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = 1;
            break;
        case 52:
            additive = 0;
            g_screenFadeState.kind = 9;
            g_screenFadeState.phase = 0;
            *(uint32_t *)&g_screenFadeState.wipeTimer = 0;
            g_screenFadeState.direction = 1;
            break;
        default:
            return;
    }
    g_screenFadeState.keepPacketBank = keepPacketBank;
    g_screenFadeState.texturePage = GetTPage(2, 2 - (additive & 1), 0, 0);
    CreateCooperativeTask(2, RunScreenFadeTask);
}
