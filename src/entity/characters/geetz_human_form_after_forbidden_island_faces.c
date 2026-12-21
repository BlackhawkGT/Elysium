#include "face_animation.h"

/* 0x800F4448 */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F444C */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation1[] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F445C */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation2[] = {
    FACE_SHOW(8, 3),  FACE_SHOW(9, 3),  FACE_SHOW(10, 3), FACE_SHOW(9, 3),
    FACE_SHOW(11, 1), FACE_SHOW(10, 3), FACE_SHOW(9, 3),  FACE_SHOW_STOP(8, 3),
};

/* 0x800F447C */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation3[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F4480 */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation4[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F4484 */
FaceStep g_geetzHumanFormAfterForbiddenIslandEyeAnimation5[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F4488 */
FaceAnimation g_geetzHumanFormAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation0,
    /* 1 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation1,
    /* 2 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation2,
    /* 3 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation3,
    /* 4 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation4,
    /* 5 */ g_geetzHumanFormAfterForbiddenIslandEyeAnimation5,
};

/* 0x800F44A0 */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F44A4 */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(8, 3),
    FACE_SHOW_LOOP(9, 3),
};

/* 0x800F44AC */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation2[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F44CC */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation3[] = {
    FACE_SHOW_LOOP(8, 3),
};

/* 0x800F44D0 */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation4[] = {
    FACE_SHOW(8, 12),
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F44D8 */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation5[] = {
    FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW(9, 3),  FACE_SHOW(11, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3),  FACE_SHOW(10, 3), FACE_SHOW_LOOP(11, 3),
};

/* 0x800F44F8 */
FaceStep g_geetzHumanFormAfterForbiddenIslandMouthAnimation6[] = {
    FACE_SHOW_LOOP(11, 3),
};

/* 0x800F44FC */
FaceAnimation g_geetzHumanFormAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation1,
    /* 2 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation2,
    /* 3 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation3,
    /* 4 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation4,
    /* 5 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation5,
    /* 6 */ g_geetzHumanFormAfterForbiddenIslandMouthAnimation6,
};

/* 0x800F2010 */
FaceStep g_geetzHumanFormAfterGeetzBattleEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F2014 in DAT/ST52T.BIN */
FaceAnimation g_geetzHumanFormAfterGeetzBattleEyeAnimations[] = {
    /* 0 */ g_geetzHumanFormAfterGeetzBattleEyeAnimation0,
};

/* 0x800F2018 */
FaceStep g_geetzHumanFormAfterGeetzBattleMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F2038 in DAT/ST52T.BIN */
FaceAnimation g_geetzHumanFormAfterGeetzBattleMouthAnimations[] = {
    /* 0 */ g_geetzHumanFormAfterGeetzBattleMouthAnimation0,
};
