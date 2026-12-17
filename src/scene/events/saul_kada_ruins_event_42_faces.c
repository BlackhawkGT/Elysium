#include "face_animation.h"

/* 0x801075F4 */
FaceStep g_saulKadaRuinsEvent42PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x801075F8 */
FaceStep g_saulKadaRuinsEvent42PlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x80107604 */
FaceAnimation g_saulKadaRuinsEvent42PlayerEyeAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent42PlayerEyeAnimation0,
    /* 1 */ g_saulKadaRuinsEvent42PlayerEyeAnimation1,
};

/* 0x8010760C */
FaceStep g_saulKadaRuinsEvent42PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80107610 */
FaceStep g_saulKadaRuinsEvent42PlayerMouthAnimation1[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x80107630 */
FaceAnimation g_saulKadaRuinsEvent42PlayerMouthAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent42PlayerMouthAnimation0,
    /* 1 */ g_saulKadaRuinsEvent42PlayerMouthAnimation1,
};
