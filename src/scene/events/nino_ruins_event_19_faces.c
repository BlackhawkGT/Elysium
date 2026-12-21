#include "face_animation.h"

/* 0x800FAAC4 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FAAC8 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800FAAE4 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent19PlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent19PlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent19PlayerEyeAnimation1,
};

/* 0x800FAAEC in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FAAF0 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800FAB00 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent19PlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent19PlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent19PlayerMouthAnimation1,
};
