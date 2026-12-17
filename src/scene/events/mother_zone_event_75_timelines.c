#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x80101B64 */
EventStep g_motherZoneEvent75Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MotherZoneEvent75_PushPlayerBackWithShaking),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, MotherZoneEvent75_PlacePlayerAndQuake),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, MotherZoneEvent75_FadeOutMusic), EVENT_END
};
