#include "calinca_event_73_steps.h"
#include "door_scene_cues.h"
#include "door_scene_walk.h"
#include "door_scenes.h"
#include "event_scene_14.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800EFB84 in DAT/ST1AT.BIN (US 0x800EFE90) */
extern EventStep g_doorScene0Timeline[5];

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

/* 0x80101504 in DAT/ST3CT.BIN */
/* 0x800F4B10 in DAT/ST08T.BIN */
extern EventStep g_doorScene1Timeline[5];

/* 0x800EFC04 in DAT/ST1AT.BIN (US 0x800EFF10) */
EventStep g_doorScene2Timeline[4] = {
    EVENT_STEP(0, 0, 10, OpenBothDoors),
    EVENT_STEP(0, 1, 10, StopBothDoorsAndWalkPlayer),
    EVENT_STEP(0, 2, 9, CloseBothDoors),
    EVENT_END,
};
