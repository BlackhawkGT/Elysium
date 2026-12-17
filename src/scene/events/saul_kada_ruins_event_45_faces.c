#include "face_animation.h"

/* 0x80107C9C */
FaceStep g_saulKadaRuinsEvent45PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80107CA0 */
FaceStep g_saulKadaRuinsEvent45PlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(26, 3),
};

/* 0x80107CAC */
FaceAnimation g_saulKadaRuinsEvent45PlayerEyeAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent45PlayerEyeAnimation0,
    /* 1 */ g_saulKadaRuinsEvent45PlayerEyeAnimation1,
};

/* 0x80107CB4 */
FaceStep g_saulKadaRuinsEvent45PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x80107CB8 */
FaceStep g_saulKadaRuinsEvent45PlayerMouthAnimation1[] = {
    FACE_SHOW(27, 3), FACE_SHOW(23, 3), FACE_SHOW(26, 3), FACE_SHOW(23, 3),
    FACE_SHOW(27, 3), FACE_SHOW(26, 3), FACE_SHOW(27, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x80107CD8 */
FaceAnimation g_saulKadaRuinsEvent45PlayerMouthAnimations[] = {
    /* 0 */ g_saulKadaRuinsEvent45PlayerMouthAnimation0,
    /* 1 */ g_saulKadaRuinsEvent45PlayerMouthAnimation1,
};
