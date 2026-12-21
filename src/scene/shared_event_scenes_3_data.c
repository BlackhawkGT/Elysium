#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107EC8 */
uintptr_t g_eventScene10CameraScript[2] = {
    0,
    0xFFFFFFFF,
};

/* 0x80107ED0 */
EventStep g_eventScene10Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};
