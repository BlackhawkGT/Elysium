#include "face_animation.h"

/* 0x800F420C */
FaceStep g_klaymoorAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4210 */
FaceAnimation g_klaymoorAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_klaymoorAfterForbiddenIslandEyeAnimation0,
};

/* 0x800F4214 */
FaceStep g_klaymoorAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4218 */
FaceStep g_klaymoorAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW_LOOP(1, 3),
};

/* 0x800F4220 */
FaceAnimation g_klaymoorAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_klaymoorAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_klaymoorAfterForbiddenIslandMouthAnimation1,
};

/* 0x800F1340 */
FaceStep g_klaymoorOpeningEyeAnimation0[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F1344 */
FaceStep g_klaymoorOpeningEyeAnimation1[] = {
    FACE_SHOW(1, 4),
    FACE_SHOW_STOP(2, 4),
};

/* 0x800F134C */
FaceAnimation g_klaymoorOpeningEyeAnimations[] = {
    /* 0 */ g_klaymoorOpeningEyeAnimation0,
    /* 1 */ g_klaymoorOpeningEyeAnimation1,
};
