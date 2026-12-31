#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "player.h"
#include "scene_data.h"
#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

void CalbaniaEvent1F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void CalbaniaEvent1F_RemovePairAndFinish(EventScene *scene);

/* 0x80108A48 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1FSteps[] = {
    CalbaniaEvent1F_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1F_RemovePairAndFinish,
};

void CalbaniaEvent1F_PlacePlayerAndWait(EventScene *scene);
void CalbaniaEvent1F_WaitForCueTime110(EventScene *scene);
void CalbaniaEvent1F_PosePlayerAndChangeEyes(EventScene *scene);
void CalbaniaEvent1F_WaitForCueTime165(EventScene *scene);
void CalbaniaEvent1F_PlayerTalksAndFinish(EventScene *scene);

/* 0x80108998 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent1FTimeline[6] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PlacePlayerAndWait),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent1F_WaitForCueTime110),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PosePlayerAndChangeEyes),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent1F_WaitForCueTime165),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent1F_PlayerTalksAndFinish),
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

/* 0x801089C8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x801089CC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation1[] = {
    FACE_SHOW(27, 3),
    FACE_SHOW(28, 3),
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089D8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089DC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation3[] = {
    FACE_SHOW(31, 3),
    FACE_SHOW(34, 3),
    FACE_SHOW_STOP(30, 3),
};

/* 0x801089E8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation4[] = {
    FACE_SHOW(31, 3),
    FACE_SHOW(32, 3),
    FACE_SHOW_STOP(33, 3),
};

/* 0x80108A24 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1FPlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent1FPlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent1FPlayerEyeAnimation1,
    /* 2 */ g_calbaniaEvent1FPlayerEyeAnimation2,
    /* 3 */ g_calbaniaEvent1FPlayerEyeAnimation3,
    /* 4 */ g_calbaniaEvent1FPlayerEyeAnimation4,
};

/* 0x801089F4 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089F8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation1[] = {
    FACE_SHOW(29, 3),
    FACE_SHOW_STOP(30, 6),
};

/* 0x80108A00 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation2[] = {
    FACE_SHOW(21, 3), FACE_SHOW(30, 3), FACE_SHOW(22, 3), FACE_SHOW(30, 3),
    FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW_LOOP(30, 3),
};

/* 0x80108A20 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation3[] = {
    FACE_SHOW_STOP(30, 3),
};

/* 0x80108A38 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1FPlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent1FPlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent1FPlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent1FPlayerMouthAnimation2,
    /* 3 */ g_calbaniaEvent1FPlayerMouthAnimation3,
};
