#include "face_animation.h"

/* 0x800F11C0 */
FaceStep g_teiselOpeningPart1EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F11C4 */
FaceStep g_teiselOpeningPart1EyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F11C8 */
FaceStep g_teiselOpeningPart1EyeAnimation2[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F11CC */
FaceStep g_teiselOpeningPart1EyeAnimation3[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F11D0 */
FaceStep g_teiselOpeningPart1EyeAnimation4[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F11D4 */
FaceAnimation g_teiselOpeningPart1EyeAnimations[] = {
    /* 0 */ g_teiselOpeningPart1EyeAnimation0,
    /* 1 */ g_teiselOpeningPart1EyeAnimation1,
    /* 2 */ g_teiselOpeningPart1EyeAnimation2,
    /* 3 */ g_teiselOpeningPart1EyeAnimation3,
    /* 4 */ g_teiselOpeningPart1EyeAnimation4,
};

/* 0x800F11E8 */
FaceStep g_teiselOpeningPart1MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F11EC */
FaceStep g_teiselOpeningPart1MouthAnimation1[] = {
    FACE_SHOW(1, 3), FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F120C */
FaceStep g_teiselOpeningPart1MouthAnimation2[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F1210 */
FaceStep g_teiselOpeningPart1MouthAnimation3[] = {
    FACE_SHOW(5, 3), FACE_SHOW(0, 3), FACE_SHOW(6, 3), FACE_SHOW(0, 3),
    FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1230 */
FaceStep g_teiselOpeningPart1MouthAnimation4[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F1234 */
FaceStep g_teiselOpeningPart1MouthAnimation5[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F1238 */
FaceAnimation g_teiselOpeningPart1MouthAnimations[] = {
    /* 0 */ g_teiselOpeningPart1MouthAnimation0,
    /* 1 */ g_teiselOpeningPart1MouthAnimation1,
    /* 2 */ g_teiselOpeningPart1MouthAnimation2,
    /* 3 */ g_teiselOpeningPart1MouthAnimation3,
    /* 4 */ g_teiselOpeningPart1MouthAnimation4,
    /* 5 */ g_teiselOpeningPart1MouthAnimation5,
};

/* 0x800F3A74 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3A78 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F3A7C */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F3A80 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation3[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F3A84 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation4[] = {
    FACE_SHOW(8, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3A90 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation5[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F3A94 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation6[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3A98 */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation7[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3A9C */
FaceStep g_teiselAfterForbiddenIslandEyeAnimation8[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3AA0 in DAT/ST1CT.BIN */
FaceAnimation g_teiselAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_teiselAfterForbiddenIslandEyeAnimation0,
    /* 1 */ g_teiselAfterForbiddenIslandEyeAnimation1,
    /* 2 */ g_teiselAfterForbiddenIslandEyeAnimation2,
    /* 3 */ g_teiselAfterForbiddenIslandEyeAnimation3,
    /* 4 */ g_teiselAfterForbiddenIslandEyeAnimation4,
    /* 5 */ g_teiselAfterForbiddenIslandEyeAnimation5,
    /* 6 */ g_teiselAfterForbiddenIslandEyeAnimation6,
    /* 7 */ g_teiselAfterForbiddenIslandEyeAnimation7,
    /* 8 */ g_teiselAfterForbiddenIslandEyeAnimation8,
};

/* 0x800F3AC4 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3AC8 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x800F3ACC */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation2[] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),
    FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F3AEC */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation3[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3AF0 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation4[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3AF4 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation5[] = {
    FACE_SHOW_STOP(30, 1),
};

/* 0x800F3AF8 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation6[] = {
    FACE_SHOW(8, 2),
    FACE_SHOW_LOOP(2, 2),
};

/* 0x800F3B00 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation7[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F3B04 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation8[] = {
    FACE_SHOW(7, 3), FACE_SHOW(0, 3), FACE_SHOW(6, 3), FACE_SHOW(0, 3),
    FACE_SHOW(7, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F3B24 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation9[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3B28 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation10[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F3B48 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation11[] = {
    FACE_SHOW(5, 3), FACE_SHOW(0, 3), FACE_SHOW(4, 3), FACE_SHOW(0, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F3B68 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation12[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3B6C */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation13[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3B70 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation14[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3B74 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation15[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F3B94 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation16[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3B98 */
FaceStep g_teiselAfterForbiddenIslandMouthAnimation17[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3B9C in DAT/ST1CT.BIN */
FaceAnimation g_teiselAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_teiselAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_teiselAfterForbiddenIslandMouthAnimation1,
    /* 2 */ g_teiselAfterForbiddenIslandMouthAnimation2,
    /* 3 */ g_teiselAfterForbiddenIslandMouthAnimation3,
    /* 4 */ g_teiselAfterForbiddenIslandMouthAnimation4,
    /* 5 */ g_teiselAfterForbiddenIslandMouthAnimation5,
    /* 6 */ g_teiselAfterForbiddenIslandMouthAnimation6,
    /* 7 */ g_teiselAfterForbiddenIslandMouthAnimation7,
    /* 8 */ g_teiselAfterForbiddenIslandMouthAnimation8,
    /* 9 */ g_teiselAfterForbiddenIslandMouthAnimation9,
    /* 10 */ g_teiselAfterForbiddenIslandMouthAnimation10,
    /* 11 */ g_teiselAfterForbiddenIslandMouthAnimation11,
    /* 12 */ g_teiselAfterForbiddenIslandMouthAnimation12,
    /* 13 */ g_teiselAfterForbiddenIslandMouthAnimation13,
    /* 14 */ g_teiselAfterForbiddenIslandMouthAnimation14,
    /* 15 */ g_teiselAfterForbiddenIslandMouthAnimation15,
    /* 16 */ g_teiselAfterForbiddenIslandMouthAnimation16,
    /* 17 */ g_teiselAfterForbiddenIslandMouthAnimation17,
};

/* 0x800F5CE4 */
FaceStep g_teiselOpeningPart2EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5CE8 */
FaceStep g_teiselOpeningPart2EyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F5CEC in DAT/ST03T.BIN */
FaceAnimation g_teiselOpeningPart2EyeAnimations[] = {
    /* 0 */ g_teiselOpeningPart2EyeAnimation0,
    /* 1 */ g_teiselOpeningPart2EyeAnimation1,
};

/* 0x800F53F4 */
FaceStep g_teiselRunTalkingSceneFromAnimation0EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F53F8 in DAT/ST3AT.BIN */
FaceAnimation g_teiselRunTalkingSceneFromAnimation0EyeAnimations[] = {
    /* 0 */ g_teiselRunTalkingSceneFromAnimation0EyeAnimation0,
};

/* 0x800F53FC */
FaceStep g_teiselRunTalkingSceneFromAnimation0MouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F541C */
FaceStep g_teiselRunTalkingSceneFromAnimation0MouthAnimation1[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F543C */
FaceStep g_teiselRunTalkingSceneFromAnimation0MouthAnimation2[] = {
    FACE_SHOW(7, 4), FACE_SHOW(3, 4), FACE_SHOW(6, 4), FACE_SHOW(3, 4),
    FACE_SHOW(7, 4), FACE_SHOW(6, 4), FACE_SHOW(7, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F545C in DAT/ST3AT.BIN */
FaceAnimation g_teiselRunTalkingSceneFromAnimation0MouthAnimations[] = {
    /* 0 */ g_teiselRunTalkingSceneFromAnimation0MouthAnimation0,
    /* 1 */ g_teiselRunTalkingSceneFromAnimation0MouthAnimation1,
    /* 2 */ g_teiselRunTalkingSceneFromAnimation0MouthAnimation2,
};

/* 0x800F5CF4 */
FaceStep g_teiselOpeningPart2MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5CF8 */
FaceStep g_teiselOpeningPart2MouthAnimation1[] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F5D18 */
FaceStep g_teiselOpeningPart2MouthAnimation2[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5D1C */
FaceStep g_teiselOpeningPart2MouthAnimation3[] = {
    FACE_SHOW(3, 3), FACE_SHOW(0, 3), FACE_SHOW(4, 3), FACE_SHOW(0, 3),
    FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F5D3C */
FaceAnimation g_teiselOpeningPart2MouthAnimations[] = {
    /* 0 */ g_teiselOpeningPart2MouthAnimation0,
    /* 1 */ g_teiselOpeningPart2MouthAnimation1,
    /* 2 */ g_teiselOpeningPart2MouthAnimation2,
    /* 3 */ g_teiselOpeningPart2MouthAnimation3,
};
