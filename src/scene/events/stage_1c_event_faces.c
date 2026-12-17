#include "face_animation.h"

/* 0x800F61A0 */
FaceStep g_stage1CEventPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F61A4 */
FaceStep g_stage1CEventPlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F61A8 */
FaceStep g_stage1CEventPlayerEyeAnimation2[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(3, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F61B8 */
FaceStep g_stage1CEventPlayerEyeAnimation3[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F61BC */
FaceStep g_stage1CEventPlayerEyeAnimation4[] = {
    FACE_SHOW(4, 4),
    FACE_SHOW(5, 4),
    FACE_SHOW_STOP(6, 4),
};

/* 0x800F61C8 */
FaceStep g_stage1CEventPlayerEyeAnimation5[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(3, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F61D8 */
FaceAnimation g_stage1CEventPlayerEyeAnimations[] = {
    /* 0 */ g_stage1CEventPlayerEyeAnimation0,
    /* 1 */ g_stage1CEventPlayerEyeAnimation1,
    /* 2 */ g_stage1CEventPlayerEyeAnimation2,
    /* 3 */ g_stage1CEventPlayerEyeAnimation3,
    /* 4 */ g_stage1CEventPlayerEyeAnimation4,
    /* 5 */ g_stage1CEventPlayerEyeAnimation5,
};

/* 0x800F61F0 */
FaceStep g_stage1CEventPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F61F4 */
FaceStep g_stage1CEventPlayerMouthAnimation1[] = {
    FACE_SHOW(1, 2), FACE_SHOW(3, 2), FACE_SHOW(1, 2), FACE_SHOW(2, 2),
    FACE_SHOW(3, 2), FACE_SHOW(2, 2), FACE_SHOW(3, 2), FACE_SHOW_LOOP(1, 2),
};

/* 0x800F6214 */
FaceStep g_stage1CEventPlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F6218 */
FaceStep g_stage1CEventPlayerMouthAnimation3[] = {
    FACE_SHOW(4, 4),
    FACE_SHOW(5, 4),
    FACE_SHOW_STOP(6, 4),
};

/* 0x800F6224 */
FaceStep g_stage1CEventPlayerMouthAnimation4[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F6228 */
FaceAnimation g_stage1CEventPlayerMouthAnimations[] = {
    /* 0 */ g_stage1CEventPlayerMouthAnimation0,
    /* 1 */ g_stage1CEventPlayerMouthAnimation1,
    /* 2 */ g_stage1CEventPlayerMouthAnimation2,
    /* 3 */ g_stage1CEventPlayerMouthAnimation3,
    /* 4 */ g_stage1CEventPlayerMouthAnimation4,
};
