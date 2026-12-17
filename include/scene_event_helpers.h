#ifndef MML2_SCENE_EVENT_HELPERS_H
#define MML2_SCENE_EVENT_HELPERS_H

#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "scene_data.h"

typedef union UnitPlacementData {
    Unit object;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        PositionSpot position;
    } spawn;
} UnitPlacementData;

typedef struct Stage02ScreenRects {
    ScreenRect rectangles[3];
} Stage02ScreenRects;

extern ScheduledSpawn *g_eventSpawnSchedule;
extern ScreenRect g_stage02FixedScreenRect[1];
extern Stage02ScreenRects g_stage02ShrinkingScreenRects;
extern int16_t g_saulKadaFallingDebrisSettings[8][6];

#endif
