#include "event_timeline.h"
#include "game_functions.h"
#include "scene_outer_callbacks.h"

/* 0x800FBD00 */
EventStep g_motherZoneEvent6CTimeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MotherZoneEvent6C_PlacePlayerAndSpawnSera),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, MotherZoneEvent6C_FlashAndQuake), EVENT_END
};
