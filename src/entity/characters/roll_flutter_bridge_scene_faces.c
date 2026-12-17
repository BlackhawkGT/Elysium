#include "face_animation.h"
#include "roll_bridge_scenes.h"

/* 0x800ED948 */
FaceStep g_rollFlutterQuestionsEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800ED94C */
FaceStep g_rollFlutterQuestionsEyeAnimation1[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800ED950 */
FaceStep g_rollFlutterQuestionsEyeAnimation2[1] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800ED954 */
FaceStep g_rollFlutterQuestionsEyeAnimation3[3] = {
    FACE_SHOW(2, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800ED960 */
FaceStep g_rollFlutterQuestionsEyeAnimation4[1] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800ED964 */
FaceStep g_rollFlutterQuestionsEyeAnimation5[4] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(4, 1),
};

/* 0x800ED974 */
FaceStep g_rollFlutterQuestionsEyeAnimation6[1] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800ED978 */
FaceStep g_rollFlutterQuestionsEyeAnimation7[4] = {
    FACE_SHOW(8, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800ED988 */
FaceStep g_rollFlutterQuestionsEyeAnimation8[1] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800ED98C */
FaceStep g_rollFlutterQuestionsEyeAnimation9[4] = {
    FACE_SHOW(9, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(10, 1),
};

/* 0x800ED99C */
FaceStep g_rollFlutterQuestionsEyeAnimation10[1] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800ED9A0 */
FaceStep g_rollFlutterQuestionsEyeAnimation11[4] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(14, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800ED9B0 */
FaceStep g_rollFlutterQuestionsEyeAnimation12[4] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800ED9C0 */
FaceStep g_rollFlutterQuestionsEyeAnimation13[1] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800ED9C4 */
FaceStep g_rollFlutterQuestionsEyeAnimation14[1] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800ED9C8 */
FaceStep g_rollFlutterQuestionsEyeAnimation15[4] = {
    FACE_SHOW(5, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800ED9D8 */
FaceStep g_rollFlutterQuestionsEyeAnimation16[3] = {
    FACE_SHOW(2, 2),
    FACE_SHOW(7, 2),
    FACE_SHOW_STOP(1, 1),
};

/* 0x800ED9E4 */
FaceAnimation g_rollFlutterQuestionsEyeAnimations[17] = {
    /* 0 */ g_rollFlutterQuestionsEyeAnimation0,
    /* 1 */ g_rollFlutterQuestionsEyeAnimation1,
    /* 2 */ g_rollFlutterQuestionsEyeAnimation2,
    /* 3 */ g_rollFlutterQuestionsEyeAnimation3,
    /* 4 */ g_rollFlutterQuestionsEyeAnimation4,
    /* 5 */ g_rollFlutterQuestionsEyeAnimation5,
    /* 6 */ g_rollFlutterQuestionsEyeAnimation6,
    /* 7 */ g_rollFlutterQuestionsEyeAnimation7,
    /* 8 */ g_rollFlutterQuestionsEyeAnimation8,
    /* 9 */ g_rollFlutterQuestionsEyeAnimation9,
    /* 10 */ g_rollFlutterQuestionsEyeAnimation10,
    /* 11 */ g_rollFlutterQuestionsEyeAnimation11,
    /* 12 */ g_rollFlutterQuestionsEyeAnimation12,
    /* 13 */ g_rollFlutterQuestionsEyeAnimation13,
    /* 14 */ g_rollFlutterQuestionsEyeAnimation14,
    /* 15 */ g_rollFlutterQuestionsEyeAnimation15,
    /* 16 */ g_rollFlutterQuestionsEyeAnimation16,
};

/* 0x800EDA28 */
FaceStep g_rollFlutterQuestionsMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EDA2C */
FaceStep g_rollFlutterQuestionsMouthAnimation1[8] = {
    FACE_SHOW(0, 4), FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4),
    FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4), FACE_SHOW_LOOP(2, 4),
};

/* 0x800EDA4C */
FaceStep g_rollFlutterQuestionsMouthAnimation2[1] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800EDA50 */
FaceStep g_rollFlutterQuestionsMouthAnimation3[8] = {
    FACE_SHOW(3, 4), FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4),
    FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4), FACE_SHOW_LOOP(5, 4),
};

/* 0x800EDA70 */
FaceStep g_rollFlutterQuestionsMouthAnimation4[1] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800EDA74 */
FaceStep g_rollFlutterQuestionsMouthAnimation5[8] = {
    FACE_SHOW(6, 4), FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4),
    FACE_SHOW(6, 4), FACE_SHOW(4, 4), FACE_SHOW(6, 4), FACE_SHOW_LOOP(5, 4),
};

/* 0x800EDA94 */
FaceStep g_rollFlutterQuestionsMouthAnimation6[8] = {
    FACE_SHOW(7, 4), FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4),
    FACE_SHOW(7, 4), FACE_SHOW(1, 4), FACE_SHOW(7, 4), FACE_SHOW_LOOP(2, 4),
};

/* 0x800EDAB4 */
FaceStep g_rollFlutterQuestionsMouthAnimation7[8] = {
    FACE_SHOW(8, 4), FACE_SHOW(10, 4), FACE_SHOW(9, 4), FACE_SHOW(10, 4),
    FACE_SHOW(8, 4), FACE_SHOW(9, 4),  FACE_SHOW(8, 4), FACE_SHOW_LOOP(10, 4),
};

/* 0x800EDAD4 */
FaceStep g_rollFlutterQuestionsMouthAnimation8[1] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800EDAD8 */
FaceStep g_rollFlutterQuestionsMouthAnimation9[8] = {
    FACE_SHOW(11, 4), FACE_SHOW(2, 4), FACE_SHOW(1, 4),  FACE_SHOW(2, 4),
    FACE_SHOW(0, 4),  FACE_SHOW(1, 4), FACE_SHOW(11, 4), FACE_SHOW_LOOP(2, 4),
};

/* 0x800EDAF8 */
FaceStep g_rollFlutterQuestionsMouthAnimation10[1] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800EDAFC */
FaceStep g_rollFlutterQuestionsMouthAnimation11[4] = {
    FACE_SHOW(12, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(0, 2),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800EDB0C */
FaceStep g_rollFlutterQuestionsMouthAnimation12[8] = {
    FACE_SHOW(13, 3), FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3),
    FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3), FACE_SHOW_LOOP(15, 3),
};

/* 0x800EDB2C */
FaceStep g_rollFlutterQuestionsMouthAnimation13[1] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800EDB30 */
FaceAnimation g_rollFlutterQuestionsMouthAnimations[14] = {
    /* 0 */ g_rollFlutterQuestionsMouthAnimation0,
    /* 1 */ g_rollFlutterQuestionsMouthAnimation1,
    /* 2 */ g_rollFlutterQuestionsMouthAnimation2,
    /* 3 */ g_rollFlutterQuestionsMouthAnimation3,
    /* 4 */ g_rollFlutterQuestionsMouthAnimation4,
    /* 5 */ g_rollFlutterQuestionsMouthAnimation5,
    /* 6 */ g_rollFlutterQuestionsMouthAnimation6,
    /* 7 */ g_rollFlutterQuestionsMouthAnimation7,
    /* 8 */ g_rollFlutterQuestionsMouthAnimation8,
    /* 9 */ g_rollFlutterQuestionsMouthAnimation9,
    /* 10 */ g_rollFlutterQuestionsMouthAnimation10,
    /* 11 */ g_rollFlutterQuestionsMouthAnimation11,
    /* 12 */ g_rollFlutterQuestionsMouthAnimation12,
    /* 13 */ g_rollFlutterQuestionsMouthAnimation13,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_flutter_bridge_scene_faces[] = {
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation0, sizeof(g_rollFlutterQuestionsEyeAnimation0)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation1, sizeof(g_rollFlutterQuestionsEyeAnimation1)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation10, sizeof(g_rollFlutterQuestionsEyeAnimation10)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation11, sizeof(g_rollFlutterQuestionsEyeAnimation11)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation12, sizeof(g_rollFlutterQuestionsEyeAnimation12)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation13, sizeof(g_rollFlutterQuestionsEyeAnimation13)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation14, sizeof(g_rollFlutterQuestionsEyeAnimation14)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation15, sizeof(g_rollFlutterQuestionsEyeAnimation15)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation16, sizeof(g_rollFlutterQuestionsEyeAnimation16)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation2, sizeof(g_rollFlutterQuestionsEyeAnimation2)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation3, sizeof(g_rollFlutterQuestionsEyeAnimation3)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation4, sizeof(g_rollFlutterQuestionsEyeAnimation4)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation5, sizeof(g_rollFlutterQuestionsEyeAnimation5)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation6, sizeof(g_rollFlutterQuestionsEyeAnimation6)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation7, sizeof(g_rollFlutterQuestionsEyeAnimation7)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation8, sizeof(g_rollFlutterQuestionsEyeAnimation8)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation9, sizeof(g_rollFlutterQuestionsEyeAnimation9)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimations, sizeof(g_rollFlutterQuestionsEyeAnimations)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation0, sizeof(g_rollFlutterQuestionsMouthAnimation0)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation1, sizeof(g_rollFlutterQuestionsMouthAnimation1)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation10, sizeof(g_rollFlutterQuestionsMouthAnimation10)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation11, sizeof(g_rollFlutterQuestionsMouthAnimation11)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation12, sizeof(g_rollFlutterQuestionsMouthAnimation12)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation13, sizeof(g_rollFlutterQuestionsMouthAnimation13)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation2, sizeof(g_rollFlutterQuestionsMouthAnimation2)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation3, sizeof(g_rollFlutterQuestionsMouthAnimation3)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation4, sizeof(g_rollFlutterQuestionsMouthAnimation4)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation5, sizeof(g_rollFlutterQuestionsMouthAnimation5)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation6, sizeof(g_rollFlutterQuestionsMouthAnimation6)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation7, sizeof(g_rollFlutterQuestionsMouthAnimation7)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation8, sizeof(g_rollFlutterQuestionsMouthAnimation8)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation9, sizeof(g_rollFlutterQuestionsMouthAnimation9)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimations, sizeof(g_rollFlutterQuestionsMouthAnimations)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation0, sizeof(g_rollFlutterQuestionsEyeAnimation0)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation1, sizeof(g_rollFlutterQuestionsEyeAnimation1)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation10, sizeof(g_rollFlutterQuestionsEyeAnimation10)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation11, sizeof(g_rollFlutterQuestionsEyeAnimation11)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation12, sizeof(g_rollFlutterQuestionsEyeAnimation12)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation13, sizeof(g_rollFlutterQuestionsEyeAnimation13)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation14, sizeof(g_rollFlutterQuestionsEyeAnimation14)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation15, sizeof(g_rollFlutterQuestionsEyeAnimation15)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation16, sizeof(g_rollFlutterQuestionsEyeAnimation16)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation2, sizeof(g_rollFlutterQuestionsEyeAnimation2)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation3, sizeof(g_rollFlutterQuestionsEyeAnimation3)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation4, sizeof(g_rollFlutterQuestionsEyeAnimation4)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation5, sizeof(g_rollFlutterQuestionsEyeAnimation5)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation6, sizeof(g_rollFlutterQuestionsEyeAnimation6)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation7, sizeof(g_rollFlutterQuestionsEyeAnimation7)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation8, sizeof(g_rollFlutterQuestionsEyeAnimation8)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimation9, sizeof(g_rollFlutterQuestionsEyeAnimation9)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsEyeAnimations, sizeof(g_rollFlutterQuestionsEyeAnimations)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation0, sizeof(g_rollFlutterQuestionsMouthAnimation0)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation1, sizeof(g_rollFlutterQuestionsMouthAnimation1)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation10, sizeof(g_rollFlutterQuestionsMouthAnimation10)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation11, sizeof(g_rollFlutterQuestionsMouthAnimation11)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation12, sizeof(g_rollFlutterQuestionsMouthAnimation12)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation13, sizeof(g_rollFlutterQuestionsMouthAnimation13)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation2, sizeof(g_rollFlutterQuestionsMouthAnimation2)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation3, sizeof(g_rollFlutterQuestionsMouthAnimation3)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation4, sizeof(g_rollFlutterQuestionsMouthAnimation4)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation5, sizeof(g_rollFlutterQuestionsMouthAnimation5)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation6, sizeof(g_rollFlutterQuestionsMouthAnimation6)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation7, sizeof(g_rollFlutterQuestionsMouthAnimation7)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation8, sizeof(g_rollFlutterQuestionsMouthAnimation8)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimation9, sizeof(g_rollFlutterQuestionsMouthAnimation9)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterQuestionsMouthAnimations, sizeof(g_rollFlutterQuestionsMouthAnimations)},
    {0},
};
