#include "face_animation.h"

/* 0x800F4D44 */
FaceStep g_calincaEvent4FPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F4D48 */
FaceStep g_calincaEvent4FPlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F4D7C */
FaceAnimation g_calincaEvent4FPlayerEyeAnimations[] = {
    /* 0 */ g_calincaEvent4FPlayerEyeAnimation0,
    /* 1 */ g_calincaEvent4FPlayerEyeAnimation1,
};

/* 0x800F4D58 */
FaceStep g_calincaEvent4FPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F4D5C */
FaceStep g_calincaEvent4FPlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F4D84 */
FaceAnimation g_calincaEvent4FPlayerMouthAnimations[] = {
    /* 0 */ g_calincaEvent4FPlayerMouthAnimation0,
    /* 1 */ g_calincaEvent4FPlayerMouthAnimation1,
};
