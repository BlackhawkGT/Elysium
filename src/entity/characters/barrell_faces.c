#include "face_animation.h"

/* 0x800F3730 */
FaceStep g_barrellAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3734 */
FaceAnimation g_barrellAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_barrellAfterForbiddenIslandEyeAnimation0,
};

/* 0x800F3738 */
FaceStep g_barrellAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F373C */
FaceStep g_barrellAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(1, 4),
    FACE_SHOW_LOOP(0, 4),
};

/* 0x800F3744 */
FaceStep g_barrellAfterForbiddenIslandMouthAnimation2[] = {
    FACE_SHOW(1, 8),
    FACE_SHOW_STOP(0, 0),
};

/* 0x800F374C */
FaceStep g_barrellAfterForbiddenIslandMouthAnimation3[] = {
    FACE_SHOW(1, 28),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3754 */
FaceStep g_barrellAfterForbiddenIslandMouthAnimation4[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 15),
};

/* 0x800F375C */
FaceAnimation g_barrellAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_barrellAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_barrellAfterForbiddenIslandMouthAnimation1,
    /* 2 */ g_barrellAfterForbiddenIslandMouthAnimation2,
    /* 3 */ g_barrellAfterForbiddenIslandMouthAnimation3,
    /* 4 */ g_barrellAfterForbiddenIslandMouthAnimation4,
};
