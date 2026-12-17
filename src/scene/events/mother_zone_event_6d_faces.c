#include "face_animation.h"

/* 0x80101984 */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation0[] = {
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(20, 1),
};

/* 0x80101990 */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation1[] = {
    FACE_SHOW(25, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(23, 1),
};

/* 0x8010199C */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation2[] = {
    FACE_SHOW(25, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(26, 1),
};

/* 0x801019A8 */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation3[] = {
    FACE_SHOW(28, 3),
    FACE_SHOW(27, 3),
    FACE_SHOW_STOP(26, 1),
};

/* 0x801019B4 */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation4[] = {
    FACE_SHOW(32, 3),
    FACE_SHOW(31, 3),
    FACE_SHOW_STOP(30, 1),
};

/* 0x801019C0 */
FaceStep g_motherZoneEvent6DPlayerEyeAnimation5[] = {
    FACE_SHOW(31, 3),
    FACE_SHOW_STOP(30, 1),
};

/* 0x801019C8 */
FaceAnimation g_motherZoneEvent6DPlayerEyeAnimations[] = {
    /* 0 */ g_motherZoneEvent6DPlayerEyeAnimation0,
    /* 1 */ g_motherZoneEvent6DPlayerEyeAnimation1,
    /* 2 */ g_motherZoneEvent6DPlayerEyeAnimation2,
    /* 3 */ g_motherZoneEvent6DPlayerEyeAnimation3,
    /* 4 */ g_motherZoneEvent6DPlayerEyeAnimation4,
    /* 5 */ g_motherZoneEvent6DPlayerEyeAnimation5,
};

/* 0x801019E0 */
FaceStep g_motherZoneEvent6DPlayerMouthAnimation0[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x80101A00 */
FaceStep g_motherZoneEvent6DPlayerMouthAnimation1[] = {
    FACE_SHOW(26, 3),
    FACE_SHOW_STOP(25, 1),
};

/* 0x80101A08 */
FaceStep g_motherZoneEvent6DPlayerMouthAnimation2[] = {
    FACE_SHOW(32, 4), FACE_SHOW(30, 4), FACE_SHOW(31, 4), FACE_SHOW(30, 4),
    FACE_SHOW(32, 4), FACE_SHOW(31, 4), FACE_SHOW(32, 4), FACE_SHOW_LOOP(30, 4),
};

/* 0x80101A28 */
FaceStep g_motherZoneEvent6DPlayerMouthAnimation3[] = {
    FACE_SHOW(35, 4), FACE_SHOW(30, 4), FACE_SHOW(34, 4), FACE_SHOW(30, 4),
    FACE_SHOW(35, 4), FACE_SHOW(34, 4), FACE_SHOW(35, 4), FACE_SHOW_LOOP(30, 4),
};

/* 0x80101A48 */
FaceAnimation g_motherZoneEvent6DPlayerMouthAnimations[] = {
    /* 0 */ g_motherZoneEvent6DPlayerMouthAnimation0,
    /* 1 */ g_motherZoneEvent6DPlayerMouthAnimation1,
    /* 2 */ g_motherZoneEvent6DPlayerMouthAnimation2,
    /* 3 */ g_motherZoneEvent6DPlayerMouthAnimation3,
};
