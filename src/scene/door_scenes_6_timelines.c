#include "door_scene_cues.h"
#include "door_scenes.h"
#include "event_timeline.h"

/* 0x800EFC04 in DAT/ST1AT.BIN (US 0x800EFF10) */
EventStep g_doorScene2Timeline[4] = {
    EVENT_STEP(0, 0, 10, OpenBothDoors),
    EVENT_STEP(0, 1, 10, StopBothDoorsAndWalkPlayer),
    EVENT_STEP(0, 2, 9, CloseBothDoors),
    EVENT_END,
};
