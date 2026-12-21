#include "face_animation.h"
#include "game_globals.h"

/* 0x800EDB8C */
FaceStep g_dataFlutterScenesFace0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EDB90 */
FaceStep g_dataFlutterScenesFace1[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800EDB94 */
FaceStep g_dataFlutterScenesFace2[4] = {
    FACE_SHOW(1, 1),
    FACE_SHOW(2, 1),
    FACE_SHOW(3, 1),
    FACE_SHOW_LOOP(2, 1),
};

/* 0x800EDBA4 */
FaceAnimation g_dataFlutterScenesMotionScript[3] = {
    /* 0 */ g_dataFlutterScenesFace0,
    /* 1 */ g_dataFlutterScenesFace1,
    /* 2 */ g_dataFlutterScenesFace2,
};

/* 0x800F202C */
FaceStep g_dataEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F2030 */
FaceStep g_dataEndingEyeAnimation1[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F203C */
FaceStep g_dataEndingEyeAnimation2[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F205C */
FaceAnimation g_dataEndingEyeAnimations[] = {
    /* 0 */ g_dataEndingEyeAnimation0,
    /* 1 */ g_dataEndingEyeAnimation1,
    /* 2 */ g_dataEndingEyeAnimation2,
};
