#include "face_animation.h"

/* 0x800F1EA0 */
FaceStep g_theMasterEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1EAC */
FaceStep g_theMasterEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F1EB8 */
FaceStep g_theMasterEyeAnimation2[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F1EC4 */
FaceStep g_theMasterEyeAnimation3[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F1ED0 */
FaceStep g_theMasterEyeAnimation4[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1EDC */
FaceStep g_theMasterEyeAnimation5[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F1EE8 */
FaceStep g_theMasterEyeAnimation6[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F1EF0 */
FaceStep g_theMasterEyeAnimation7[] = {
    FACE_SHOW(14, 3),
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F1EF8 */
FaceStep g_theMasterEyeAnimation8[] = {
    FACE_SHOW(13, 3),
    FACE_SHOW(14, 3),
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F1F04 */
FaceAnimation g_theMasterEyeAnimations[] = {
    /* 0 */ g_theMasterEyeAnimation0,
    /* 1 */ g_theMasterEyeAnimation1,
    /* 2 */ g_theMasterEyeAnimation2,
    /* 3 */ g_theMasterEyeAnimation3,
    /* 4 */ g_theMasterEyeAnimation4,
    /* 5 */ g_theMasterEyeAnimation5,
    /* 6 */ g_theMasterEyeAnimation6,
    /* 7 */ g_theMasterEyeAnimation7,
    /* 8 */ g_theMasterEyeAnimation8,
};

/* 0x800F1F28 */
FaceStep g_theMasterMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F1F48 */
FaceStep g_theMasterMouthAnimation1[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F1F68 */
FaceStep g_theMasterMouthAnimation2[] = {
    FACE_SHOW(9, 4), FACE_SHOW(7, 4), FACE_SHOW(8, 4), FACE_SHOW(7, 4),
    FACE_SHOW(9, 4), FACE_SHOW(8, 4), FACE_SHOW(9, 4), FACE_SHOW_LOOP(7, 4),
};

/* 0x800F1F88 */
FaceStep g_theMasterMouthAnimation3[] = {
    FACE_SHOW(10, 4), FACE_SHOW(7, 4), FACE_SHOW(8, 4),  FACE_SHOW(7, 4),
    FACE_SHOW(10, 4), FACE_SHOW(8, 4), FACE_SHOW(10, 4), FACE_SHOW_LOOP(7, 4),
};

/* 0x800F1FA8 */
FaceStep g_theMasterMouthAnimation4[] = {
    FACE_SHOW(13, 4), FACE_SHOW(11, 4), FACE_SHOW(12, 4), FACE_SHOW(11, 4),
    FACE_SHOW(13, 4), FACE_SHOW(12, 4), FACE_SHOW(13, 4), FACE_SHOW_LOOP(11, 4),
};

/* 0x800F1FC8 */
FaceStep g_theMasterMouthAnimation5[] = {
    FACE_SHOW(15, 4), FACE_SHOW(11, 4), FACE_SHOW(14, 4), FACE_SHOW(11, 4),
    FACE_SHOW(15, 4), FACE_SHOW(14, 4), FACE_SHOW(15, 4), FACE_SHOW_LOOP(11, 4),
};

/* 0x800F1FE8 */
FaceAnimation g_theMasterMouthAnimations[] = {
    /* 0 */ g_theMasterMouthAnimation0,
    /* 1 */ g_theMasterMouthAnimation1,
    /* 2 */ g_theMasterMouthAnimation2,
    /* 3 */ g_theMasterMouthAnimation3,
    /* 4 */ g_theMasterMouthAnimation4,
    /* 5 */ g_theMasterMouthAnimation5,
};
