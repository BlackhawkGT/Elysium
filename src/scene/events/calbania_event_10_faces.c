#include "face_animation.h"

/* 0x800F1E54 */
FaceStep g_calbaniaEvent10PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F1E58 */
FaceStep g_calbaniaEvent10PlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F1E8C */
FaceAnimation g_calbaniaEvent10PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent10PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent10PlayerEyeAnimation1,
};

/* 0x800F1E68 */
FaceStep g_calbaniaEvent10PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F1E6C */
FaceStep g_calbaniaEvent10PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F1E94 */
FaceAnimation g_calbaniaEvent10PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent10PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent10PlayerMouthAnimation1,
};
