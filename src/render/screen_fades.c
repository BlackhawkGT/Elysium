#include "ps1_libgpu.h"
#include "screen_fade_state.h"
#include "screen_fades.h"
#include "packet_tags.h"
#include "game_macros.h"
#include "libgpu.h"
#include "runtime_startup.h"
#include "gpu_primitives.h"
#include "screen_fade_tasks.h"
#include "main_thread_shutdown.h"
#include "main_flow_functions.h"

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
