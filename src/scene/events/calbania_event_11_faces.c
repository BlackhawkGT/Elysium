#include "face_animation.h"

/* 0x800F2028 */
FaceStep g_calbaniaEvent11PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F202C */
FaceStep g_calbaniaEvent11PlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F2060 */
FaceAnimation g_calbaniaEvent11PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent11PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent11PlayerEyeAnimation1,
};

/* 0x800F203C */
FaceStep g_calbaniaEvent11PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F2040 */
FaceStep g_calbaniaEvent11PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F2068 */
FaceAnimation g_calbaniaEvent11PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent11PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent11PlayerMouthAnimation1,
};
