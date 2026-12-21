#include "door_scene_cues.h"
#include "event_scene_14.h"
#include "event_timeline.h"
#include "game_functions.h"

/* 0x800F0AC4 in DAT/ST58T.BIN */
/* 0x8010138C in DAT/ST0FT.BIN */
EventStep g_areaDoorSceneTimeline[] = {
    EVENT_STEP(0, 0, 10, OpenBothDoors),
    EVENT_STEP(0, 1, 10, StopBothDoorsAndWalkPlayer),
    EVENT_STEP(0, 2, 9, CloseBothDoors),
    EVENT_END,
};

/* 0x800F0AE4 in DAT/ST58T.BIN */
/* 0x801013AC in DAT/ST0FT.BIN */
EventStep g_areaDoorSceneReverseTimeline[] = {
    EVENT_STEP(0, 0, 10, OpenBothDoors),
    EVENT_STEP(0, 1, 15, StopBothDoorsAndWalkPlayer),
    EVENT_STEP(0, 2, 9, CloseBothDoors),
    EVENT_END,
};

/* 0x800F0BEC in DAT/ST58T.BIN */
/* 0x80101504 in DAT/ST0FT.BIN */
EventStep g_eventScene14SharedTimeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, EventScene14_MovePlayerToModel),
    EVENT_END,
};
