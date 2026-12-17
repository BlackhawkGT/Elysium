#ifndef MML2_MAP_WINDOW_DRAWING_H
#define MML2_MAP_WINDOW_DRAWING_H

#include "auto_nav_functions.h"
#include "minimap_runtime_state.h"

typedef union MapWindowRuntimeData {
    MapScreenRuntimeState state;
    struct {
        uint8_t _00[0x18];
        short x, y, w, h;
    } window;
} MapWindowRuntimeData;

#define MAP_WINDOW_DATA ((MapWindowRuntimeData *)&g_mapScreenRuntimeState)
#define g_mapWindowRect (MAP_WINDOW_DATA->state.windowRect)
#define g_mapWindowW (MAP_WINDOW_DATA->window.w)
#define PACK_XY(x, y) (((uint32_t)(y) << 16) | ((x) & 0xffff))

#endif
