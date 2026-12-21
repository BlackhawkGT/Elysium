#include "face_animation.h"

/* 0x800FA7AC in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent16PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA7B0 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent16PlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800FA7CC in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent16PlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent16PlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent16PlayerEyeAnimation1,
};

/* 0x800FA7D4 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent16PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA7D8 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent16PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800FA7E8 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent16PlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent16PlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent16PlayerMouthAnimation1,
};
