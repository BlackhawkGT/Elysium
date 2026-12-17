#include "face_animation.h"

/* 0x800EFA2C */
FaceStep g_calincaEvent4DPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800EFA30 */
FaceStep g_calincaEvent4DPlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800EFA64 */
FaceAnimation g_calincaEvent4DPlayerEyeAnimations[] = {
    /* 0 */ g_calincaEvent4DPlayerEyeAnimation0,
    /* 1 */ g_calincaEvent4DPlayerEyeAnimation1,
};

/* 0x800EFA40 */
FaceStep g_calincaEvent4DPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800EFA44 */
FaceStep g_calincaEvent4DPlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800EFA6C */
FaceAnimation g_calincaEvent4DPlayerMouthAnimations[] = {
    /* 0 */ g_calincaEvent4DPlayerMouthAnimation0,
    /* 1 */ g_calincaEvent4DPlayerMouthAnimation1,
};
