#include "face_animation.h"

/* 0x800FC0BC */
FaceStep g_ninoRuinsEvent5FPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800FC0C0 */
FaceStep g_ninoRuinsEvent5FPlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800FC0F4 */
FaceAnimation g_ninoRuinsEvent5FPlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent5FPlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent5FPlayerEyeAnimation1,
};

/* 0x800FC0D0 */
FaceStep g_ninoRuinsEvent5FPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800FC0D4 */
FaceStep g_ninoRuinsEvent5FPlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800FC0FC */
FaceAnimation g_ninoRuinsEvent5FPlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent5FPlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent5FPlayerMouthAnimation1,
};
