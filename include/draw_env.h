#ifndef MML2_DRAW_ENV_H
#define MML2_DRAW_ENV_H

#include "gpu_primitives.h"
#include "scalar_types.h"

typedef struct DISPENV {
    ScreenRect disp;
    ScreenRect screen;
    uint8_t isinter;
    uint8_t isrgb24;
    uint8_t pad0;
    uint8_t pad1;
} DISPENV;

typedef struct DRAWENV {
    ScreenRect clip;
    int16_t ofs[2];
    ScreenRect tw;
    uint16_t tpage;
    uint8_t dtd;
    uint8_t dfe;
    uint8_t isbg;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint32_t dr_env[16];
} DRAWENV;

typedef struct DrawBuffer {
    DISPENV display;
    DRAWENV draw;
    uint32_t orderingTable[8];
} DrawBuffer;

#endif
