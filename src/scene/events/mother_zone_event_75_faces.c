#include "face_animation.h"

/* 0x80101B84 */
FaceStep g_motherZoneEvent75PlayerEyeAnimation0[] = {
    FACE_SHOW(22, 2),
    FACE_SHOW(21, 2),
    FACE_SHOW_STOP(20, 1),
};

/* 0x80101B90 */
FaceStep g_motherZoneEvent75PlayerEyeAnimation1[] = {
    FACE_SHOW(25, 2),
    FACE_SHOW(24, 2),
    FACE_SHOW_STOP(23, 1),
};

/* 0x80101B9C */
FaceStep g_motherZoneEvent75PlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(23, 1),
};

/* 0x80101BA0 */
FaceAnimation g_motherZoneEvent75PlayerEyeAnimations[] = {
    /* 0 */ g_motherZoneEvent75PlayerEyeAnimation0,
    /* 1 */ g_motherZoneEvent75PlayerEyeAnimation1,
    /* 2 */ g_motherZoneEvent75PlayerEyeAnimation2,
};

/* 0x80101BAC */
FaceStep g_motherZoneEvent75PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(23, 1),
};

/* 0x80101BB0 */
FaceAnimation g_motherZoneEvent75PlayerMouthAnimations[] = {
    /* 0 */ g_motherZoneEvent75PlayerMouthAnimation0,
};
