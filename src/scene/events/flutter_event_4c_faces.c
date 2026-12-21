#include "face_animation.h"

/* 0x800F25CC in DAT/ST09T.BIN */
FaceStep g_flutterEvent4CPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F25D0 in DAT/ST09T.BIN */
FaceStep g_flutterEvent4CPlayerEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F2604 in DAT/ST09T.BIN */
/* 0x800F0114 in DAT/ST04T.BIN */
FaceAnimation g_flutterEvent4CPlayerEyeAnimations[] = {
    /* 0 */ g_flutterEvent4CPlayerEyeAnimation0,
    /* 1 */ g_flutterEvent4CPlayerEyeAnimation1,
};

/* 0x800F25E0 in DAT/ST09T.BIN */
FaceStep g_flutterEvent4CPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F25E4 in DAT/ST09T.BIN */
FaceStep g_flutterEvent4CPlayerMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F260C in DAT/ST09T.BIN */
/* 0x800F011C in DAT/ST04T.BIN */
FaceAnimation g_flutterEvent4CPlayerMouthAnimations[] = {
    /* 0 */ g_flutterEvent4CPlayerMouthAnimation0,
    /* 1 */ g_flutterEvent4CPlayerMouthAnimation1,
};
