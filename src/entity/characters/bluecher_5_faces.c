#include "collision_shape.h"
#include "face_animation.h"
#include "state_tables.h"

/* 0x800F57B0 */
FaceStep g_bluecherOpeningPart2EyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F57B4 */
FaceStep g_bluecherOpeningPart2EyeAnimation1[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F57B8 */
FaceStep g_bluecherOpeningPart2EyeAnimation2[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F57BC */
FaceStep g_bluecherOpeningPart2EyeAnimation3[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F57C0 */
FaceStep g_bluecherOpeningPart2EyeAnimation4[] = {
    FACE_SHOW(13, 1),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F57C8 */
FaceStep g_bluecherOpeningPart2EyeAnimation5[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F57CC */
FaceStep g_bluecherOpeningPart2EyeAnimation6[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F57D8 */
FaceStep g_bluecherOpeningPart2EyeAnimation7[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F57E4 */
FaceStep g_bluecherOpeningPart2EyeAnimation8[3] = {
    /* 0 */ FACE_SHOW(10, 3),
    /* 1 */ FACE_SHOW(9, 3),
    /* 2 */ FACE_SHOW_STOP(12, 1),
};

/* 0x800F57F0 */
FaceAnimation g_bluecherOpeningPart2EyeAnimations[9] = {
    g_bluecherOpeningPart2EyeAnimation0, g_bluecherOpeningPart2EyeAnimation1, g_bluecherOpeningPart2EyeAnimation2,
    g_bluecherOpeningPart2EyeAnimation3, g_bluecherOpeningPart2EyeAnimation4, g_bluecherOpeningPart2EyeAnimation5,
    g_bluecherOpeningPart2EyeAnimation6, g_bluecherOpeningPart2EyeAnimation7, g_bluecherOpeningPart2EyeAnimation8,
};

/* 0x800F534C */
FaceStep g_bluecherGrampsShipSceneEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5358 */
FaceStep g_bluecherGrampsShipSceneEyeAnimation1[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F5360 */
FaceStep g_bluecherGrampsShipSceneEyeAnimation2[2] = {
    /* 0 */ FACE_SHOW(2, 3),
    /* 1 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F5368 in DAT/ST3AT.BIN */
FaceAnimation g_bluecherGrampsShipSceneEyeAnimations[3] = {
    g_bluecherGrampsShipSceneEyeAnimation0,
    g_bluecherGrampsShipSceneEyeAnimation1,
    g_bluecherGrampsShipSceneEyeAnimation2,
};

/* 0x800F5374 */
FaceStep g_bluecherGrampsShipSceneMouthAnimation0[8] = {
    /* 0 */ FACE_SHOW(2, 4),
    /* 1 */ FACE_SHOW(0, 4),
    /* 2 */ FACE_SHOW(1, 4),
    /* 3 */ FACE_SHOW(0, 4),
    /* 4 */ FACE_SHOW(2, 4),
    /* 5 */ FACE_SHOW(1, 4),
    /* 6 */ FACE_SHOW(2, 4),
    /* 7 */ FACE_SHOW_LOOP(0, 4),
};

/* 0x800F5394 in DAT/ST3AT.BIN */
FaceAnimation g_bluecherGrampsShipSceneMouthAnimations[1] = {
    g_bluecherGrampsShipSceneMouthAnimation0,
};

/* 0x800F5814 */
FaceStep g_bluecherOpeningPart2MouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F5818 */
FaceStep g_bluecherOpeningPart2MouthAnimation1[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F581C */
FaceStep g_bluecherOpeningPart2MouthAnimation2[] = {
    FACE_SHOW(9, 4), FACE_SHOW(8, 4),  FACE_SHOW(10, 4), FACE_SHOW(8, 4),
    FACE_SHOW(9, 4), FACE_SHOW(10, 4), FACE_SHOW(9, 4),  FACE_SHOW_LOOP(8, 4),
};

/* 0x800F583C */
FaceAnimation g_bluecherOpeningPart2MouthAnimations[3] = {
    /* 0 */ g_bluecherOpeningPart2MouthAnimation0,
    /* 1 */ g_bluecherOpeningPart2MouthAnimation1,
    /* 2 */ g_bluecherOpeningPart2MouthAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_bluecher_5_faces[] = {
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation0, sizeof(g_bluecherOpeningPart2EyeAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation1, sizeof(g_bluecherOpeningPart2EyeAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation2, sizeof(g_bluecherOpeningPart2EyeAnimation2)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation3, sizeof(g_bluecherOpeningPart2EyeAnimation3)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation4, sizeof(g_bluecherOpeningPart2EyeAnimation4)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation5, sizeof(g_bluecherOpeningPart2EyeAnimation5)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation6, sizeof(g_bluecherOpeningPart2EyeAnimation6)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation7, sizeof(g_bluecherOpeningPart2EyeAnimation7)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimation8, sizeof(g_bluecherOpeningPart2EyeAnimation8)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2EyeAnimations, sizeof(g_bluecherOpeningPart2EyeAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2MouthAnimation0, sizeof(g_bluecherOpeningPart2MouthAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2MouthAnimation1, sizeof(g_bluecherOpeningPart2MouthAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2MouthAnimation2, sizeof(g_bluecherOpeningPart2MouthAnimation2)},
    {"DAT/ST03T.BIN", (void *)&g_bluecherOpeningPart2MouthAnimations, sizeof(g_bluecherOpeningPart2MouthAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneEyeAnimation0, sizeof(g_bluecherGrampsShipSceneEyeAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneEyeAnimation1, sizeof(g_bluecherGrampsShipSceneEyeAnimation1)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneEyeAnimation2, sizeof(g_bluecherGrampsShipSceneEyeAnimation2)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneEyeAnimations, sizeof(g_bluecherGrampsShipSceneEyeAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneMouthAnimation0, sizeof(g_bluecherGrampsShipSceneMouthAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_bluecherGrampsShipSceneMouthAnimations, sizeof(g_bluecherGrampsShipSceneMouthAnimations)},
    {0},
};
