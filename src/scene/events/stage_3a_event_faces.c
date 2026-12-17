#include "face_animation.h"

/* 0x800F6704 */
FaceStep g_stage3AEventPlayerEyeAnimation0[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(22, 4),
    FACE_SHOW_STOP(20, 1),
};

/* 0x800F6710 */
FaceStep g_stage3AEventPlayerEyeAnimation1[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(22, 4),
    FACE_SHOW_STOP(23, 1),
};

/* 0x800F671C */
FaceStep g_stage3AEventPlayerEyeAnimation2[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(24, 4),
    FACE_SHOW_STOP(25, 1),
};

/* 0x800F6728 */
FaceStep g_stage3AEventPlayerEyeAnimation3[] = {
    FACE_SHOW(21, 4),
    FACE_SHOW(24, 4),
    FACE_SHOW_STOP(23, 1),
};

/* 0x800F6734 */
FaceAnimation g_stage3AEventPlayerEyeAnimations[] = {
    /* 0 */ g_stage3AEventPlayerEyeAnimation0,
    /* 1 */ g_stage3AEventPlayerEyeAnimation1,
    /* 2 */ g_stage3AEventPlayerEyeAnimation2,
    /* 3 */ g_stage3AEventPlayerEyeAnimation3,
};

/* 0x800F6744 */
FaceStep g_stage3AEventPlayerMouthAnimation0[] = {
    FACE_SHOW(20, 4), FACE_SHOW(22, 4), FACE_SHOW(21, 4), FACE_SHOW(22, 4),
    FACE_SHOW(20, 4), FACE_SHOW(21, 4), FACE_SHOW(20, 4), FACE_SHOW_LOOP(22, 4),
};

/* 0x800F6764 */
FaceStep g_stage3AEventPlayerMouthAnimation1[] = {
    FACE_SHOW(24, 4), FACE_SHOW(23, 4), FACE_SHOW(25, 4), FACE_SHOW(23, 4),
    FACE_SHOW(24, 4), FACE_SHOW(25, 4), FACE_SHOW(24, 4), FACE_SHOW_LOOP(23, 4),
};

/* 0x800F6784 */
FaceAnimation g_stage3AEventPlayerMouthAnimations[] = {
    /* 0 */ g_stage3AEventPlayerMouthAnimation0,
    /* 1 */ g_stage3AEventPlayerMouthAnimation1,
};
