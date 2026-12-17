#include "face_animation.h"

/* 0x801061C0 */
FaceStep g_ninoEvent34PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x801061E8 */
FaceStep g_ninoEvent34PlayerEyeAnimation2[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x801061F8 */
FaceStep g_ninoEvent34PlayerEyeAnimation3[] = {
    FACE_SHOW_STOP(23, 3),
};

/* 0x8010621C */
FaceStep g_ninoEvent34PlayerEyeAnimation4[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x80106228 */
FaceAnimation g_ninoEvent34PlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent34PlayerEyeAnimation0,
    /* 1 */ g_ninoEvent34PlayerEyeAnimation0,
    /* 2 */ g_ninoEvent34PlayerEyeAnimation2,
    /* 3 */ g_ninoEvent34PlayerEyeAnimation3,
    /* 4 */ g_ninoEvent34PlayerEyeAnimation4,
};

/* 0x801061C4 */
FaceStep g_ninoEvent34PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x801061C8 */
FaceStep g_ninoEvent34PlayerMouthAnimation1[] = {
    FACE_SHOW(21, 3), FACE_SHOW(20, 3), FACE_SHOW(22, 3), FACE_SHOW(20, 3),
    FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x801061F4 */
FaceStep g_ninoEvent34PlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(23, 3),
};

/* 0x801061FC */
FaceStep g_ninoEvent34PlayerMouthAnimation3[] = {
    FACE_SHOW(24, 3), FACE_SHOW(23, 3), FACE_SHOW(25, 3), FACE_SHOW(23, 3),
    FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW(24, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x8010623C */
FaceAnimation g_ninoEvent34PlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent34PlayerMouthAnimation0,
    /* 1 */ g_ninoEvent34PlayerMouthAnimation1,
    /* 2 */ g_ninoEvent34PlayerMouthAnimation2,
    /* 3 */ g_ninoEvent34PlayerMouthAnimation3,
};
