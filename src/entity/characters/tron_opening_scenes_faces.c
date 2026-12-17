#include "face_animation.h"

/* 0x800F12BC */
FaceStep g_tronOpeningPart1EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F12C0 */
FaceStep g_tronOpeningPart1EyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F12C4 */
FaceStep g_tronOpeningPart1EyeAnimation2[] = {
    FACE_SHOW(5, 2),
    FACE_SHOW(4, 2),
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F12D0 */
FaceStep g_tronOpeningPart1EyeAnimation3[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F12D4 */
FaceStep g_tronOpeningPart1EyeAnimation4[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F12D8 */
FaceStep g_tronOpeningPart1EyeAnimation5[] = {
    FACE_SHOW(5, 2),
    FACE_SHOW(4, 2),
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F12E4 */
FaceAnimation g_tronOpeningPart1EyeAnimations[] = {
    /* 0 */ g_tronOpeningPart1EyeAnimation0,
    /* 1 */ g_tronOpeningPart1EyeAnimation1,
    /* 2 */ g_tronOpeningPart1EyeAnimation2,
    /* 3 */ g_tronOpeningPart1EyeAnimation3,
    /* 4 */ g_tronOpeningPart1EyeAnimation4,
    /* 5 */ g_tronOpeningPart1EyeAnimation5,
};

/* 0x800F5D7C */
FaceStep g_tronRunSceneFromAnimation1EyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5D80 */
FaceStep g_tronRunSceneFromAnimation1EyeAnimation1[] = {
    FACE_SHOW(1, 2), FACE_SHOW(2, 2), FACE_SHOW(4, 2), FACE_SHOW(3, 2), FACE_SHOW(0, 4),
    FACE_SHOW(1, 2), FACE_SHOW(2, 2), FACE_SHOW(4, 2), FACE_SHOW(3, 2), FACE_SHOW_STOP(0, 1),
};

/* 0x800F5DA8 in DAT/ST03T.BIN */
FaceAnimation g_tronRunSceneFromAnimation1EyeAnimations[] = {
    /* 0 */ g_tronRunSceneFromAnimation1EyeAnimation0,
    /* 1 */ g_tronRunSceneFromAnimation1EyeAnimation1,
};

/* 0x800F54A4 */
FaceStep g_tronRunTalkingSceneFromAnimation0EyeAnimation0[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(3, 10),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F54B4 */
FaceStep g_tronRunTalkingSceneFromAnimation0EyeAnimation1[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F54C0 */
FaceStep g_tronRunTalkingSceneFromAnimation0EyeAnimation2[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F54CC */
FaceStep g_tronRunTalkingSceneFromAnimation0EyeAnimation3[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F54D8 in DAT/ST3AT.BIN */
FaceAnimation g_tronRunTalkingSceneFromAnimation0EyeAnimations[] = {
    /* 0 */ g_tronRunTalkingSceneFromAnimation0EyeAnimation0,
    /* 1 */ g_tronRunTalkingSceneFromAnimation0EyeAnimation1,
    /* 2 */ g_tronRunTalkingSceneFromAnimation0EyeAnimation2,
    /* 3 */ g_tronRunTalkingSceneFromAnimation0EyeAnimation3,
};

/* 0x800F54E8 */
FaceStep g_tronRunTalkingSceneFromAnimation0MouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F5508 in DAT/ST3AT.BIN */
FaceAnimation g_tronRunTalkingSceneFromAnimation0MouthAnimations[] = {
    /* 0 */ g_tronRunTalkingSceneFromAnimation0MouthAnimation0,
};

/* 0x800F12FC */
FaceStep g_tronOpeningPart1MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1300 */
FaceStep g_tronOpeningPart1MouthAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F1304 */
FaceStep g_tronOpeningPart1MouthAnimation2[] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1324 */
FaceAnimation g_tronOpeningPart1MouthAnimations[] = {
    /* 0 */ g_tronOpeningPart1MouthAnimation0,
    /* 1 */ g_tronOpeningPart1MouthAnimation1,
    /* 2 */ g_tronOpeningPart1MouthAnimation2,
};

/* 0x800F5DB0 */
FaceStep g_tronRunSceneFromAnimation1MouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5DB4 */
FaceStep g_tronRunSceneFromAnimation1MouthAnimation1[] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F5DD4 */
FaceAnimation g_tronRunSceneFromAnimation1MouthAnimations[] = {
    /* 0 */ g_tronRunSceneFromAnimation1MouthAnimation0,
    /* 1 */ g_tronRunSceneFromAnimation1MouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_tron_opening_scenes_faces[] = {
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation0, sizeof(g_tronOpeningPart1EyeAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation1, sizeof(g_tronOpeningPart1EyeAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation2, sizeof(g_tronOpeningPart1EyeAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation3, sizeof(g_tronOpeningPart1EyeAnimation3)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation4, sizeof(g_tronOpeningPart1EyeAnimation4)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimation5, sizeof(g_tronOpeningPart1EyeAnimation5)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1EyeAnimations, sizeof(g_tronOpeningPart1EyeAnimations)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1MouthAnimation0, sizeof(g_tronOpeningPart1MouthAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1MouthAnimation1, sizeof(g_tronOpeningPart1MouthAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1MouthAnimation2, sizeof(g_tronOpeningPart1MouthAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_tronOpeningPart1MouthAnimations, sizeof(g_tronOpeningPart1MouthAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1EyeAnimation0, sizeof(g_tronRunSceneFromAnimation1EyeAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1EyeAnimation1, sizeof(g_tronRunSceneFromAnimation1EyeAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1EyeAnimations, sizeof(g_tronRunSceneFromAnimation1EyeAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1MouthAnimation0, sizeof(g_tronRunSceneFromAnimation1MouthAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1MouthAnimation1, sizeof(g_tronRunSceneFromAnimation1MouthAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_tronRunSceneFromAnimation1MouthAnimations, sizeof(g_tronRunSceneFromAnimation1MouthAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0EyeAnimation0, sizeof(g_tronRunTalkingSceneFromAnimation0EyeAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0EyeAnimation1, sizeof(g_tronRunTalkingSceneFromAnimation0EyeAnimation1)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0EyeAnimation2, sizeof(g_tronRunTalkingSceneFromAnimation0EyeAnimation2)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0EyeAnimation3, sizeof(g_tronRunTalkingSceneFromAnimation0EyeAnimation3)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0EyeAnimations, sizeof(g_tronRunTalkingSceneFromAnimation0EyeAnimations)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0MouthAnimation0, sizeof(g_tronRunTalkingSceneFromAnimation0MouthAnimation0)},
    {"DAT/ST3AT.BIN", (void *)&g_tronRunTalkingSceneFromAnimation0MouthAnimations, sizeof(g_tronRunTalkingSceneFromAnimation0MouthAnimations)},
    {0},
};
