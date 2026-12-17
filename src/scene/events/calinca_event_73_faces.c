#include "face_animation.h"

/* 0x800ED00C */
FaceStep g_calincaEvent73PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ED010 */
FaceStep g_calincaEvent73PlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ED044 */
FaceAnimation g_calincaEvent73PlayerEyeAnimations[] = {
    /* 0 */ g_calincaEvent73PlayerEyeAnimation0,
    /* 1 */ g_calincaEvent73PlayerEyeAnimation1,
};

/* 0x800ED020 */
FaceStep g_calincaEvent73PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800ED024 */
FaceStep g_calincaEvent73PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800ED04C */
FaceAnimation g_calincaEvent73PlayerMouthAnimations[] = {
    /* 0 */ g_calincaEvent73PlayerMouthAnimation0,
    /* 1 */ g_calincaEvent73PlayerMouthAnimation1,
};
