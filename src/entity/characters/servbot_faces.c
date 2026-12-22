#include "face_animation.h"

/* 0x800F1EF4 */
FaceStep g_servbotEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1EF8 */
FaceStep g_servbotEndingEyeAnimation1[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F1F18 */
FaceStep g_servbotEndingEyeAnimation2[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F1F1C */
FaceAnimation g_servbotEndingEyeAnimations[] = {
    /* 0 */ g_servbotEndingEyeAnimation0,
    /* 1 */ g_servbotEndingEyeAnimation1,
    /* 2 */ g_servbotEndingEyeAnimation2,
};
