#include "face_animation.h"

/* 0x80108280 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108288 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x801082B8 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3APlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent3APlayerEyeAnimation0,
    /* 1 */ g_ninoEvent3APlayerEyeAnimation1,
};

/* 0x80108284 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108294 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation1[] = {
    FACE_SHOW(23, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3),
    FACE_SHOW(23, 3), FACE_SHOW(22, 3), FACE_SHOW(23, 3), FACE_SHOW_LOOP(21, 3),
};

/* 0x801082B4 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(21, 3),
};

/* 0x801082C0 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3APlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent3APlayerMouthAnimation0,
    /* 1 */ g_ninoEvent3APlayerMouthAnimation1,
    /* 2 */ g_ninoEvent3APlayerMouthAnimation2,
};
