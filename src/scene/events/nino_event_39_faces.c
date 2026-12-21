#include "face_animation.h"

/* 0x80107EC8 in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107ED0 in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x80107ED8 in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerEyeAnimation2[] = {
    FACE_SHOW(25, 3),
    FACE_SHOW(26, 3),
    FACE_SHOW_STOP(27, 3),
};

/* 0x80107EE4 in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerEyeAnimation3[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107EF0 in DAT/ST1703T.BIN */
FaceAnimation g_ninoEvent39PlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent39PlayerEyeAnimation0,
    /* 1 */ g_ninoEvent39PlayerEyeAnimation1,
    /* 2 */ g_ninoEvent39PlayerEyeAnimation2,
    /* 3 */ g_ninoEvent39PlayerEyeAnimation3,
};

/* 0x80107ECC in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107ED4 in DAT/ST17T.BIN */
FaceStep g_ninoEvent39PlayerMouthAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x80107F00 in DAT/ST1703T.BIN */
FaceAnimation g_ninoEvent39PlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent39PlayerMouthAnimation0,
    /* 1 */ g_ninoEvent39PlayerMouthAnimation1,
};
