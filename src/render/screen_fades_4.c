#include "ps1_libgpu.h"
#include "main_threads.h"
#include "screen_fade_start.h"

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
