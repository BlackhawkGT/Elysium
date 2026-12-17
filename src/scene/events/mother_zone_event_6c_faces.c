#include "face_animation.h"

/* 0x800FBD18 */
FaceStep g_motherZoneEvent6CPlayerEyeAnimation0[] = {
    FACE_SHOW(22, 2),
    FACE_SHOW(21, 2),
    FACE_SHOW_STOP(20, 1),
};

/* 0x800FBD24 */
FaceStep g_motherZoneEvent6CPlayerEyeAnimation1[] = {
    FACE_SHOW(25, 2),
    FACE_SHOW(24, 2),
    FACE_SHOW_STOP(23, 1),
};

/* 0x800FBD30 */
FaceAnimation g_motherZoneEvent6CPlayerEyeAnimations[] = {
    /* 0 */ g_motherZoneEvent6CPlayerEyeAnimation0,
    /* 1 */ g_motherZoneEvent6CPlayerEyeAnimation1,
};

/* 0x800FBD38 */
FaceStep g_motherZoneEvent6CPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 1),
};

/* 0x800FBD3C */
FaceAnimation g_motherZoneEvent6CPlayerMouthAnimations[] = {
    /* 0 */ g_motherZoneEvent6CPlayerMouthAnimation0,
};
