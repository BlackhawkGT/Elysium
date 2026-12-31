#include "entity.h"
#include "entity_spawn.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "game_functions.h"
#include "player.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "scene_script.h"

void CalbaniaEvent24_StartAndPlayVoice(EventScene *scene);
void CalbaniaEvent24_ChangeStageAndFinish(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);

/* 0x800FAA48 */
EventSceneStepFunc g_calbaniaEvent24Steps[3] = {
    CalbaniaEvent24_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent24_ChangeStageAndFinish,
};

/* 0x800FAA54 */
/* Padding so the next variable starts on an 8-byte boundary; it holds a leftover instruction in each version. */
#if MML2_REGION_JP
uint32_t g_calbaniaEvent24StepsPadding = 0x488FB500;
#else
uint32_t g_calbaniaEvent24StepsPadding = 0x24420020;
#endif

/* 0x800FA898 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x800FA8A0 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x800FA8A8 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation2[] = {
    FACE_SHOW(26, 3),
    FACE_SHOW(25, 3),
    FACE_SHOW_LOOP(24, 70),
};

/* 0x800FA8F8 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation3[] = {
    FACE_SHOW_STOP(27, 70),
};

/* 0x800FA92C in DAT/ST31T.BIN */
FaceAnimation g_calbaniaEvent24PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent24PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent24PlayerEyeAnimation1,
    /* 2 */ g_calbaniaEvent24PlayerEyeAnimation2,
    /* 3 */ g_calbaniaEvent24PlayerEyeAnimation3,
};

/* 0x800FA89C */
FaceStep g_calbaniaEvent24PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x800FA8A4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x800FA8B4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation2[] = {
    FACE_SHOW(26, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_LOOP(24, 3),
};

/* 0x800FA8D4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation3[] = {
    FACE_SHOW(25, 2), FACE_SHOW(26, 4), FACE_SHOW(24, 8), FACE_SHOW(25, 3),          FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_JUMP(24, 3, -5),
};

/* 0x800FA8FC */
FaceStep g_calbaniaEvent24PlayerMouthAnimation4[] = {
    FACE_SHOW_STOP(21, 3),
};

/* 0x800FA900 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation5[] = {
    FACE_SHOW(27, 8), FACE_SHOW(29, 3), FACE_SHOW(27, 8), FACE_SHOW(29, 3), FACE_SHOW(27, 3),      FACE_SHOW(28, 3),
    FACE_SHOW(27, 3), FACE_SHOW(29, 3), FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW_STOP(27, 3),
};

/* 0x800FA93C in DAT/ST31T.BIN */
FaceAnimation g_calbaniaEvent24PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent24PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent24PlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent24PlayerMouthAnimation2,
    /* 3 */ g_calbaniaEvent24PlayerMouthAnimation3,
    /* 4 */ g_calbaniaEvent24PlayerMouthAnimation4,
    /* 5 */ g_calbaniaEvent24PlayerMouthAnimation5,
};

/* 0x800FA85C */
EntitySpawn g_calbaniaEvent24Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x71, 0, 1, 0, { 0, 0, 0, 0 }, -196, 0, 0, 1024 },
};

/* 0x800FA870 */
EntitySpawn g_calbaniaEvent24Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x2D, 2, 3, 0, { 0, 0, 0, 0 }, 832, -64, 0, 3072 },
};

/* 0x800FA884 */
EntitySpawn g_calbaniaEvent24Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x71, 0, 2, 0, { 0, 0, 0, 0 }, -238, 0, 0, 2048 },
};

/* 0x800FA954 */
SceneWord g_calbaniaEvent24CameraScript[] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-743, -94, -249),
    SCENE_CAMERA_ANGLE(2764, 67, 700),
    SCENE_SPAWN(g_calbaniaEvent24Slot0Spawn),

    SCENE_AT_CUE(1, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(1204, -268, 93),
    SCENE_CAMERA_ANGLE(816, 3952, 704),
    SCENE_SPAWN(g_calbaniaEvent24Slot1Spawn),

    SCENE_AT_CUE(2, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-724, -59, -213),
    SCENE_CAMERA_ANGLE(2769, 99, 711),
    SCENE_SPAWN(g_calbaniaEvent24Slot2Spawn),

    SCENE_AT_CUE(3, 0),

    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(2),
    SCENE_FOCUS_AT(-12, -271, 176),
    SCENE_CAMERA_ANGLE(715, 3888, 696),

    SCENE_AT_CUE(4, 0),
    SCENE_END,
};

/* 0x800FAA20 in DAT/ST31T.BIN */
EventStep g_calbaniaEvent24Timeline[] = { EVENT_STEP(0, 0, 330, CalbaniaEvent24_PlayerTalksWithShu),
                                          EVENT_STEP(0, 1, 90, CalbaniaEvent24_SignalBirdbot),
                                          EVENT_STEP(0, 2, 90, CalbaniaEvent24_PlacePlayerAndSignalShu),
                                          EVENT_STEP(0, 3, 45, CalbaniaEvent24_TurnAroundAndLeaveWithShu), EVENT_END };
