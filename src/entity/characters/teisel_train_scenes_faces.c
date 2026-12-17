#include "face_animation.h"

/* 0x800EEA60 in DAT/ST53T.BIN */
extern FaceStep g_teiselTrainScenesEyeAnimation0[];

/* 0x800EEA70 in DAT/ST5302T.BIN */
extern FaceAnimation g_teiselTrainScenesEyeAnimations[];

/* 0x800EEA74 in DAT/ST53T.BIN */
extern FaceStep g_teiselTrainScenesMouthAnimation0[];

/* 0x800EEA94 in DAT/ST53T.BIN */
extern FaceStep g_teiselTrainScenesMouthAnimation1[];

/* 0x800EEAB4 in DAT/ST53T.BIN */
extern FaceStep g_teiselTrainScenesMouthAnimation2[];

/* 0x800EEAD4 in DAT/ST53T.BIN */
extern FaceStep g_teiselTrainScenesMouthAnimation3[];

/* 0x800EEAF4 in DAT/ST5302T.BIN */
extern FaceAnimation g_teiselTrainScenesMouthAnimations[];

/* 0x800EEB3C in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant1EyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EEB4C in DAT/ST5302T.BIN */
FaceAnimation g_teiselTrainScenesVariant1EyeAnimations[] = {
    /* 0 */ g_teiselTrainScenesVariant1EyeAnimation0,
};

/* 0x800EEB50 in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant1MouthAnimation0[] = {
    FACE_SHOW(19, 3), FACE_SHOW(0, 3),  FACE_SHOW(18, 3), FACE_SHOW(0, 3),
    FACE_SHOW(19, 3), FACE_SHOW(18, 3), FACE_SHOW(19, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EEB70 in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant1MouthAnimation1[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_LOOP(8, 3),
};

/* 0x800EEB80 in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant1MouthAnimation2[] = {
    FACE_SHOW(9, 3), FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW(7, 3),
    FACE_SHOW(9, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3), FACE_SHOW_LOOP(7, 3),
};

/* 0x800EEBA0 in DAT/ST5302T.BIN */
FaceAnimation g_teiselTrainScenesVariant1MouthAnimations[] = {
    /* 0 */ g_teiselTrainScenesVariant1MouthAnimation0,
    /* 1 */ g_teiselTrainScenesVariant1MouthAnimation1,
    /* 2 */ g_teiselTrainScenesVariant1MouthAnimation2,
};

/* 0x800EEBCC in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant2EyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EEBDC in DAT/ST5302T.BIN */
FaceAnimation g_teiselTrainScenesVariant2EyeAnimations[] = {
    /* 0 */ g_teiselTrainScenesVariant2EyeAnimation0,
};

/* 0x800EEBE0 in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant2MouthAnimation0[] = {
    FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW(12, 3),      FACE_SHOW(11, 3),
    FACE_SHOW(12, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(10, 3),
};

/* 0x800EEBFC in DAT/ST53T.BIN */
FaceStep g_teiselTrainScenesVariant2MouthAnimation1[] = {
    FACE_SHOW(12, 3), FACE_SHOW(6, 3),  FACE_SHOW(18, 3), FACE_SHOW(6, 3),
    FACE_SHOW(19, 3), FACE_SHOW(18, 3), FACE_SHOW(19, 3), FACE_SHOW_LOOP(6, 3),
};

/* 0x800EEC1C in DAT/ST5302T.BIN */
FaceAnimation g_teiselTrainScenesVariant2MouthAnimations[] = {
    /* 0 */ g_teiselTrainScenesVariant2MouthAnimation0,
    /* 1 */ g_teiselTrainScenesVariant2MouthAnimation1,
};

/* 0x800F20BC */
FaceStep g_teiselEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F20C0 in DAT/ST54T.BIN */
FaceAnimation g_teiselEndingEyeAnimations[] = {
    /* 0 */ g_teiselEndingEyeAnimation0,
};

/* 0x800F20C4 */
FaceStep g_teiselEndingMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F20C8 */
FaceStep g_teiselEndingMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F20E8 */
FaceStep g_teiselEndingMouthAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F20EC in DAT/ST54T.BIN */
FaceAnimation g_teiselEndingMouthAnimations[] = {
    /* 0 */ g_teiselEndingMouthAnimation0,
    /* 1 */ g_teiselEndingMouthAnimation1,
    /* 2 */ g_teiselEndingMouthAnimation2,
};

