#include "face_animation.h"

/* 0x800F5E24 */
FaceStep g_yunaOpeningPart2EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5E28 */
FaceStep g_yunaOpeningPart2EyeAnimation1[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F5E2C */
FaceStep g_yunaOpeningPart2EyeAnimation2[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F5E30 */
FaceStep g_yunaOpeningPart2EyeAnimation3[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F5E34 */
FaceStep g_yunaOpeningPart2EyeAnimation4[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5E40 */
FaceStep g_yunaOpeningPart2EyeAnimation5[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5E4C */
FaceAnimation g_yunaOpeningPart2EyeAnimations[] = {
    /* 0 */ g_yunaOpeningPart2EyeAnimation0,
    /* 1 */ g_yunaOpeningPart2EyeAnimation1,
    /* 2 */ g_yunaOpeningPart2EyeAnimation2,
    /* 3 */ g_yunaOpeningPart2EyeAnimation3,
    /* 4 */ g_yunaOpeningPart2EyeAnimation4,
    /* 5 */ g_yunaOpeningPart2EyeAnimation5,
};

/* 0x800F5E64 */
FaceStep g_yunaOpeningPart2MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5E68 */
FaceStep g_yunaOpeningPart2MouthAnimation1[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F5E6C */
FaceStep g_yunaOpeningPart2MouthAnimation2[] = {
    FACE_SHOW(1, 4), FACE_SHOW(0, 4), FACE_SHOW(2, 4), FACE_SHOW(0, 4),
    FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F5E8C */
FaceStep g_yunaOpeningPart2MouthAnimation3[] = {
    FACE_SHOW(3, 4), FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4),
    FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4), FACE_SHOW_LOOP(5, 4),
};

/* 0x800F5EAC */
FaceAnimation g_yunaOpeningPart2MouthAnimations[4] = {
    g_yunaOpeningPart2MouthAnimation0,
    g_yunaOpeningPart2MouthAnimation1,
    g_yunaOpeningPart2MouthAnimation2,
    g_yunaOpeningPart2MouthAnimation3,
};

/* 0x800F3FD8 */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3FDC */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F3FE8 */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation2[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F3FF8 */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation3[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F4008 */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation4[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F4018 */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation5[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F401C */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation6[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F402C */
FaceStep g_yunaAfterForbiddenIslandEyeAnimation7[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(7, 3),
};

/* 0x800F403C in DAT/ST1CT.BIN */
FaceAnimation g_yunaAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_yunaAfterForbiddenIslandEyeAnimation0,
    /* 1 */ g_yunaAfterForbiddenIslandEyeAnimation1,
    /* 2 */ g_yunaAfterForbiddenIslandEyeAnimation2,
    /* 3 */ g_yunaAfterForbiddenIslandEyeAnimation3,
    /* 4 */ g_yunaAfterForbiddenIslandEyeAnimation4,
    /* 5 */ g_yunaAfterForbiddenIslandEyeAnimation5,
    /* 6 */ g_yunaAfterForbiddenIslandEyeAnimation6,
    /* 7 */ g_yunaAfterForbiddenIslandEyeAnimation7,
};

/* 0x800F405C */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4060 */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3),      FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F4084 */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation2[] = {
    FACE_SHOW(1, 20),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F408C */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation3[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F40AC */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation4[] = {
    FACE_SHOW(4, 3), FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F40C4 */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation5[] = {
    FACE_SHOW(4, 3), FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(3, 3),
    FACE_SHOW(4, 3), FACE_SHOW(1, 3), FACE_SHOW(4, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F40E4 */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation6[] = {
    FACE_SHOW(7, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3),
    FACE_SHOW(7, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(5, 3),
};

/* 0x800F4104 */
FaceStep g_yunaAfterForbiddenIslandMouthAnimation7[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F4108 in DAT/ST1CT.BIN */
FaceAnimation g_yunaAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_yunaAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_yunaAfterForbiddenIslandMouthAnimation1,
    /* 2 */ g_yunaAfterForbiddenIslandMouthAnimation2,
    /* 3 */ g_yunaAfterForbiddenIslandMouthAnimation3,
    /* 4 */ g_yunaAfterForbiddenIslandMouthAnimation4,
    /* 5 */ g_yunaAfterForbiddenIslandMouthAnimation5,
    /* 6 */ g_yunaAfterForbiddenIslandMouthAnimation6,
    /* 7 */ g_yunaAfterForbiddenIslandMouthAnimation7,
};

/* 0x800F1E2C */
FaceStep g_yunaAfterGeetzBattleEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1E38 */
FaceStep g_yunaAfterGeetzBattleEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F1E44 in DAT/ST52T.BIN */
FaceAnimation g_yunaAfterGeetzBattleEyeAnimations[] = {
    /* 0 */ g_yunaAfterGeetzBattleEyeAnimation0,
    /* 1 */ g_yunaAfterGeetzBattleEyeAnimation1,
};

/* 0x800F1E4C */
FaceStep g_yunaAfterGeetzBattleMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F1E6C */
FaceStep g_yunaAfterGeetzBattleMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 2), FACE_SHOW(1, 2), FACE_SHOW(0, 2), FACE_SHOW_STOP(2, 2),
};

/* 0x800F1E80 in DAT/ST52T.BIN */
FaceAnimation g_yunaAfterGeetzBattleMouthAnimations[] = {
    /* 0 */ g_yunaAfterGeetzBattleMouthAnimation0,
    /* 1 */ g_yunaAfterGeetzBattleMouthAnimation1,
};

/* 0x800F90C8 */
FaceStep g_yunaEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F90CC */
FaceStep g_yunaEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F90D8 */
FaceStep g_yunaEyeAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F90DC */
FaceStep g_yunaEyeAnimation3[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F90E8 */
FaceStep g_yunaEyeAnimation4[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F90F4 */
FaceStep g_yunaEyeAnimation5[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(5, 3),
};

/* 0x800F9100 */
FaceStep g_yunaEyeAnimation6[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F9104 */
FaceStep g_yunaEyeAnimation7[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(9, 3),
};

/* 0x800F9110 */
FaceStep g_yunaEyeAnimation8[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(10, 3),
};

/* 0x800F911C */
FaceStep g_yunaEyeAnimation9[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F9120 */
FaceStep g_yunaEyeAnimation10[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(9, 3),
};

/* 0x800F912C */
FaceStep g_yunaEyeAnimation11[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F9130 */
FaceStep g_yunaEyeAnimation12[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(12, 3),
};

/* 0x800F913C in DAT/ST4BT.BIN */
FaceAnimation g_yunaEyeAnimations[] = {
    /* 0 */ g_yunaEyeAnimation0,
    /* 1 */ g_yunaEyeAnimation1,
    /* 2 */ g_yunaEyeAnimation2,
    /* 3 */ g_yunaEyeAnimation3,
    /* 4 */ g_yunaEyeAnimation4,
    /* 5 */ g_yunaEyeAnimation5,
    /* 6 */ g_yunaEyeAnimation6,
    /* 7 */ g_yunaEyeAnimation7,
    /* 8 */ g_yunaEyeAnimation8,
    /* 9 */ g_yunaEyeAnimation9,
    /* 10 */ g_yunaEyeAnimation10,
    /* 11 */ g_yunaEyeAnimation11,
    /* 12 */ g_yunaEyeAnimation12,
};

/* 0x801033D0 in DAT/ST1FT.BIN */
FaceStep g_yunaFrontOfBaseEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x801033DC in DAT/ST1FT.BIN */
FaceStep g_yunaFrontOfBaseEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x801033E8 in DAT/ST1F01T.BIN */
FaceAnimation g_yunaFrontOfBaseEyeAnimations[] = {
    /* 0 */ g_yunaFrontOfBaseEyeAnimation0,
    /* 1 */ g_yunaFrontOfBaseEyeAnimation1,
};

/* 0x801033F0 in DAT/ST1FT.BIN */
FaceStep g_yunaFrontOfBaseMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x80103410 in DAT/ST1F01T.BIN */
FaceAnimation g_yunaFrontOfBaseMouthAnimations[] = {
    /* 0 */ g_yunaFrontOfBaseMouthAnimation0,
};

/* 0x800F552C */
FaceStep g_yunaGrampsShipSceneEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5538 */
FaceStep g_yunaGrampsShipSceneEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5544 */
FaceStep g_yunaGrampsShipSceneEyeAnimation2[] = {
    FACE_SHOW(7, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F5550 */
FaceStep g_yunaGrampsShipSceneEyeAnimation3[] = {
    FACE_SHOW(7, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F555C */
FaceStep g_yunaGrampsShipSceneEyeAnimation4[] = {
    FACE_SHOW(7, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F5568 in DAT/ST3AT.BIN */
FaceAnimation g_yunaGrampsShipSceneEyeAnimations[] = {
    /* 0 */ g_yunaGrampsShipSceneEyeAnimation0,
    /* 1 */ g_yunaGrampsShipSceneEyeAnimation1,
    /* 2 */ g_yunaGrampsShipSceneEyeAnimation2,
    /* 3 */ g_yunaGrampsShipSceneEyeAnimation3,
    /* 4 */ g_yunaGrampsShipSceneEyeAnimation4,
};

/* 0x800F557C */
FaceStep g_yunaGrampsShipSceneMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F559C */
FaceStep g_yunaGrampsShipSceneMouthAnimation1[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F55BC */
FaceStep g_yunaGrampsShipSceneMouthAnimation2[] = {
    FACE_SHOW(9, 4), FACE_SHOW(7, 4), FACE_SHOW(8, 4), FACE_SHOW(7, 4),
    FACE_SHOW(9, 4), FACE_SHOW(8, 4), FACE_SHOW(9, 4), FACE_SHOW_LOOP(7, 4),
};

/* 0x800F55DC in DAT/ST3AT.BIN */
FaceAnimation g_yunaGrampsShipSceneMouthAnimations[] = {
    /* 0 */ g_yunaGrampsShipSceneMouthAnimation0,
    /* 1 */ g_yunaGrampsShipSceneMouthAnimation1,
    /* 2 */ g_yunaGrampsShipSceneMouthAnimation2,
};

/* 0x80100ECC */
FaceStep g_yunaMotherZoneEyeAnimation0[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x80100ED8 */
FaceStep g_yunaMotherZoneEyeAnimation1[] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x80100EE4 */
FaceStep g_yunaMotherZoneEyeAnimation2[] = {
    FACE_SHOW(12, 3),
    FACE_SHOW(13, 3),
    FACE_SHOW_STOP(10, 1),
};

/* 0x80100EF0 */
FaceStep g_yunaMotherZoneEyeAnimation3[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(0, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x80100EFC */
FaceStep g_yunaMotherZoneEyeAnimation4[] = {
    FACE_SHOW(15, 3),
    FACE_SHOW(14, 3),
    FACE_SHOW_STOP(13, 1),
};

/* 0x80100F08 */
FaceStep g_yunaMotherZoneEyeAnimation5[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x80100F14 in DAT/ST5CT.BIN */
FaceAnimation g_yunaMotherZoneEyeAnimations[] = {
    /* 0 */ g_yunaMotherZoneEyeAnimation0,
    /* 1 */ g_yunaMotherZoneEyeAnimation1,
    /* 2 */ g_yunaMotherZoneEyeAnimation2,
    /* 3 */ g_yunaMotherZoneEyeAnimation3,
    /* 4 */ g_yunaMotherZoneEyeAnimation4,
    /* 5 */ g_yunaMotherZoneEyeAnimation5,
};

/* 0x800F9170 */
FaceStep g_yunaMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F9174 */
FaceStep g_yunaMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F9194 */
FaceStep g_yunaMouthAnimation2[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F91B4 */
FaceStep g_yunaMouthAnimation3[] = {
    FACE_SHOW(8, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW(6, 3),
    FACE_SHOW(8, 3), FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW_LOOP(6, 3),
};

/* 0x800F91D4 */
FaceStep g_yunaMouthAnimation4[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F91D8 */
FaceStep g_yunaMouthAnimation5[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F91DC */
FaceStep g_yunaMouthAnimation6[] = {
    FACE_SHOW(11, 3), FACE_SHOW(9, 3),  FACE_SHOW(10, 3), FACE_SHOW(9, 3),
    FACE_SHOW(11, 3), FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x800F91FC */
FaceStep g_yunaMouthAnimation7[] = {
    FACE_SHOW(14, 3), FACE_SHOW(12, 3), FACE_SHOW(13, 3), FACE_SHOW(12, 3),
    FACE_SHOW(14, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW_LOOP(12, 3),
};

/* 0x800F921C */
FaceStep g_yunaMouthAnimation8[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F9220 */
FaceStep g_yunaMouthAnimation9[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F9224 in DAT/ST4BT.BIN */
FaceAnimation g_yunaMouthAnimations[] = {
    /* 0 */ g_yunaMouthAnimation0,
    /* 1 */ g_yunaMouthAnimation1,
    /* 2 */ g_yunaMouthAnimation2,
    /* 3 */ g_yunaMouthAnimation3,
    /* 4 */ g_yunaMouthAnimation4,
    /* 5 */ g_yunaMouthAnimation5,
    /* 6 */ g_yunaMouthAnimation6,
    /* 7 */ g_yunaMouthAnimation7,
    /* 8 */ g_yunaMouthAnimation8,
    /* 9 */ g_yunaMouthAnimation9,
};

/* 0x80100F2C */
FaceStep g_yunaMotherZoneMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x80100F4C */
FaceStep g_yunaMotherZoneMouthAnimation1[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x80100F6C */
FaceStep g_yunaMotherZoneMouthAnimation2[] = {
    FACE_SHOW(9, 4), FACE_SHOW(7, 4), FACE_SHOW(8, 4), FACE_SHOW(7, 4),
    FACE_SHOW(9, 4), FACE_SHOW(8, 4), FACE_SHOW(9, 4), FACE_SHOW_LOOP(7, 4),
};

/* 0x80100F8C */
FaceStep g_yunaMotherZoneMouthAnimation3[] = {
    FACE_SHOW(11, 4), FACE_SHOW(7, 4),  FACE_SHOW(10, 4), FACE_SHOW(7, 4),
    FACE_SHOW(11, 4), FACE_SHOW(10, 4), FACE_SHOW(11, 4), FACE_SHOW_LOOP(7, 4),
};

/* 0x80100FAC */
FaceStep g_yunaMotherZoneMouthAnimation4[] = {
    FACE_SHOW(15, 4), FACE_SHOW(0, 4),  FACE_SHOW(14, 4), FACE_SHOW(0, 4),
    FACE_SHOW(15, 4), FACE_SHOW(14, 4), FACE_SHOW(15, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x80100FCC */
FaceStep g_yunaMotherZoneMouthAnimation5[] = {
    FACE_SHOW(13, 4), FACE_SHOW(6, 4),  FACE_SHOW(12, 4), FACE_SHOW(6, 4),
    FACE_SHOW(13, 4), FACE_SHOW(12, 4), FACE_SHOW(13, 4), FACE_SHOW_LOOP(6, 4),
};

/* 0x80100FEC */
FaceAnimation g_yunaMotherZoneMouthAnimations[] = {
    /* 0 */ g_yunaMotherZoneMouthAnimation0,
    /* 1 */ g_yunaMotherZoneMouthAnimation1,
    /* 2 */ g_yunaMotherZoneMouthAnimation2,
    /* 3 */ g_yunaMotherZoneMouthAnimation3,
    /* 4 */ g_yunaMotherZoneMouthAnimation4,
    /* 5 */ g_yunaMotherZoneMouthAnimation5,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_yuna_mother_zone_faces[] = {
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation0, sizeof(g_yunaOpeningPart2EyeAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation1, sizeof(g_yunaOpeningPart2EyeAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation2, sizeof(g_yunaOpeningPart2EyeAnimation2)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation3, sizeof(g_yunaOpeningPart2EyeAnimation3)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation4, sizeof(g_yunaOpeningPart2EyeAnimation4)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimation5, sizeof(g_yunaOpeningPart2EyeAnimation5)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2EyeAnimations, sizeof(g_yunaOpeningPart2EyeAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2MouthAnimation0, sizeof(g_yunaOpeningPart2MouthAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2MouthAnimation1, sizeof(g_yunaOpeningPart2MouthAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2MouthAnimation2, sizeof(g_yunaOpeningPart2MouthAnimation2)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2MouthAnimation3, sizeof(g_yunaOpeningPart2MouthAnimation3)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2MouthAnimations, sizeof(g_yunaOpeningPart2MouthAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation0, sizeof(g_yunaAfterForbiddenIslandEyeAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation1, sizeof(g_yunaAfterForbiddenIslandEyeAnimation1)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation2, sizeof(g_yunaAfterForbiddenIslandEyeAnimation2)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation3, sizeof(g_yunaAfterForbiddenIslandEyeAnimation3)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation4, sizeof(g_yunaAfterForbiddenIslandEyeAnimation4)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation5, sizeof(g_yunaAfterForbiddenIslandEyeAnimation5)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation6, sizeof(g_yunaAfterForbiddenIslandEyeAnimation6)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimation7, sizeof(g_yunaAfterForbiddenIslandEyeAnimation7)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandEyeAnimations, sizeof(g_yunaAfterForbiddenIslandEyeAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation0, sizeof(g_yunaAfterForbiddenIslandMouthAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation1, sizeof(g_yunaAfterForbiddenIslandMouthAnimation1)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation2, sizeof(g_yunaAfterForbiddenIslandMouthAnimation2)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation3, sizeof(g_yunaAfterForbiddenIslandMouthAnimation3)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation4, sizeof(g_yunaAfterForbiddenIslandMouthAnimation4)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation5, sizeof(g_yunaAfterForbiddenIslandMouthAnimation5)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation6, sizeof(g_yunaAfterForbiddenIslandMouthAnimation6)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimation7, sizeof(g_yunaAfterForbiddenIslandMouthAnimation7)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandMouthAnimations, sizeof(g_yunaAfterForbiddenIslandMouthAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation0, sizeof(g_yunaFrontOfBaseEyeAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation1, sizeof(g_yunaFrontOfBaseEyeAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimations, sizeof(g_yunaFrontOfBaseEyeAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseMouthAnimation0, sizeof(g_yunaFrontOfBaseMouthAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseMouthAnimations, sizeof(g_yunaFrontOfBaseMouthAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation0, sizeof(g_yunaFrontOfBaseEyeAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation1, sizeof(g_yunaFrontOfBaseEyeAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseEyeAnimations, sizeof(g_yunaFrontOfBaseEyeAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseMouthAnimation0, sizeof(g_yunaFrontOfBaseMouthAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseMouthAnimations, sizeof(g_yunaFrontOfBaseMouthAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation0, sizeof(g_yunaFrontOfBaseEyeAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseEyeAnimation1, sizeof(g_yunaFrontOfBaseEyeAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseEyeAnimations, sizeof(g_yunaFrontOfBaseEyeAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseMouthAnimation0, sizeof(g_yunaFrontOfBaseMouthAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseMouthAnimations, sizeof(g_yunaFrontOfBaseMouthAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimation0, sizeof(g_yunaGrampsShipSceneEyeAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimation1, sizeof(g_yunaGrampsShipSceneEyeAnimation1)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimation2, sizeof(g_yunaGrampsShipSceneEyeAnimation2)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimation3, sizeof(g_yunaGrampsShipSceneEyeAnimation3)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimation4, sizeof(g_yunaGrampsShipSceneEyeAnimation4)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneEyeAnimations, sizeof(g_yunaGrampsShipSceneEyeAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneMouthAnimation0, sizeof(g_yunaGrampsShipSceneMouthAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneMouthAnimation1, sizeof(g_yunaGrampsShipSceneMouthAnimation1)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneMouthAnimation2, sizeof(g_yunaGrampsShipSceneMouthAnimation2)},
    {"DAT/ST3AT.BIN", (void *)&g_yunaGrampsShipSceneMouthAnimations, sizeof(g_yunaGrampsShipSceneMouthAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation0, sizeof(g_yunaEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation1, sizeof(g_yunaEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation10, sizeof(g_yunaEyeAnimation10)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation11, sizeof(g_yunaEyeAnimation11)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation12, sizeof(g_yunaEyeAnimation12)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation2, sizeof(g_yunaEyeAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation3, sizeof(g_yunaEyeAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation4, sizeof(g_yunaEyeAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation5, sizeof(g_yunaEyeAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation6, sizeof(g_yunaEyeAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation7, sizeof(g_yunaEyeAnimation7)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation8, sizeof(g_yunaEyeAnimation8)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimation9, sizeof(g_yunaEyeAnimation9)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaEyeAnimations, sizeof(g_yunaEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation0, sizeof(g_yunaMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation1, sizeof(g_yunaMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation2, sizeof(g_yunaMouthAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation3, sizeof(g_yunaMouthAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation4, sizeof(g_yunaMouthAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation5, sizeof(g_yunaMouthAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation6, sizeof(g_yunaMouthAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation7, sizeof(g_yunaMouthAnimation7)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation8, sizeof(g_yunaMouthAnimation8)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimation9, sizeof(g_yunaMouthAnimation9)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaMouthAnimations, sizeof(g_yunaMouthAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleEyeAnimation0, sizeof(g_yunaAfterGeetzBattleEyeAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleEyeAnimation1, sizeof(g_yunaAfterGeetzBattleEyeAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleEyeAnimations, sizeof(g_yunaAfterGeetzBattleEyeAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleMouthAnimation0, sizeof(g_yunaAfterGeetzBattleMouthAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleMouthAnimation1, sizeof(g_yunaAfterGeetzBattleMouthAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleMouthAnimations, sizeof(g_yunaAfterGeetzBattleMouthAnimations)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation0, sizeof(g_yunaMotherZoneEyeAnimation0)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation1, sizeof(g_yunaMotherZoneEyeAnimation1)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation2, sizeof(g_yunaMotherZoneEyeAnimation2)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation3, sizeof(g_yunaMotherZoneEyeAnimation3)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation4, sizeof(g_yunaMotherZoneEyeAnimation4)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimation5, sizeof(g_yunaMotherZoneEyeAnimation5)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneEyeAnimations, sizeof(g_yunaMotherZoneEyeAnimations)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation0, sizeof(g_yunaMotherZoneMouthAnimation0)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation1, sizeof(g_yunaMotherZoneMouthAnimation1)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation2, sizeof(g_yunaMotherZoneMouthAnimation2)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation3, sizeof(g_yunaMotherZoneMouthAnimation3)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation4, sizeof(g_yunaMotherZoneMouthAnimation4)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimation5, sizeof(g_yunaMotherZoneMouthAnimation5)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneMouthAnimations, sizeof(g_yunaMotherZoneMouthAnimations)},
    {0},
};
