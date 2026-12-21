#include "scalar_types.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x800F3BCC in DAT/ST04T.BIN */
uintptr_t g_eventScene9CameraScript[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800F3BD4 in DAT/ST04T.BIN */
EventStep g_eventScene9Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
