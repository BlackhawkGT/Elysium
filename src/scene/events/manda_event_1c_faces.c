#include "face_animation.h"

/* 0x800FC614 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerEyeAnimation0[] = {
    FACE_SHOW(21, 2),
    FACE_SHOW(22, 2),
    FACE_SHOW_STOP(23, 1),
};

/* 0x800FC620 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerEyeAnimation1[] = {
    FACE_SHOW(25, 2),
    FACE_SHOW(22, 2),
    FACE_SHOW_STOP(24, 1),
};

/* 0x800FC62C in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1CPlayerEyeAnimations[] = {
    /* 0 */ g_mandaEvent1CPlayerEyeAnimation0,
    /* 1 */ g_mandaEvent1CPlayerEyeAnimation1,
};

/* 0x800FC634 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation0[] = {
    FACE_SHOW(23, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3),
    FACE_SHOW(23, 3), FACE_SHOW(22, 3), FACE_SHOW(23, 3), FACE_SHOW_LOOP(21, 3),
};

/* 0x800FC654 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation1[] = {
    FACE_SHOW(26, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_LOOP(24, 3),
};

/* 0x800FC674 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation2[] = {
    FACE_SHOW(29, 3), FACE_SHOW(27, 3), FACE_SHOW(28, 3), FACE_SHOW(27, 3),
    FACE_SHOW(29, 3), FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW_LOOP(27, 3),
};

/* 0x800FC694 in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1CPlayerMouthAnimations[] = {
    /* 0 */ g_mandaEvent1CPlayerMouthAnimation0,
    /* 1 */ g_mandaEvent1CPlayerMouthAnimation1,
    /* 2 */ g_mandaEvent1CPlayerMouthAnimation2,
};
