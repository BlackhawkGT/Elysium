#include "face_animation.h"

/* 0x800EC928 */
FaceStep g_stage49EventPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EC92C */
FaceStep g_stage49EventPlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800EC948 */
FaceStep g_stage49EventPlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800EC94C */
FaceAnimation g_stage49EventPlayerEyeAnimations[] = {
    /* 0 */ g_stage49EventPlayerEyeAnimation0,
    /* 1 */ g_stage49EventPlayerEyeAnimation1,
    /* 2 */ g_stage49EventPlayerEyeAnimation2,
};

/* 0x800EC958 */
FaceStep g_stage49EventPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EC95C */
FaceStep g_stage49EventPlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800EC96C */
FaceStep g_stage49EventPlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800EC970 */
FaceAnimation g_stage49EventPlayerMouthAnimations[] = {
    /* 0 */ g_stage49EventPlayerMouthAnimation0,
    /* 1 */ g_stage49EventPlayerMouthAnimation1,
    /* 2 */ g_stage49EventPlayerMouthAnimation2,
};
