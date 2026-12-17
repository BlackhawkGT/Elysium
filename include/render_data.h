#ifndef MML2_RENDER_DATA_H
#define MML2_RENDER_DATA_H

#include "gpu_primitives.h"
#include "screen_fade_state.h"

typedef ScreenRect WipeRect;

typedef struct POLY_F4 {
    uint32_t tag;
    uint8_t r0, g0, b0, code;
    int16_t x0, y0;
    int16_t x1, y1;
    int16_t x2, y2;
    int16_t x3, y3;
} POLY_F4;

extern WipeRect g_screenWipeRects[2];
extern uint8_t g_savedDrawClearBackground;

typedef union ScreenWipeControl {
    struct {
        signed char step, version;
    } values;
    uint16_t halfword;
} ScreenWipeControl;
#define g_screenWipeControl (*(ScreenWipeControl *)&g_screenFadeState.wipeStep)
#define g_screenWipeStep (g_screenWipeControl.values.step)
#define g_screenWipeVersion (g_screenWipeControl.values.version)
#define g_screenWipeStepAndVersion (g_screenWipeControl.halfword)
#define g_screenWipeTimer (g_screenFadeState.wipeTimer)
#define g_screenFadePhase (g_screenFadeState.phase)
#define g_screenFadeLevel (g_screenFadeState.level)
#define g_freezeDisplay (*(uint8_t *)FAST_MEMORY(0x1F800009))

#endif
