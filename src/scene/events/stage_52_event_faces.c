#include "face_animation.h"

/* 0x800FA198 */
FaceStep g_stage52EventPlayerEyeAnimation0[] = {
    FACE_SHOW(23, 4), FACE_SHOW(24, 4), FACE_SHOW(25, 4), FACE_SHOW(21, 4),
    FACE_SHOW(26, 4), FACE_SHOW(23, 4), FACE_SHOW(24, 4), FACE_SHOW_LOOP(25, 4),
};

/* 0x800FA1B8 */
FaceStep g_stage52EventPlayerEyeAnimation1[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(26, 4),
    FACE_SHOW_STOP(28, 4),
};

/* 0x800FA1C4 */
FaceStep g_stage52EventPlayerEyeAnimation2[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(30, 4),
    FACE_SHOW_STOP(29, 4),
};

/* 0x800FA1D0 */
FaceStep g_stage52EventPlayerEyeAnimation3[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(30, 4),
    FACE_SHOW_STOP(31, 4),
};

/* 0x800FA1DC */
FaceAnimation g_stage52EventPlayerEyeAnimations[] = {
    /* 0 */ g_stage52EventPlayerEyeAnimation0,
    /* 1 */ g_stage52EventPlayerEyeAnimation1,
    /* 2 */ g_stage52EventPlayerEyeAnimation2,
    /* 3 */ g_stage52EventPlayerEyeAnimation3,
};

/* 0x800FA1EC */
FaceStep g_stage52EventPlayerMouthAnimation0[] = {
    FACE_SHOW(22, 8), FACE_SHOW(20, 24), FACE_SHOW(22, 8), FACE_SHOW(20, 8), FACE_SHOW(21, 8), FACE_SHOW_STOP(22, 1),
};

/* 0x800FA204 */
FaceStep g_stage52EventPlayerMouthAnimation1[] = {
    FACE_SHOW(20, 4), FACE_SHOW(22, 4), FACE_SHOW(20, 4), FACE_SHOW(21, 4), FACE_SHOW_STOP(22, 4),
};

/* 0x800FA218 */
FaceAnimation g_stage52EventPlayerMouthAnimations[] = {
    /* 0 */ g_stage52EventPlayerMouthAnimation0,
    /* 1 */ g_stage52EventPlayerMouthAnimation1,
};
