#include "collision_shape.h"
#include "face_animation.h"
#include "state_tables.h"

/* 0x800F0F24 */
FaceStep g_bluecherOpeningPart1EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F0F28 */
FaceStep g_bluecherOpeningPart1EyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F0F34 */
FaceStep g_bluecherOpeningPart1EyeAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F0F38 */
FaceStep g_bluecherOpeningPart1EyeAnimation3[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F0F44 */
FaceStep g_bluecherOpeningPart1EyeAnimation4[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F0F50 */
FaceStep g_bluecherOpeningPart1EyeAnimation5[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F0F5C */
FaceStep g_bluecherOpeningPart1EyeAnimation6[] = {
    FACE_SHOW(0, 10),
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F0F64 */
FaceStep g_bluecherOpeningPart1EyeAnimation7[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F0F68 */
FaceStep g_bluecherOpeningPart1EyeAnimation8[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F0F6C */
FaceStep g_bluecherOpeningPart1EyeAnimation9[] = {
    FACE_SHOW(11, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F0F78 */
FaceStep g_bluecherOpeningPart1EyeAnimation10[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F0F7C */
FaceStep g_bluecherOpeningPart1EyeAnimation11[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F0F88 */
FaceStep g_bluecherOpeningPart1EyeAnimation12[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F0F94 */
FaceStep g_bluecherOpeningPart1EyeAnimation13[] = {
    FACE_SHOW(12, 2),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F0F9C */
FaceStep g_bluecherOpeningPart1EyeAnimation14[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F0FA8 */
FaceStep g_bluecherOpeningPart1EyeAnimation15[] = {
    FACE_SHOW(8, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F0FB8 */
FaceStep g_bluecherOpeningPart1EyeAnimation16[] = {
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F0FC0 */
FaceAnimation g_bluecherOpeningPart1EyeAnimations[] = {
    /* 0 */ g_bluecherOpeningPart1EyeAnimation0,
    /* 1 */ g_bluecherOpeningPart1EyeAnimation1,
    /* 2 */ g_bluecherOpeningPart1EyeAnimation2,
    /* 3 */ g_bluecherOpeningPart1EyeAnimation3,
    /* 4 */ g_bluecherOpeningPart1EyeAnimation4,
    /* 5 */ g_bluecherOpeningPart1EyeAnimation5,
    /* 6 */ g_bluecherOpeningPart1EyeAnimation6,
    /* 7 */ g_bluecherOpeningPart1EyeAnimation7,
    /* 8 */ g_bluecherOpeningPart1EyeAnimation8,
    /* 9 */ g_bluecherOpeningPart1EyeAnimation9,
    /* 10 */ g_bluecherOpeningPart1EyeAnimation10,
    /* 11 */ g_bluecherOpeningPart1EyeAnimation11,
    /* 12 */ g_bluecherOpeningPart1EyeAnimation12,
    /* 13 */ g_bluecherOpeningPart1EyeAnimation13,
    /* 14 */ g_bluecherOpeningPart1EyeAnimation14,
    /* 15 */ g_bluecherOpeningPart1EyeAnimation15,
    /* 16 */ g_bluecherOpeningPart1EyeAnimation16,
};

/* 0x800F1F64 */
FaceStep g_bluecherEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1F68 */
FaceStep g_bluecherEndingEyeAnimation1[] = {
    FACE_SHOW(8, 2),
    FACE_SHOW(9, 2),
    FACE_SHOW(10, 2),
    FACE_SHOW_STOP(8, 2),
};

/* 0x800F1F78 in DAT/ST54T.BIN */
FaceAnimation g_bluecherEndingEyeAnimations[] = {
    /* 0 */ g_bluecherEndingEyeAnimation0,
    /* 1 */ g_bluecherEndingEyeAnimation1,
};

/* 0x800F1F80 */
FaceStep g_bluecherEndingMouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1F84 */
FaceStep g_bluecherEndingMouthAnimation1[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F1FA4 in DAT/ST54T.BIN */
FaceAnimation g_bluecherEndingMouthAnimations[] = {
    /* 0 */ g_bluecherEndingMouthAnimation0,
    /* 1 */ g_bluecherEndingMouthAnimation1,
};

/* 0x800F1D9C */
FaceStep g_bluecherInitWithDualMotionEyeAnimation0[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1DA8 */
FaceStep g_bluecherInitWithDualMotionEyeAnimation1[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F1DB4 in DAT/ST52T.BIN */
FaceAnimation g_bluecherInitWithDualMotionEyeAnimations[] = {
    /* 0 */ g_bluecherInitWithDualMotionEyeAnimation0,
    /* 1 */ g_bluecherInitWithDualMotionEyeAnimation1,
};

/* 0x800F1DBC */
FaceStep g_bluecherInitWithDualMotionMouthAnimation0[] = {
    FACE_SHOW(10, 4), FACE_SHOW(8, 4), FACE_SHOW(9, 4),  FACE_SHOW(8, 4),
    FACE_SHOW(10, 4), FACE_SHOW(9, 4), FACE_SHOW(10, 4), FACE_SHOW_LOOP(8, 4),
};

/* 0x800F1DDC in DAT/ST52T.BIN */
FaceAnimation g_bluecherInitWithDualMotionMouthAnimations[] = {
    /* 0 */ g_bluecherInitWithDualMotionMouthAnimation0,
};

/* 0x800F8F58 */
FaceStep g_bluecherSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F8F5C */
FaceStep g_bluecherSulphurBottomEyeAnimation1[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 3),
};

/* 0x800F8F68 */
FaceStep g_bluecherSulphurBottomEyeAnimation2[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(11, 3),
};

/* 0x800F8F74 */
FaceStep g_bluecherSulphurBottomEyeAnimation3[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(12, 3),
};

/* 0x800F8F80 */
FaceStep g_bluecherSulphurBottomEyeAnimation4[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(13, 3),
};

/* 0x800F8F8C */
FaceStep g_bluecherSulphurBottomEyeAnimation5[] = {
    FACE_SHOW_STOP(14, 1),
};

/* 0x800F8F90 */
FaceStep g_bluecherSulphurBottomEyeAnimation6[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F8F94 in DAT/ST4BT.BIN */
FaceAnimation g_bluecherSulphurBottomEyeAnimations[] = {
    /* 0 */ g_bluecherSulphurBottomEyeAnimation0,
    /* 1 */ g_bluecherSulphurBottomEyeAnimation1,
    /* 2 */ g_bluecherSulphurBottomEyeAnimation2,
    /* 3 */ g_bluecherSulphurBottomEyeAnimation3,
    /* 4 */ g_bluecherSulphurBottomEyeAnimation4,
    /* 5 */ g_bluecherSulphurBottomEyeAnimation5,
    /* 6 */ g_bluecherSulphurBottomEyeAnimation6,
};

/* 0x800F8FB0 */
FaceStep g_bluecherSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F8FB4 */
FaceStep g_bluecherSulphurBottomMouthAnimation1[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F8FD4 */
FaceStep g_bluecherSulphurBottomMouthAnimation2[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F8FD8 */
FaceStep g_bluecherSulphurBottomMouthAnimation3[] = {
    FACE_SHOW(12, 3), FACE_SHOW(8, 3),  FACE_SHOW(11, 3), FACE_SHOW(8, 3),
    FACE_SHOW(12, 3), FACE_SHOW(11, 3), FACE_SHOW(12, 3), FACE_SHOW_LOOP(11, 3),
};

/* 0x800F8FF8 */
FaceStep g_bluecherSulphurBottomMouthAnimation4[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F8FFC */
FaceStep g_bluecherSulphurBottomMouthAnimation5[] = {
    FACE_SHOW(15, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(13, 3),
};

/* 0x800F901C */
FaceStep g_bluecherSulphurBottomMouthAnimation6[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F9020 in DAT/ST4BT.BIN */
FaceAnimation g_bluecherSulphurBottomMouthAnimations[] = {
    /* 0 */ g_bluecherSulphurBottomMouthAnimation0,
    /* 1 */ g_bluecherSulphurBottomMouthAnimation1,
    /* 2 */ g_bluecherSulphurBottomMouthAnimation2,
    /* 3 */ g_bluecherSulphurBottomMouthAnimation3,
    /* 4 */ g_bluecherSulphurBottomMouthAnimation4,
    /* 5 */ g_bluecherSulphurBottomMouthAnimation5,
    /* 6 */ g_bluecherSulphurBottomMouthAnimation6,
};

/* 0x800F1004 */
FaceStep g_bluecherOpeningPart1MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1008 */
FaceStep g_bluecherOpeningPart1MouthAnimation1[] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1028 */
FaceStep g_bluecherOpeningPart1MouthAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F102C */
FaceStep g_bluecherOpeningPart1MouthAnimation3[] = {
    FACE_SHOW(4, 3), FACE_SHOW(3, 3), FACE_SHOW(5, 3), FACE_SHOW(3, 3),
    FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F104C */
FaceStep g_bluecherOpeningPart1MouthAnimation4[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F1050 */
FaceStep g_bluecherOpeningPart1MouthAnimation5[] = {
    FACE_SHOW(8, 3), FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3),
    FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3), FACE_SHOW_LOOP(10, 3),
};

/* 0x800F1070 */
FaceStep g_bluecherOpeningPart1MouthAnimation6[] = {
    FACE_SHOW(1, 2), FACE_SHOW(0, 2), FACE_SHOW(2, 2), FACE_SHOW(0, 2),
    FACE_SHOW(1, 2), FACE_SHOW(2, 2), FACE_SHOW(1, 2), FACE_SHOW_LOOP(0, 2),
};

/* 0x800F1090 */
FaceAnimation g_bluecherOpeningPart1MouthAnimations[] = {
    /* 0 */ g_bluecherOpeningPart1MouthAnimation0,
    /* 1 */ g_bluecherOpeningPart1MouthAnimation1,
    /* 2 */ g_bluecherOpeningPart1MouthAnimation2,
    /* 3 */ g_bluecherOpeningPart1MouthAnimation3,
    /* 4 */ g_bluecherOpeningPart1MouthAnimation4,
    /* 5 */ g_bluecherOpeningPart1MouthAnimation5,
    /* 6 */ g_bluecherOpeningPart1MouthAnimation6,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_bluecher_faces[] = {
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation0, sizeof(g_bluecherOpeningPart1EyeAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation1, sizeof(g_bluecherOpeningPart1EyeAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation10, sizeof(g_bluecherOpeningPart1EyeAnimation10)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation11, sizeof(g_bluecherOpeningPart1EyeAnimation11)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation12, sizeof(g_bluecherOpeningPart1EyeAnimation12)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation13, sizeof(g_bluecherOpeningPart1EyeAnimation13)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation14, sizeof(g_bluecherOpeningPart1EyeAnimation14)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation15, sizeof(g_bluecherOpeningPart1EyeAnimation15)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation16, sizeof(g_bluecherOpeningPart1EyeAnimation16)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation2, sizeof(g_bluecherOpeningPart1EyeAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation3, sizeof(g_bluecherOpeningPart1EyeAnimation3)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation4, sizeof(g_bluecherOpeningPart1EyeAnimation4)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation5, sizeof(g_bluecherOpeningPart1EyeAnimation5)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation6, sizeof(g_bluecherOpeningPart1EyeAnimation6)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation7, sizeof(g_bluecherOpeningPart1EyeAnimation7)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation8, sizeof(g_bluecherOpeningPart1EyeAnimation8)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimation9, sizeof(g_bluecherOpeningPart1EyeAnimation9)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1EyeAnimations, sizeof(g_bluecherOpeningPart1EyeAnimations)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation0, sizeof(g_bluecherOpeningPart1MouthAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation1, sizeof(g_bluecherOpeningPart1MouthAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation2, sizeof(g_bluecherOpeningPart1MouthAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation3, sizeof(g_bluecherOpeningPart1MouthAnimation3)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation4, sizeof(g_bluecherOpeningPart1MouthAnimation4)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation5, sizeof(g_bluecherOpeningPart1MouthAnimation5)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimation6, sizeof(g_bluecherOpeningPart1MouthAnimation6)},
    {"DAT/ST02T.BIN", (void *)&g_bluecherOpeningPart1MouthAnimations, sizeof(g_bluecherOpeningPart1MouthAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation0, sizeof(g_bluecherSulphurBottomEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation1, sizeof(g_bluecherSulphurBottomEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation2, sizeof(g_bluecherSulphurBottomEyeAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation3, sizeof(g_bluecherSulphurBottomEyeAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation4, sizeof(g_bluecherSulphurBottomEyeAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation5, sizeof(g_bluecherSulphurBottomEyeAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimation6, sizeof(g_bluecherSulphurBottomEyeAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomEyeAnimations, sizeof(g_bluecherSulphurBottomEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation0, sizeof(g_bluecherSulphurBottomMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation1, sizeof(g_bluecherSulphurBottomMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation2, sizeof(g_bluecherSulphurBottomMouthAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation3, sizeof(g_bluecherSulphurBottomMouthAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation4, sizeof(g_bluecherSulphurBottomMouthAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation5, sizeof(g_bluecherSulphurBottomMouthAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimation6, sizeof(g_bluecherSulphurBottomMouthAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_bluecherSulphurBottomMouthAnimations, sizeof(g_bluecherSulphurBottomMouthAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherInitWithDualMotionEyeAnimation0, sizeof(g_bluecherInitWithDualMotionEyeAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherInitWithDualMotionEyeAnimation1, sizeof(g_bluecherInitWithDualMotionEyeAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherInitWithDualMotionEyeAnimations, sizeof(g_bluecherInitWithDualMotionEyeAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherInitWithDualMotionMouthAnimation0, sizeof(g_bluecherInitWithDualMotionMouthAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_bluecherInitWithDualMotionMouthAnimations, sizeof(g_bluecherInitWithDualMotionMouthAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingEyeAnimation0, sizeof(g_bluecherEndingEyeAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingEyeAnimation1, sizeof(g_bluecherEndingEyeAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingEyeAnimations, sizeof(g_bluecherEndingEyeAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingMouthAnimation0, sizeof(g_bluecherEndingMouthAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingMouthAnimation1, sizeof(g_bluecherEndingMouthAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_bluecherEndingMouthAnimations, sizeof(g_bluecherEndingMouthAnimations)},
    {0},
};
