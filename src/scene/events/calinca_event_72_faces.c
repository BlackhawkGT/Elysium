#include "face_animation.h"

/* 0x800F26D8 */
FaceStep g_calincaEvent72PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F26DC */
FaceStep g_calincaEvent72PlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F2710 */
FaceAnimation g_calincaEvent72PlayerEyeAnimations[] = {
    /* 0 */ g_calincaEvent72PlayerEyeAnimation0,
    /* 1 */ g_calincaEvent72PlayerEyeAnimation1,
};

/* 0x800F26EC */
FaceStep g_calincaEvent72PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F26F0 */
FaceStep g_calincaEvent72PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F2718 */
FaceAnimation g_calincaEvent72PlayerMouthAnimations[] = {
    /* 0 */ g_calincaEvent72PlayerMouthAnimation0,
    /* 1 */ g_calincaEvent72PlayerMouthAnimation1,
};
