#include "face_animation.h"

/* 0x800F9FD4 in DAT/ST25T.BIN */
FaceStep g_tronPokteEyeAnimation0[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F9FE0 in DAT/ST25T.BIN */
FaceStep g_tronPokteEyeAnimation1[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F9FEC in DAT/ST25T.BIN */
FaceStep g_tronPokteEyeAnimation2[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F9FF4 in DAT/ST25T.BIN */
FaceStep g_tronPokteEyeAnimation3[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(10, 2),
    FACE_SHOW_STOP(11, 1),
};

/* 0x800FA000 in DAT/ST25T.BIN */
FaceStep g_tronPokteEyeAnimation4[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(13, 2),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800FA00C in DAT/ST2502T.BIN */
FaceAnimation g_tronPokteEyeAnimations[] = {
    /* 0 */ g_tronPokteEyeAnimation0,
    /* 1 */ g_tronPokteEyeAnimation1,
    /* 2 */ g_tronPokteEyeAnimation2,
    /* 3 */ g_tronPokteEyeAnimation3,
    /* 4 */ g_tronPokteEyeAnimation4,
};

/* 0x800FA020 in DAT/ST25T.BIN */
FaceStep g_tronPokteMouthAnimation0[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800FA040 in DAT/ST25T.BIN */
FaceStep g_tronPokteMouthAnimation1[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800FA060 in DAT/ST25T.BIN */
FaceStep g_tronPokteMouthAnimation2[] = {
    FACE_SHOW(8, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW(6, 3),
    FACE_SHOW(8, 3), FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW_LOOP(6, 3),
};

/* 0x800FA080 in DAT/ST25T.BIN */
FaceStep g_tronPokteMouthAnimation3[] = {
    FACE_SHOW(11, 3), FACE_SHOW(9, 3),  FACE_SHOW(10, 3), FACE_SHOW(9, 3),
    FACE_SHOW(11, 3), FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x800FA0A0 in DAT/ST25T.BIN */
FaceStep g_tronPokteMouthAnimation4[] = {
    FACE_SHOW(14, 3), FACE_SHOW(12, 3), FACE_SHOW(13, 3), FACE_SHOW(12, 3),
    FACE_SHOW(14, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW_LOOP(12, 3),
};

/* 0x800FA0C0 in DAT/ST2502T.BIN */
FaceAnimation g_tronPokteMouthAnimations[] = {
    /* 0 */ g_tronPokteMouthAnimation0,
    /* 1 */ g_tronPokteMouthAnimation1,
    /* 2 */ g_tronPokteMouthAnimation2,
    /* 3 */ g_tronPokteMouthAnimation3,
    /* 4 */ g_tronPokteMouthAnimation4,
};

/* 0x800FA124 in DAT/ST25T.BIN */
FaceStep g_tronPokteVariant1EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA128 in DAT/ST25T.BIN */
FaceStep g_tronPokteVariant1EyeAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA138 in DAT/ST2502T.BIN */
FaceAnimation g_tronPokteVariant1EyeAnimations[] = {
    /* 0 */ g_tronPokteVariant1EyeAnimation0,
    /* 1 */ g_tronPokteVariant1EyeAnimation1,
};

/* 0x800FA140 in DAT/ST25T.BIN */
FaceStep g_tronPokteVariant1MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA144 in DAT/ST25T.BIN */
FaceStep g_tronPokteVariant1MouthAnimation1[] = {
    FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW_LOOP(2, 4),
};

/* 0x800FA158 in DAT/ST2502T.BIN */
FaceAnimation g_tronPokteVariant1MouthAnimations[] = {
    /* 0 */ g_tronPokteVariant1MouthAnimation0,
    /* 1 */ g_tronPokteVariant1MouthAnimation1,
};

/* 0x800F1D18 */
FaceStep g_tronEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1D1C */
FaceStep g_tronEndingEyeAnimation1[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F1D20 */
FaceStep g_tronEndingEyeAnimation2[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F1D24 */
FaceStep g_tronEndingEyeAnimation3[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F1D28 */
FaceStep g_tronEndingEyeAnimation4[] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 3),
};

/* 0x800F1D38 */
FaceStep g_tronEndingEyeAnimation5[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(11, 3),
};

/* 0x800F1D44 */
FaceStep g_tronEndingEyeAnimation6[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(12, 3),
};

/* 0x800F1D50 */
FaceStep g_tronEndingEyeAnimation7[] = {
    FACE_SHOW(15, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(14, 3),
    FACE_SHOW_STOP(15, 3),
};

/* 0x800F1D60 */
FaceStep g_tronEndingEyeAnimation8[] = {
    FACE_SHOW(15, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(14, 3),
    FACE_SHOW_STOP(15, 3),
};

/* 0x800F1D70 in DAT/ST54T.BIN */
FaceAnimation g_tronEndingEyeAnimations[] = {
    /* 0 */ g_tronEndingEyeAnimation0,
    /* 1 */ g_tronEndingEyeAnimation1,
    /* 2 */ g_tronEndingEyeAnimation2,
    /* 3 */ g_tronEndingEyeAnimation3,
    /* 4 */ g_tronEndingEyeAnimation4,
    /* 5 */ g_tronEndingEyeAnimation5,
    /* 6 */ g_tronEndingEyeAnimation6,
    /* 7 */ g_tronEndingEyeAnimation7,
    /* 8 */ g_tronEndingEyeAnimation8,
};

/* 0x800F1D94 */
FaceStep g_tronEndingMouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1D98 */
FaceStep g_tronEndingMouthAnimation1[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F1D9C */
FaceStep g_tronEndingMouthAnimation2[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F1DA0 */
FaceStep g_tronEndingMouthAnimation3[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),      FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F1DBC */
FaceStep g_tronEndingMouthAnimation4[] = {
    FACE_SHOW(15, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(13, 3),
};

/* 0x800F1DDC */
FaceStep g_tronEndingMouthAnimation5[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),      FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F1DF8 */
FaceStep g_tronEndingMouthAnimation6[] = {
    FACE_SHOW(15, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(13, 3),
};

/* 0x800F1E18 in DAT/ST54T.BIN */
FaceAnimation g_tronEndingMouthAnimations[] = {
    /* 0 */ g_tronEndingMouthAnimation0,
    /* 1 */ g_tronEndingMouthAnimation1,
    /* 2 */ g_tronEndingMouthAnimation2,
    /* 3 */ g_tronEndingMouthAnimation3,
    /* 4 */ g_tronEndingMouthAnimation4,
    /* 5 */ g_tronEndingMouthAnimation5,
    /* 6 */ g_tronEndingMouthAnimation6,
};

/* 0x800F8E10 */
FaceStep g_tronSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F8E14 */
FaceStep g_tronSulphurBottomEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F8E20 */
FaceStep g_tronSulphurBottomEyeAnimation2[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F8E24 */
FaceStep g_tronSulphurBottomEyeAnimation3[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 3),
};

/* 0x800F8E30 */
FaceStep g_tronSulphurBottomEyeAnimation4[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F8E34 */
FaceStep g_tronSulphurBottomEyeAnimation5[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F8E38 */
FaceStep g_tronSulphurBottomEyeAnimation6[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F8E3C */
FaceStep g_tronSulphurBottomEyeAnimation7[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F8E48 in DAT/ST4BT.BIN */
FaceAnimation g_tronSulphurBottomEyeAnimations[] = {
    /* 0 */ g_tronSulphurBottomEyeAnimation0,
    /* 1 */ g_tronSulphurBottomEyeAnimation1,
    /* 2 */ g_tronSulphurBottomEyeAnimation2,
    /* 3 */ g_tronSulphurBottomEyeAnimation3,
    /* 4 */ g_tronSulphurBottomEyeAnimation4,
    /* 5 */ g_tronSulphurBottomEyeAnimation5,
    /* 6 */ g_tronSulphurBottomEyeAnimation6,
    /* 7 */ g_tronSulphurBottomEyeAnimation7,
};

/* 0x800F8E68 */
FaceStep g_tronSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F8E6C */
FaceStep g_tronSulphurBottomMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F8E8C */
FaceStep g_tronSulphurBottomMouthAnimation2[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F8E90 */
FaceStep g_tronSulphurBottomMouthAnimation3[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F8EB0 */
FaceStep g_tronSulphurBottomMouthAnimation4[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F8EB4 */
FaceStep g_tronSulphurBottomMouthAnimation5[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F8EB8 in DAT/ST4BT.BIN */
FaceAnimation g_tronSulphurBottomMouthAnimations[] = {
    /* 0 */ g_tronSulphurBottomMouthAnimation0,
    /* 1 */ g_tronSulphurBottomMouthAnimation1,
    /* 2 */ g_tronSulphurBottomMouthAnimation2,
    /* 3 */ g_tronSulphurBottomMouthAnimation3,
    /* 4 */ g_tronSulphurBottomMouthAnimation4,
    /* 5 */ g_tronSulphurBottomMouthAnimation5,
};

/* 0x800EE818 in DAT/ST53T.BIN */
FaceStep g_tronTrainScenesVariant1EyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EE828 in DAT/ST5301T.BIN */
FaceAnimation g_tronTrainScenesVariant1EyeAnimations[] = {
    /* 0 */ g_tronTrainScenesVariant1EyeAnimation0,
};

/* 0x800EE82C in DAT/ST53T.BIN */
FaceStep g_tronTrainScenesVariant1MouthAnimation0[] = {
    FACE_SHOW(5, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(5, 3), FACE_SHOW(1, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EE84C in DAT/ST53T.BIN */
FaceStep g_tronTrainScenesVariant1MouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(7, 3), FACE_SHOW(1, 3), FACE_SHOW(7, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(7, 3),
};

/* 0x800EE86C in DAT/ST5301T.BIN */
FaceAnimation g_tronTrainScenesVariant1MouthAnimations[] = {
    /* 0 */ g_tronTrainScenesVariant1MouthAnimation0,
    /* 1 */ g_tronTrainScenesVariant1MouthAnimation1,
};

/* 0x800EE8A8 */
extern FaceStep g_tronTrainScenesVariant2MouthAnimation0[];

/* 0x800EE8C8 */
extern FaceAnimation g_tronTrainScenesVariant2MouthAnimations[];

/* 0x800EE754 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesEyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EE764 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesEyeAnimation1[] = {
    FACE_SHOW(4, 2),
    FACE_SHOW(6, 2),
    FACE_SHOW(5, 2),
    FACE_SHOW_STOP(4, 1),
};

/* 0x800EE774 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesEyeAnimation2[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EE77C in DAT/ST5301T.BIN */
FaceAnimation g_tronTrainScenesEyeAnimations[] = {
    /* 0 */ g_tronTrainScenesEyeAnimation0,
    /* 1 */ g_tronTrainScenesEyeAnimation1,
    /* 2 */ g_tronTrainScenesEyeAnimation2,
};

/* 0x800EE788 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesMouthAnimation0[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 3),
};

/* 0x800EE794 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesMouthAnimation1[] = {
    FACE_SHOW(5, 3), FACE_SHOW(0, 3), FACE_SHOW(6, 3), FACE_SHOW(0, 3),
    FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EE7B4 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesMouthAnimation2[] = {
    FACE_SHOW(4, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(4, 3), FACE_SHOW(1, 3), FACE_SHOW(4, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EE7D4 in DAT/ST5301T.BIN */
FaceAnimation g_tronTrainScenesMouthAnimations[] = {
    /* 0 */ g_tronTrainScenesMouthAnimation0,
    /* 1 */ g_tronTrainScenesMouthAnimation1,
    /* 2 */ g_tronTrainScenesMouthAnimation2,
};

/* 0x800EE894 in DAT/ST5301T.BIN */
FaceStep g_tronTrainScenesVariant2EyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EE8A4 in DAT/ST5301T.BIN */
FaceAnimation g_tronTrainScenesVariant2EyeAnimations[] = {
    /* 0 */ g_tronTrainScenesVariant2EyeAnimation0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_tron_faces[] = {
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimation0, sizeof(g_tronPokteEyeAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimation1, sizeof(g_tronPokteEyeAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimation2, sizeof(g_tronPokteEyeAnimation2)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimation3, sizeof(g_tronPokteEyeAnimation3)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimation4, sizeof(g_tronPokteEyeAnimation4)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteEyeAnimations, sizeof(g_tronPokteEyeAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimation0, sizeof(g_tronPokteMouthAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimation1, sizeof(g_tronPokteMouthAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimation2, sizeof(g_tronPokteMouthAnimation2)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimation3, sizeof(g_tronPokteMouthAnimation3)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimation4, sizeof(g_tronPokteMouthAnimation4)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteMouthAnimations, sizeof(g_tronPokteMouthAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1EyeAnimation0, sizeof(g_tronPokteVariant1EyeAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1EyeAnimation1, sizeof(g_tronPokteVariant1EyeAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1EyeAnimations, sizeof(g_tronPokteVariant1EyeAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1MouthAnimation0, sizeof(g_tronPokteVariant1MouthAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1MouthAnimation1, sizeof(g_tronPokteVariant1MouthAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_tronPokteVariant1MouthAnimations, sizeof(g_tronPokteVariant1MouthAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimation0, sizeof(g_tronPokteEyeAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimation1, sizeof(g_tronPokteEyeAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimation2, sizeof(g_tronPokteEyeAnimation2)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimation3, sizeof(g_tronPokteEyeAnimation3)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimation4, sizeof(g_tronPokteEyeAnimation4)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteEyeAnimations, sizeof(g_tronPokteEyeAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimation0, sizeof(g_tronPokteMouthAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimation1, sizeof(g_tronPokteMouthAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimation2, sizeof(g_tronPokteMouthAnimation2)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimation3, sizeof(g_tronPokteMouthAnimation3)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimation4, sizeof(g_tronPokteMouthAnimation4)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteMouthAnimations, sizeof(g_tronPokteMouthAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1EyeAnimation0, sizeof(g_tronPokteVariant1EyeAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1EyeAnimation1, sizeof(g_tronPokteVariant1EyeAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1EyeAnimations, sizeof(g_tronPokteVariant1EyeAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1MouthAnimation0, sizeof(g_tronPokteVariant1MouthAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1MouthAnimation1, sizeof(g_tronPokteVariant1MouthAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_tronPokteVariant1MouthAnimations, sizeof(g_tronPokteVariant1MouthAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation0, sizeof(g_tronSulphurBottomEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation1, sizeof(g_tronSulphurBottomEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation2, sizeof(g_tronSulphurBottomEyeAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation3, sizeof(g_tronSulphurBottomEyeAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation4, sizeof(g_tronSulphurBottomEyeAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation5, sizeof(g_tronSulphurBottomEyeAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation6, sizeof(g_tronSulphurBottomEyeAnimation6)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimation7, sizeof(g_tronSulphurBottomEyeAnimation7)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomEyeAnimations, sizeof(g_tronSulphurBottomEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation0, sizeof(g_tronSulphurBottomMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation1, sizeof(g_tronSulphurBottomMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation2, sizeof(g_tronSulphurBottomMouthAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation3, sizeof(g_tronSulphurBottomMouthAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation4, sizeof(g_tronSulphurBottomMouthAnimation4)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimation5, sizeof(g_tronSulphurBottomMouthAnimation5)},
    {"DAT/ST4BT.BIN", (void *)&g_tronSulphurBottomMouthAnimations, sizeof(g_tronSulphurBottomMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesEyeAnimation0, sizeof(g_tronTrainScenesEyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesEyeAnimation1, sizeof(g_tronTrainScenesEyeAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesEyeAnimation2, sizeof(g_tronTrainScenesEyeAnimation2)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesEyeAnimations, sizeof(g_tronTrainScenesEyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesMouthAnimation0, sizeof(g_tronTrainScenesMouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesMouthAnimation1, sizeof(g_tronTrainScenesMouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesMouthAnimation2, sizeof(g_tronTrainScenesMouthAnimation2)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesMouthAnimations, sizeof(g_tronTrainScenesMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimation0, sizeof(g_tronTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimations, sizeof(g_tronTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation0, sizeof(g_tronTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation1, sizeof(g_tronTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimations, sizeof(g_tronTrainScenesVariant1MouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimation0, sizeof(g_tronTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimations, sizeof(g_tronTrainScenesVariant2EyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesEyeAnimation0, sizeof(g_tronTrainScenesEyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesEyeAnimation1, sizeof(g_tronTrainScenesEyeAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesEyeAnimation2, sizeof(g_tronTrainScenesEyeAnimation2)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesEyeAnimations, sizeof(g_tronTrainScenesEyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesMouthAnimation0, sizeof(g_tronTrainScenesMouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesMouthAnimation1, sizeof(g_tronTrainScenesMouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesMouthAnimation2, sizeof(g_tronTrainScenesMouthAnimation2)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesMouthAnimations, sizeof(g_tronTrainScenesMouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimation0, sizeof(g_tronTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimations, sizeof(g_tronTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation0, sizeof(g_tronTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation1, sizeof(g_tronTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimations, sizeof(g_tronTrainScenesVariant1MouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimation0, sizeof(g_tronTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimations, sizeof(g_tronTrainScenesVariant2EyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesEyeAnimation0, sizeof(g_tronTrainScenesEyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesEyeAnimation1, sizeof(g_tronTrainScenesEyeAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesEyeAnimation2, sizeof(g_tronTrainScenesEyeAnimation2)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesEyeAnimations, sizeof(g_tronTrainScenesEyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesMouthAnimation0, sizeof(g_tronTrainScenesMouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesMouthAnimation1, sizeof(g_tronTrainScenesMouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesMouthAnimation2, sizeof(g_tronTrainScenesMouthAnimation2)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesMouthAnimations, sizeof(g_tronTrainScenesMouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimation0, sizeof(g_tronTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant1EyeAnimations, sizeof(g_tronTrainScenesVariant1EyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation0, sizeof(g_tronTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimation1, sizeof(g_tronTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant1MouthAnimations, sizeof(g_tronTrainScenesVariant1MouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimation0, sizeof(g_tronTrainScenesVariant2EyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_tronTrainScenesVariant2EyeAnimations, sizeof(g_tronTrainScenesVariant2EyeAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation0, sizeof(g_tronEndingEyeAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation1, sizeof(g_tronEndingEyeAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation2, sizeof(g_tronEndingEyeAnimation2)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation3, sizeof(g_tronEndingEyeAnimation3)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation4, sizeof(g_tronEndingEyeAnimation4)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation5, sizeof(g_tronEndingEyeAnimation5)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation6, sizeof(g_tronEndingEyeAnimation6)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation7, sizeof(g_tronEndingEyeAnimation7)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimation8, sizeof(g_tronEndingEyeAnimation8)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingEyeAnimations, sizeof(g_tronEndingEyeAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation0, sizeof(g_tronEndingMouthAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation1, sizeof(g_tronEndingMouthAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation2, sizeof(g_tronEndingMouthAnimation2)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation3, sizeof(g_tronEndingMouthAnimation3)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation4, sizeof(g_tronEndingMouthAnimation4)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation5, sizeof(g_tronEndingMouthAnimation5)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimation6, sizeof(g_tronEndingMouthAnimation6)},
    {"DAT/ST54T.BIN", (void *)&g_tronEndingMouthAnimations, sizeof(g_tronEndingMouthAnimations)},
    {0},
};
