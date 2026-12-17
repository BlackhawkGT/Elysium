#include "face_animation.h"

/* 0x800F4818 */
FaceStep g_seraOnSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F481C */
FaceStep g_seraOnSulphurBottomEyeAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F482C */
FaceAnimation g_seraOnSulphurBottomEyeAnimations[] = {
    /* 0 */ g_seraOnSulphurBottomEyeAnimation0,
    /* 1 */ g_seraOnSulphurBottomEyeAnimation1,
};

/* 0x800F4834 */
FaceStep g_seraOnSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4838 */
FaceStep g_seraOnSulphurBottomMouthAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW_LOOP(1, 3),
};

/* 0x800F4840 */
FaceAnimation g_seraOnSulphurBottomMouthAnimations[] = {
    /* 0 */ g_seraOnSulphurBottomMouthAnimation0,
    /* 1 */ g_seraOnSulphurBottomMouthAnimation1,
};
