#include "face_animation.h"

/* 0x80101734 */
FaceStep g_saulKadaRuinsEvent40PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80101738 */
FaceStep g_saulKadaRuinsEvent40PlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x80101744 */
FaceStep g_saulKadaRuinsEvent40PlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(24, 1),
};

/* 0x80101748 */
FaceAnimation g_saulKadaRuinsEvent40PlayerEyeAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent40PlayerEyeAnimation0,
    /* 1 */ g_saulKadaRuinsEvent40PlayerEyeAnimation1,
    /* 2 */ g_saulKadaRuinsEvent40PlayerEyeAnimation2,
};

/* 0x80101754 */
FaceStep g_saulKadaRuinsEvent40PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80101758 */
FaceStep g_saulKadaRuinsEvent40PlayerMouthAnimation1[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x80101778 */
FaceStep g_saulKadaRuinsEvent40PlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(23, 1),
};

/* 0x8010177C */
FaceStep g_saulKadaRuinsEvent40PlayerMouthAnimation3[] = {
    FACE_SHOW(25, 3), FACE_SHOW(23, 3), FACE_SHOW(24, 3), FACE_SHOW(23, 3),
    FACE_SHOW(25, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x8010179C */
FaceAnimation g_saulKadaRuinsEvent40PlayerMouthAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent40PlayerMouthAnimation0,
    /* 1 */ g_saulKadaRuinsEvent40PlayerMouthAnimation1,
    /* 2 */ g_saulKadaRuinsEvent40PlayerMouthAnimation2,
    /* 3 */ g_saulKadaRuinsEvent40PlayerMouthAnimation3,
};
