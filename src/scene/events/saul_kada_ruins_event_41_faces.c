#include "face_animation.h"

/* 0x80101A20 */
FaceStep g_saulKadaRuinsEvent41PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80101A24 */
FaceStep g_saulKadaRuinsEvent41PlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(26, 3),
    FACE_SHOW_STOP(27, 3),
};

/* 0x80101A30 */
FaceStep g_saulKadaRuinsEvent41PlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(28, 3),
};

/* 0x80101A34 */
FaceStep g_saulKadaRuinsEvent41PlayerEyeAnimation3[] = {
    FACE_SHOW(29, 3),
    FACE_SHOW_STOP(30, 3),
};

/* 0x80101A3C */
FaceAnimation g_saulKadaRuinsEvent41PlayerEyeAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent41PlayerEyeAnimation0,
    /* 1 */ g_saulKadaRuinsEvent41PlayerEyeAnimation1,
    /* 2 */ g_saulKadaRuinsEvent41PlayerEyeAnimation2,
    /* 3 */ g_saulKadaRuinsEvent41PlayerEyeAnimation3,
};

/* 0x80101A4C */
FaceStep g_saulKadaRuinsEvent41PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(23, 1),
};

/* 0x80101A50 */
FaceStep g_saulKadaRuinsEvent41PlayerMouthAnimation1[] = {
    FACE_SHOW(27, 3), FACE_SHOW(23, 3), FACE_SHOW(26, 3), FACE_SHOW(23, 3),
    FACE_SHOW(27, 3), FACE_SHOW(26, 3), FACE_SHOW(27, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x80101A70 */
FaceStep g_saulKadaRuinsEvent41PlayerMouthAnimation2[] = {
    FACE_SHOW(30, 3), FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW(28, 3),
    FACE_SHOW(30, 3), FACE_SHOW(29, 3), FACE_SHOW(30, 3), FACE_SHOW_LOOP(28, 3),
};

/* 0x80101A90 */
FaceStep g_saulKadaRuinsEvent41PlayerMouthAnimation3[] = {
    FACE_SHOW_STOP(28, 3),
};

/* 0x80101A94 */
FaceAnimation g_saulKadaRuinsEvent41PlayerMouthAnimations[4] = {
    /* 0 */ g_saulKadaRuinsEvent41PlayerMouthAnimation0,
    /* 1 */ g_saulKadaRuinsEvent41PlayerMouthAnimation1,
    /* 2 */ g_saulKadaRuinsEvent41PlayerMouthAnimation2,
    /* 3 */ g_saulKadaRuinsEvent41PlayerMouthAnimation3,
};
