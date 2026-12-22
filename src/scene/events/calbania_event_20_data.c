#include "entity_spawn.h"
#include "face_animation.h"
#include "game_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x80108BD8 */
int16_t g_calbaniaEvent20RiseHeights[60] = {
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   114, 217, 308, 388, 459, 520, 572,
    616, 653, 684, 708, 727, 742, 752, 760, 764, 767, 767, 767, 767, 767, 767, 767, 767, 767, 767, 767,
    767, 767, 767, 767, 764, 760, 752, 742, 727, 708, 684, 653, 616, 572, 520, 459, 388, 308, 217, 114,
};

void CalbaniaEvent20_StartAndPlayVoice(EventScene *scene);
void CalbaniaEvent20_RunTimelineAndRaisePlayer(EventScene *scene);
void CalbaniaEvent20_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108BCC in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent20Steps[] = {
    CalbaniaEvent20_StartAndPlayVoice,
    CalbaniaEvent20_RunTimelineAndRaisePlayer,
    CalbaniaEvent20_ChangeAreaAndFinish,
};

void CalbaniaEvent20_PlacePlayerBetweenTwins(EventScene *scene);
void CalbaniaEvent20_StartRisingPlayer(EventScene *scene);
void CalbaniaEvent20_MovePlayerForward(EventScene *scene);
void CalbaniaEvent20_WaitAndChangeArea(EventScene *scene);

/* 0x80108B80 in DAT/ST1F01T.BIN, DAT/ST1F02T.BIN and DAT/ST1FT.BIN */
EventStep g_calbaniaEvent20Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalbaniaEvent20_PlacePlayerBetweenTwins),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalbaniaEvent20_StartRisingPlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalbaniaEvent20_MovePlayerForward),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalbaniaEvent20_WaitAndChangeArea),
    EVENT_END,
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

/* 0x80108BA8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108BAC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x80108BC0 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent20PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent20PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent20PlayerEyeAnimation1,
};

/* 0x80108BBC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108BC8 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent20PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent20PlayerMouthAnimation0,
};
