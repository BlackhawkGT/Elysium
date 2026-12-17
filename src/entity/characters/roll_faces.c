#include "collision_shape.h"
#include "face_animation.h"
#include "state_tables.h"

extern FaceStep g_rollGrampsShipSceneEyeAnimation0[];
extern FaceStep g_rollGrampsShipSceneEyeAnimation1[];
extern FaceStep g_rollGrampsShipSceneEyeAnimation2[];
extern FaceStep g_rollGrampsShipSceneMouthAnimation0[];
extern FaceStep g_rollGrampsShipSceneMouthAnimation1[];

/* 0x800F561C */
FaceStep g_rollGrampsShipSceneEyeAnimation3[3] = {
    /* 0 */ FACE_SHOW(5, 3),
    /* 1 */ FACE_SHOW(4, 3),
    /* 2 */ FACE_SHOW_STOP(6, 1),
};

/* 0x800F5628 */
FaceAnimation g_rollGrampsShipSceneEyeAnimations[4] = {
    g_rollGrampsShipSceneEyeAnimation0,
    g_rollGrampsShipSceneEyeAnimation1,
    g_rollGrampsShipSceneEyeAnimation2,
    g_rollGrampsShipSceneEyeAnimation3,
};

/* 0x800F5678 */
FaceStep g_rollGrampsShipSceneMouthAnimation2[8] = {
    /* 0 */ FACE_SHOW(8, 4),
    /* 1 */ FACE_SHOW(6, 4),
    /* 2 */ FACE_SHOW(7, 4),
    /* 3 */ FACE_SHOW(6, 4),
    /* 4 */ FACE_SHOW(8, 4),
    /* 5 */ FACE_SHOW(7, 4),
    /* 6 */ FACE_SHOW(8, 4),
    /* 7 */ FACE_SHOW_LOOP(6, 4),
};

/* 0x800F5698 */
FaceAnimation g_rollGrampsShipSceneMouthAnimations[3] = {
    g_rollGrampsShipSceneMouthAnimation0,
    g_rollGrampsShipSceneMouthAnimation1,
    g_rollGrampsShipSceneMouthAnimation2,
};

/* 0x800F1B30 */
FaceStep g_rollEndingEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1B34 */
FaceStep g_rollEndingEyeAnimation1[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F1B38 */
FaceStep g_rollEndingEyeAnimation2[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F1B3C */
FaceStep g_rollEndingEyeAnimation3[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F1B40 */
FaceStep g_rollEndingEyeAnimation4[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F1B44 */
FaceStep g_rollEndingEyeAnimation5[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F1B50 */
FaceStep g_rollEndingEyeAnimation6[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F1B5C */
FaceStep g_rollEndingEyeAnimation7[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(5, 3),
};

/* 0x800F1B68 */
FaceStep g_rollEndingEyeAnimation8[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(7, 3),
};

/* 0x800F1B74 */
FaceStep g_rollEndingEyeAnimation9[] = {
    FACE_SHOW(7, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(7, 3),
};

/* 0x800F1B84 in DAT/ST54T.BIN */
FaceAnimation g_rollEndingEyeAnimations[] = {
    /* 0 */ g_rollEndingEyeAnimation0,
    /* 1 */ g_rollEndingEyeAnimation1,
    /* 2 */ g_rollEndingEyeAnimation2,
    /* 3 */ g_rollEndingEyeAnimation3,
    /* 4 */ g_rollEndingEyeAnimation4,
    /* 5 */ g_rollEndingEyeAnimation5,
    /* 6 */ g_rollEndingEyeAnimation6,
    /* 7 */ g_rollEndingEyeAnimation7,
    /* 8 */ g_rollEndingEyeAnimation8,
    /* 9 */ g_rollEndingEyeAnimation9,
};

/* 0x800F1BAC */
FaceStep g_rollEndingMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1BB0 */
FaceStep g_rollEndingMouthAnimation1[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F1BB4 */
FaceStep g_rollEndingMouthAnimation2[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F1BB8 */
FaceStep g_rollEndingMouthAnimation3[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1BD8 */
FaceStep g_rollEndingMouthAnimation4[] = {
    FACE_SHOW(7, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3),
    FACE_SHOW(7, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(5, 3),
};

/* 0x800F1BF8 */
FaceStep g_rollEndingMouthAnimation5[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1C18 */
FaceStep g_rollEndingMouthAnimation6[] = {
    FACE_SHOW(7, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3),
    FACE_SHOW(7, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(5, 3),
};

/* 0x800F1C38 in DAT/ST54T.BIN */
FaceAnimation g_rollEndingMouthAnimations[] = {
    /* 0 */ g_rollEndingMouthAnimation0,
    /* 1 */ g_rollEndingMouthAnimation1,
    /* 2 */ g_rollEndingMouthAnimation2,
    /* 3 */ g_rollEndingMouthAnimation3,
    /* 4 */ g_rollEndingMouthAnimation4,
    /* 5 */ g_rollEndingMouthAnimation5,
    /* 6 */ g_rollEndingMouthAnimation6,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_faces[] = {
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneEyeAnimation3, sizeof(g_rollGrampsShipSceneEyeAnimation3)},
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneEyeAnimations, sizeof(g_rollGrampsShipSceneEyeAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneMouthAnimation2, sizeof(g_rollGrampsShipSceneMouthAnimation2)},
    {"DAT/ST3AT.BIN", (void *)&g_rollGrampsShipSceneMouthAnimations, sizeof(g_rollGrampsShipSceneMouthAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation0, sizeof(g_rollEndingEyeAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation1, sizeof(g_rollEndingEyeAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation2, sizeof(g_rollEndingEyeAnimation2)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation3, sizeof(g_rollEndingEyeAnimation3)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation4, sizeof(g_rollEndingEyeAnimation4)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation5, sizeof(g_rollEndingEyeAnimation5)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation6, sizeof(g_rollEndingEyeAnimation6)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation7, sizeof(g_rollEndingEyeAnimation7)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation8, sizeof(g_rollEndingEyeAnimation8)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimation9, sizeof(g_rollEndingEyeAnimation9)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingEyeAnimations, sizeof(g_rollEndingEyeAnimations)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation0, sizeof(g_rollEndingMouthAnimation0)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation1, sizeof(g_rollEndingMouthAnimation1)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation2, sizeof(g_rollEndingMouthAnimation2)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation3, sizeof(g_rollEndingMouthAnimation3)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation4, sizeof(g_rollEndingMouthAnimation4)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation5, sizeof(g_rollEndingMouthAnimation5)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimation6, sizeof(g_rollEndingMouthAnimation6)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingMouthAnimations, sizeof(g_rollEndingMouthAnimations)},
    {0},
};
