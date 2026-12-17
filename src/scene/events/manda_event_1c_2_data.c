#include "event_timeline.h"
#include "game_functions.h"
#include "state_tables.h"
#include "entity_spawn.h"
#include "scene_data.h"
#include "scene_script.h"

void CalbaniaEvent1F_PlacePlayerAndWait(EventScene *scene);
void CalbaniaEvent1F_WaitForCueTime110(EventScene *scene);
void CalbaniaEvent1F_PosePlayerAndChangeEyes(EventScene *scene);
void CalbaniaEvent1F_WaitForCueTime165(EventScene *scene);
void CalbaniaEvent1F_PlayerTalksAndFinish(EventScene *scene);
void CalbaniaEvent20_PlacePlayerBetweenTwins(EventScene *scene);
void CalbaniaEvent20_StartRisingPlayer(EventScene *scene);
void CalbaniaEvent20_MovePlayerForward(EventScene *scene);
void CalbaniaEvent20_WaitAndChangeArea(EventScene *scene);

/* 0x80108998 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent1FTimeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PlacePlayerAndWait),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent1F_WaitForCueTime110),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PosePlayerAndChangeEyes),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent1F_WaitForCueTime165),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PlayerTalksAndFinish),
    EVENT_END,
};

/* 0x80108B80 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent20Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent20_PlacePlayerBetweenTwins),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent20_StartRisingPlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent20_MovePlayerForward),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent20_WaitAndChangeArea),
    EVENT_END,
};

void Stage46Event3C_ChangeArea(EventScene *scene);
void Stage46Event3C_ExplodeAndFadeToWhite(EventScene *scene);
void StartPlayerStandAnimation(EventScene *scene);

/* 0x800F258C */
EventStep g_stage46Event3CTimeline[5] = {
    EVENT_STEP(0, 0, 111, StartPlayerStandAnimation),
    EVENT_STEP(0, 1, 20, DoNothing),
    EVENT_STEP(0, 2, 20, Stage46Event3C_ChangeArea),
    EVENT_STEP(0, 3, 100, Stage46Event3C_ExplodeAndFadeToWhite),
    EVENT_END,
};

/* 0x80108864 */
EntitySpawn g_calbaniaEvent1FFirstPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x43, 3, 0, 0, { 0, 0, 0, 0 }, 5400, -512, -48, 1866 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x43, 3, 1, 0, { 0, 1, 0, 0 }, 5361, -512, 98, 182 },
};

/* 0x8010888C */
EntitySpawn g_calbaniaEvent1FSecondPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x43, 3, 0, 0, { 0, 1, 0, 0 }, 5361, -512, 98, 182 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x43, 3, 1, 0, { 0, 0, 0, 0 }, 5400, -512, -48, 1866 },
};

/* 0x801088B4 */
/* No SCENE_END: the next table's first word reads as a wait for a frame the scene never reaches. */
SceneWord g_calbaniaEvent1FCameraScript[58] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_AT(5739, -664, 257),
    SCENE_CAMERA_ANGLE(2772, 101, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(5410, -674, 320),
    SCENE_CAMERA_ANGLE(2217, 133, -64),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(5378, -645, 45),
    SCENE_CAMERA_ANGLE(3776, 4076, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(5356, -594, 93),
    SCENE_CAMERA_ANGLE(2048, 41, 0),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_AT(5378, -645, 45),
    SCENE_CAMERA_ANGLE(3776, 4076, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent1FTimeline follows on the PS1 */
};

/* 0x80108A54 */
EntitySpawn g_calbaniaEvent20FirstPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x43, 4, 0, 0, { 0, 0, 0, 0 }, 5400, -512, -48, 1866 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x43, 4, 1, 0, { 0, 1, 0, 0 }, 5319, -512, -48, 2944 },
};

/* 0x80108A7C */
EntitySpawn g_calbaniaEvent20SecondPair[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x43, 4, 0, 0, { 0, 1, 0, 0 }, 5319, -512, -48, 2944 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x43, 4, 1, 0, { 0, 0, 0, 0 }, 5400, -512, -48, 1866 },
};

/* 0x80108AA4 */
/* No SCENE_END: the next table's first word reads as a wait for a frame the scene never reaches. */
SceneWord g_calbaniaEvent20CameraScript[56] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(5498, -611, 374),
    SCENE_CAMERA_ANGLE(2284, 101, 0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(5360, -833, 691),
    SCENE_CAMERA_ANGLE(2048, 0, 0),
    SCENE_GLIDE_FOCUS(GLIDE_SLOW_DOWN, 15, 5360, -1271, 471),
    SCENE_GLIDE_ANGLE(GLIDE_SLOW_DOWN, 15, 2048, 0, 0),

    SCENE_AT_CUE(2, 17),
    SCENE_GLIDE_FOCUS(GLIDE_SMOOTH, 6, 5360, -1237, 471),
    SCENE_GLIDE_ANGLE(GLIDE_SMOOTH, 6, 2048, 0, 0),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(5379, -1685, -578),
    SCENE_CAMERA_ANGLE(128, 784, 0),
    TIMELINE_STEP_WORD(0, 0, EVENT_UNTIL_TOLD), /* g_calbaniaEvent20Timeline follows on the PS1 */
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1c_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FCameraScript, sizeof(g_calbaniaEvent1FCameraScript)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FFirstPair, sizeof(g_calbaniaEvent1FFirstPair)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FSecondPair, sizeof(g_calbaniaEvent1FSecondPair)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FTimeline, sizeof(g_calbaniaEvent1FTimeline)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20CameraScript, sizeof(g_calbaniaEvent20CameraScript)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20FirstPair, sizeof(g_calbaniaEvent20FirstPair)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20SecondPair, sizeof(g_calbaniaEvent20SecondPair)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20Timeline, sizeof(g_calbaniaEvent20Timeline)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FCameraScript, sizeof(g_calbaniaEvent1FCameraScript)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FFirstPair, sizeof(g_calbaniaEvent1FFirstPair)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FSecondPair, sizeof(g_calbaniaEvent1FSecondPair)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FTimeline, sizeof(g_calbaniaEvent1FTimeline)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20CameraScript, sizeof(g_calbaniaEvent20CameraScript)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20FirstPair, sizeof(g_calbaniaEvent20FirstPair)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20SecondPair, sizeof(g_calbaniaEvent20SecondPair)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20Timeline, sizeof(g_calbaniaEvent20Timeline)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FCameraScript, sizeof(g_calbaniaEvent1FCameraScript)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FFirstPair, sizeof(g_calbaniaEvent1FFirstPair)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FSecondPair, sizeof(g_calbaniaEvent1FSecondPair)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FTimeline, sizeof(g_calbaniaEvent1FTimeline)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20CameraScript, sizeof(g_calbaniaEvent20CameraScript)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20FirstPair, sizeof(g_calbaniaEvent20FirstPair)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20SecondPair, sizeof(g_calbaniaEvent20SecondPair)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20Timeline, sizeof(g_calbaniaEvent20Timeline)},
    {"DAT/ST46T.BIN", (void *)&g_stage46Event3CTimeline, sizeof(g_stage46Event3CTimeline)},
    {0},
};
