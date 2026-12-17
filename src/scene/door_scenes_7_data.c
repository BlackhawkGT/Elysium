#include "scalar_types.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x800FE594 */
uintptr_t g_eventScene11CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800FE59C */
EventStep g_eventScene11Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
