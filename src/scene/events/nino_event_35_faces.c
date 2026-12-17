#include "face_animation.h"

/* 0x80105464 */
FaceStep g_ninoEvent35PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x8010546C */
FaceStep g_ninoEvent35PlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x8010549C */
FaceStep g_ninoEvent35PlayerEyeAnimation2[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x801054A8 */
FaceStep g_ninoEvent35PlayerEyeAnimation3[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(20, 3),
};

/* 0x801054D8 */
FaceAnimation g_ninoEvent35PlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent35PlayerEyeAnimation0,
    /* 1 */ g_ninoEvent35PlayerEyeAnimation1,
    /* 2 */ g_ninoEvent35PlayerEyeAnimation2,
    /* 3 */ g_ninoEvent35PlayerEyeAnimation3,
};

/* 0x80105468 */
FaceStep g_ninoEvent35PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x8010547C */
FaceStep g_ninoEvent35PlayerMouthAnimation1[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x801054B4 */
FaceStep g_ninoEvent35PlayerMouthAnimation2[] = {
    FACE_SHOW(25, 3), FACE_SHOW(23, 3), FACE_SHOW(24, 3), FACE_SHOW(23, 3),
    FACE_SHOW(25, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x801054D4 */
FaceStep g_ninoEvent35PlayerMouthAnimation3[] = {
    FACE_SHOW_STOP(23, 3),
};

/* 0x801054E8 */
FaceAnimation g_ninoEvent35PlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent35PlayerMouthAnimation0,
    /* 1 */ g_ninoEvent35PlayerMouthAnimation1,
    /* 2 */ g_ninoEvent35PlayerMouthAnimation2,
    /* 3 */ g_ninoEvent35PlayerMouthAnimation3,
};
