#include "door_scenes.h"
#include "event_timeline.h"
#include "shared_event_scenes.h"

/* 0x800F2F30 in DAT/ST11T.BIN */
EventStep g_stopPlayerSceneTimeline[2] = {
    EVENT_STEP(0, 0, 39, MovePlayerForwardOnFloor),
    EVENT_END,
};
