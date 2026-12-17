#include "face_animation.h"

/* 0x800F47C8 */
FaceStep g_yunaBodyStage1CEyeAnimation0[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F47CC */
FaceAnimation g_yunaBodyStage1CEyeAnimations[] = {
    /* 0 */ g_yunaBodyStage1CEyeAnimation0,
};

/* 0x800F47D0 */
FaceStep g_yunaBodyStage1CMouthAnimation0[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F47D4 */
FaceStep g_yunaBodyStage1CMouthAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW_LOOP(1, 3),
};

/* 0x800F47DC */
FaceAnimation g_yunaBodyStage1CMouthAnimations[] = {
    /* 0 */ g_yunaBodyStage1CMouthAnimation0,
    /* 1 */ g_yunaBodyStage1CMouthAnimation1,
};
