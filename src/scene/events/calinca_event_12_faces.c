#include "face_animation.h"

/* 0x800ECE3C */
FaceStep g_calincaEvent12PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ECE40 */
FaceStep g_calincaEvent12PlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ECE74 */
FaceAnimation g_calincaEvent12PlayerEyeAnimations[] = {
    /* 0 */ g_calincaEvent12PlayerEyeAnimation0,
    /* 1 */ g_calincaEvent12PlayerEyeAnimation1,
};

/* 0x800ECE50 */
FaceStep g_calincaEvent12PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ECE54 */
FaceStep g_calincaEvent12PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800ECE7C */
FaceAnimation g_calincaEvent12PlayerMouthAnimations[] = {
    /* 0 */ g_calincaEvent12PlayerMouthAnimation0,
    /* 1 */ g_calincaEvent12PlayerMouthAnimation1,
};
