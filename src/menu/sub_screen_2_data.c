#include "gpu_primitives.h"
#include "menu_data.h"
#include "menu_drawing_data.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x801E12C0 */
signed char g_stageLocationNameIds[96] = {
    -1, -1, -1, -1, 2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  20, 4,  4,  16, 16, 16, 7,  7,  7,
    7,  7,  7,  7,  -1, 4,  2,  8,  8,  8,  8,  8,  6,  6,  18, 18, 18, 9,  9,  9,  9,  19, 19, 19,
    8,  8,  6,  18, 18, 17, 17, 17, 17, -1, -1, 9,  9,  5,  5,  5,  10, 25, 25, 26, 26, 26, -1, 3,
    9,  -1, 27, -1, 26, 24, 21, 22, 23, 21, -1, -1, -1, -1, 10, -1, 26, -1, -1, -1, 26, 0,  0,  0,
};

/* 0x801E13B4 */
PageFrameRect g_pageFrameWindows[4] = {
    { 12, 177, 296, 39 },
    { 12, 168, 296, 48 },
    { 12, 168, 0, 0 },
    { 88, 153, 216, 64 },
};

/* 0x801E13E4 */
uint16_t g_pageTitleHeights[4] = { 88, 0, 88, 174 };

/* 0x801E2964 */
BoxPoint g_menuActorViews[4] = {
    { 40, 0 },
    { 40, 0 },
    { 2, 22 },
    { 48, -20 },
};

/* 0x801E2974 */
ScreenRect g_menuActorClipRects[4] = {
    { 0, 0, 320, 240 },
    { 0, 0, 320, 240 },
    { 139, 119, 46, 46 },
    { 0, 0, 320, 240 },
};