/* 0x80100BBC in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80100BC0 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation1[] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x80100BC4 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation2[] = {
    FACE_SHOW_STOP(2, 3),
};

/* 0x80100BC8 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation3[] = {
    FACE_SHOW_STOP(3, 3),
};

/* 0x80100BCC in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation4[] = {
    FACE_SHOW_STOP(4, 3),
};

/* 0x80100BD0 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaEyeAnimation5[] = {
    FACE_SHOW(4, 1), FACE_SHOW(5, 1), FACE_SHOW(6, 1),      FACE_SHOW(7, 2),
    FACE_SHOW(8, 1), FACE_SHOW(9, 1), FACE_SHOW_STOP(4, 1),
};

/* 0x80100C78 in DAT/ST3C01T.BIN */
FaceAnimation g_teiselKimotomaEyeAnimations[] = {
    /* 0 */ g_teiselKimotomaEyeAnimation0,
    /* 1 */ g_teiselKimotomaEyeAnimation1,
    /* 2 */ g_teiselKimotomaEyeAnimation2,
    /* 3 */ g_teiselKimotomaEyeAnimation3,
    /* 4 */ g_teiselKimotomaEyeAnimation4,
    /* 5 */ g_teiselKimotomaEyeAnimation5,
};

/* 0x80100BEC in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80100BF0 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x80100C10 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation2[] = {
    FACE_SHOW_STOP(3, 3),
};

/* 0x80100C14 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation3[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x80100C34 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation4[] = {
    FACE_SHOW_STOP(6, 3),
};

/* 0x80100C38 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation5[] = {
    FACE_SHOW(8, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW(6, 3),
    FACE_SHOW(8, 3), FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW_LOOP(6, 3),
};

/* 0x80100C58 in DAT/ST3CT.BIN */
FaceStep g_teiselKimotomaMouthAnimation6[] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(9, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(9, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x80100C90 in DAT/ST3C01T.BIN */
FaceAnimation g_teiselKimotomaMouthAnimations[] = {
    /* 0 */ g_teiselKimotomaMouthAnimation0,
    /* 1 */ g_teiselKimotomaMouthAnimation1,
    /* 2 */ g_teiselKimotomaMouthAnimation2,
    /* 3 */ g_teiselKimotomaMouthAnimation3,
    /* 4 */ g_teiselKimotomaMouthAnimation4,
    /* 5 */ g_teiselKimotomaMouthAnimation5,
    /* 6 */ g_teiselKimotomaMouthAnimation6,
};

/* 0x800F9554 */
FaceStep g_teiselSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F9558 */
FaceStep g_teiselSulphurBottomEyeAnimation1[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F955C */
FaceStep g_teiselSulphurBottomEyeAnimation2[] = {
    FACE_SHOW(11, 3),
    FACE_SHOW_STOP(12, 3),
};

/* 0x800F9564 */
FaceStep g_teiselSulphurBottomEyeAnimation3[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F9568 */
FaceStep g_teiselSulphurBottomEyeAnimation4[] = {
    FACE_SHOW(13, 3),
    FACE_SHOW_STOP(14, 3),
};

/* 0x800F9570 */
FaceStep g_teiselSulphurBottomEyeAnimation5[] = {
    FACE_SHOW_STOP(14, 1),
};

/* 0x800F9574 */
FaceStep g_teiselSulphurBottomEyeAnimation6[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F9578 */
FaceStep g_teiselSulphurBottomEyeAnimation7[] = {
    FACE_SHOW_STOP(16, 1),
};

/* 0x800F957C in DAT/ST4BT.BIN */
FaceAnimation g_teiselSulphurBottomEyeAnimations[] = {
    /* 0 */ g_teiselSulphurBottomEyeAnimation0,
    /* 1 */ g_teiselSulphurBottomEyeAnimation1,
    /* 2 */ g_teiselSulphurBottomEyeAnimation2,
    /* 3 */ g_teiselSulphurBottomEyeAnimation3,
    /* 4 */ g_teiselSulphurBottomEyeAnimation4,
    /* 5 */ g_teiselSulphurBottomEyeAnimation5,
    /* 6 */ g_teiselSulphurBottomEyeAnimation6,
    /* 7 */ g_teiselSulphurBottomEyeAnimation7,
};

/* 0x800F959C */
FaceStep g_teiselSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F95A0 */
FaceStep g_teiselSulphurBottomMouthAnimation1[] = {
    FACE_SHOW(12, 3), FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW(10, 3),
    FACE_SHOW(12, 3), FACE_SHOW(11, 3), FACE_SHOW(12, 3), FACE_SHOW_LOOP(10, 3),
};

/* 0x800F95C0 */
FaceStep g_teiselSulphurBottomMouthAnimation2[] = {
    FACE_SHOW(15, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(13, 3),
};

/* 0x800F95E0 */
FaceStep g_teiselSulphurBottomMouthAnimation3[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F95E4 */
FaceStep g_teiselSulphurBottomMouthAnimation4[] = {
    FACE_SHOW(18, 3), FACE_SHOW(16, 3), FACE_SHOW(17, 3), FACE_SHOW(16, 3),
    FACE_SHOW(18, 3), FACE_SHOW(17, 3), FACE_SHOW(18, 3), FACE_SHOW_LOOP(16, 3),
};

/* 0x800F9604 */
FaceStep g_teiselSulphurBottomMouthAnimation5[] = {
    FACE_SHOW_STOP(16, 1),
};

/* 0x800F9608 */
FaceStep g_teiselSulphurBottomMouthAnimation6[] = {
    FACE_SHOW_STOP(19, 1),
};

/* 0x800F960C */
FaceStep g_teiselSulphurBottomMouthAnimation7[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F9610 in DAT/ST4BT.BIN */
FaceAnimation g_teiselSulphurBottomMouthAnimations[] = {
    /* 0 */ g_teiselSulphurBottomMouthAnimation0,
    /* 1 */ g_teiselSulphurBottomMouthAnimation1,
    /* 2 */ g_teiselSulphurBottomMouthAnimation2,
    /* 3 */ g_teiselSulphurBottomMouthAnimation3,
    /* 4 */ g_teiselSulphurBottomMouthAnimation4,
    /* 5 */ g_teiselSulphurBottomMouthAnimation5,
    /* 6 */ g_teiselSulphurBottomMouthAnimation6,
    /* 7 */ g_teiselSulphurBottomMouthAnimation7,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_teisel_train_scenes_faces[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation0, sizeof(g_teiselKimotomaEyeAnimation0)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation1, sizeof(g_teiselKimotomaEyeAnimation1)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation2, sizeof(g_teiselKimotomaEyeAnimation2)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation3, sizeof(g_teiselKimotomaEyeAnimation3)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation4, sizeof(g_teiselKimotomaEyeAnimation4)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimation5, sizeof(g_teiselKimotomaEyeAnimation5)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaEyeAnimations, sizeof(g_teiselKimotomaEyeAnimations)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation0, sizeof(g_teiselKimotomaMouthAnimation0)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation1, sizeof(g_teiselKimotomaMouthAnimation1)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation2, sizeof(g_teiselKimotomaMouthAnimation2)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation3, sizeof(g_teiselKimotomaMouthAnimation3)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation4, sizeof(g_teiselKimotomaMouthAnimation4)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation5, sizeof(g_teiselKimotomaMouthAnimation5)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimation6, sizeof(g_teiselKimotomaMouthAnimation6)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaMouthAnimations, sizeof(g_teiselKimotomaMouthAnimations)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation0, sizeof(g_teiselKimotomaEyeAnimation0)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation1, sizeof(g_teiselKimotomaEyeAnimation1)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation2, sizeof(g_teiselKimotomaEyeAnimation2)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation3, sizeof(g_teiselKimotomaEyeAnimation3)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation4, sizeof(g_teiselKimotomaEyeAnimation4)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimation5, sizeof(g_teiselKimotomaEyeAnimation5)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaEyeAnimations, sizeof(g_teiselKimotomaEyeAnimations)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation0, sizeof(g_teiselKimotomaMouthAnimation0)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation1, sizeof(g_teiselKimotomaMouthAnimation1)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation2, sizeof(g_teiselKimotomaMouthAnimation2)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation3, sizeof(g_teiselKimotomaMouthAnimation3)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation4, sizeof(g_teiselKimotomaMouthAnimation4)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation5, sizeof(g_teiselKimotomaMouthAnimation5)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimation6, sizeof(g_teiselKimotomaMouthAnimation6)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaMouthAnimations, sizeof(g_teiselKimotomaMouthAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation0, sizeof(g_teiselSulphurBottomEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation1, sizeof(g_teiselSulphurBottomEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation2, sizeof(g_teiselSulphurBottomEyeAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation3, sizeof(g_teiselSulphurBottomEyeAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation4, sizeof(g_teiselSulphurBottomEyeAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation5, sizeof(g_teiselSulphurBottomEyeAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation6, sizeof(g_teiselSulphurBottomEyeAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimation7, sizeof(g_teiselSulphurBottomEyeAnimation7)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomEyeAnimations, sizeof(g_teiselSulphurBottomEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation0, sizeof(g_teiselSulphurBottomMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation1, sizeof(g_teiselSulphurBottomMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation2, sizeof(g_teiselSulphurBottomMouthAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation3, sizeof(g_teiselSulphurBottomMouthAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation4, sizeof(g_teiselSulphurBottomMouthAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation5, sizeof(g_teiselSulphurBottomMouthAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation6, sizeof(g_teiselSulphurBottomMouthAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimation7, sizeof(g_teiselSulphurBottomMouthAnimation7)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomMouthAnimations, sizeof(g_teiselSulphurBottomMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimation0, sizeof(g_teiselTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimations, sizeof(g_teiselTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation0, sizeof(g_teiselTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation1, sizeof(g_teiselTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation2, sizeof(g_teiselTrainScenesVariant1MouthAnimation2)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimations, sizeof(g_teiselTrainScenesVariant1MouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimation0, sizeof(g_teiselTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimations, sizeof(g_teiselTrainScenesVariant2EyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation0, sizeof(g_teiselTrainScenesVariant2MouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation1, sizeof(g_teiselTrainScenesVariant2MouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimations, sizeof(g_teiselTrainScenesVariant2MouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimation0, sizeof(g_teiselTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimations, sizeof(g_teiselTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation0, sizeof(g_teiselTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation1, sizeof(g_teiselTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation2, sizeof(g_teiselTrainScenesVariant1MouthAnimation2)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimations, sizeof(g_teiselTrainScenesVariant1MouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimation0, sizeof(g_teiselTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimations, sizeof(g_teiselTrainScenesVariant2EyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation0, sizeof(g_teiselTrainScenesVariant2MouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation1, sizeof(g_teiselTrainScenesVariant2MouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimations, sizeof(g_teiselTrainScenesVariant2MouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimation0, sizeof(g_teiselTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1EyeAnimations, sizeof(g_teiselTrainScenesVariant1EyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation0, sizeof(g_teiselTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation1, sizeof(g_teiselTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimation2, sizeof(g_teiselTrainScenesVariant1MouthAnimation2)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1MouthAnimations, sizeof(g_teiselTrainScenesVariant1MouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimation0, sizeof(g_teiselTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2EyeAnimations, sizeof(g_teiselTrainScenesVariant2EyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation0, sizeof(g_teiselTrainScenesVariant2MouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimation1, sizeof(g_teiselTrainScenesVariant2MouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2MouthAnimations, sizeof(g_teiselTrainScenesVariant2MouthAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingEyeAnimation0, sizeof(g_teiselEndingEyeAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingEyeAnimations, sizeof(g_teiselEndingEyeAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingMouthAnimation0, sizeof(g_teiselEndingMouthAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingMouthAnimation1, sizeof(g_teiselEndingMouthAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingMouthAnimation2, sizeof(g_teiselEndingMouthAnimation2)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingMouthAnimations, sizeof(g_teiselEndingMouthAnimations)},
    {0},
};
