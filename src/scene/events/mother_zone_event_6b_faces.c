#include "face_animation.h"

/* 0x800FBAD0 */
FaceStep g_motherZoneEvent6BPlayerEyeAnimation0[] = {
    FACE_SHOW(28, 2),
    FACE_SHOW(27, 2),
    FACE_SHOW_STOP(26, 1),
};

/* 0x800FBADC */
FaceStep g_motherZoneEvent6BPlayerEyeAnimation1[] = {
    FACE_SHOW(31, 2),
    FACE_SHOW(30, 2),
    FACE_SHOW_STOP(29, 1),
};

/* 0x800FBAE8 */
FaceAnimation g_motherZoneEvent6BPlayerEyeAnimations[] = {
    /* 0 */ g_motherZoneEvent6BPlayerEyeAnimation0,
    /* 1 */ g_motherZoneEvent6BPlayerEyeAnimation1,
};

/* 0x800FBAF0 */
FaceStep g_motherZoneEvent6BPlayerMouthAnimation0[] = {
    FACE_SHOW(21, 3), FACE_SHOW(23, 3), FACE_SHOW(22, 3), FACE_SHOW(23, 3),
    FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x800FBB10 */
FaceAnimation g_motherZoneEvent6BPlayerMouthAnimations[] = {
    /* 0 */ g_motherZoneEvent6BPlayerMouthAnimation0,
};
