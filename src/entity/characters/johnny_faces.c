#include "face_animation.h"

/* 0x801071BC in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x801071C4 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation1[] = {
    FACE_SHOW(6, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3),
    FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW_LOOP(4, 3),
};

/* 0x801071E4 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation2[] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),
    FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x801071C0 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation3[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107204 in DAT/ST1703T.BIN */
FaceAnimation g_johnnyEyeAnimations[] = {
    /* 0 */ g_johnnyEyeAnimation0,
    /* 1 */ g_johnnyEyeAnimation1,
    /* 2 */ g_johnnyEyeAnimation2,
    /* 3 */ g_johnnyEyeAnimation3,
};
