#ifndef MML2_MENU_DRAWING_DATA_H
#define MML2_MENU_DRAWING_DATA_H

#include "scalar_types.h"
#include "gpu_primitives.h"

typedef struct BoxPoint {
    short x, y;
} BoxPoint;

typedef union DrawArea {
    struct {
        uint32_t a, b;
    } words;
    ScreenRect rectangle;
} DrawArea;
extern DrawArea g_screenModeDrawAreas[][2];
extern BoxPoint g_menuActorViews[4];
extern ScreenRect g_menuActorClipRects[4];

#endif
