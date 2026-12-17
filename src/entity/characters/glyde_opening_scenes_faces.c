#include "face_animation.h"

/* 0x800F1110 */
FaceStep g_glydeOpeningPart1EyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1114 */
FaceStep g_glydeOpeningPart1EyeAnimation1[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F1118 */
FaceStep g_glydeOpeningPart1EyeAnimation2[] = {
    FACE_SHOW(9, 40),
    FACE_SHOW(10, 20),
    FACE_SHOW(14, 2),
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F1128 */
FaceStep g_glydeOpeningPart1EyeAnimation3[] = {
    FACE_SHOW(15, 2),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F1130 */
FaceStep g_glydeOpeningPart1EyeAnimation4[] = {
    FACE_SHOW(12, 54),
    FACE_SHOW(13, 2),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F113C */
FaceStep g_glydeOpeningPart1EyeAnimation5[] = {
    FACE_SHOW(10, 2),
    FACE_SHOW(13, 2),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F1148 */
FaceAnimation g_glydeOpeningPart1EyeAnimations[] = {
    /* 0 */ g_glydeOpeningPart1EyeAnimation0,
    /* 1 */ g_glydeOpeningPart1EyeAnimation1,
    /* 2 */ g_glydeOpeningPart1EyeAnimation2,
    /* 3 */ g_glydeOpeningPart1EyeAnimation3,
    /* 4 */ g_glydeOpeningPart1EyeAnimation4,
    /* 5 */ g_glydeOpeningPart1EyeAnimation5,
};

/* 0x800F1160 */
FaceStep g_glydeOpeningPart1MouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F1164 */
FaceStep g_glydeOpeningPart1MouthAnimation1[] = {
    FACE_SHOW(9, 3), FACE_SHOW(8, 3),  FACE_SHOW(10, 3), FACE_SHOW(8, 3),
    FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW(9, 3),  FACE_SHOW_LOOP(8, 3),
};

/* 0x800F1184 */
FaceStep g_glydeOpeningPart1MouthAnimation2[] = {
    FACE_SHOW(11, 3), FACE_SHOW(12, 3), FACE_SHOW(10, 3), FACE_SHOW(12, 3),
    FACE_SHOW(11, 3), FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(12, 3),
};

/* 0x800F11A4 */
FaceAnimation g_glydeOpeningPart1MouthAnimations[] = {
    /* 0 */ g_glydeOpeningPart1MouthAnimation0,
    /* 1 */ g_glydeOpeningPart1MouthAnimation1,
    /* 2 */ g_glydeOpeningPart1MouthAnimation2,
};

/* 0x800F3904 */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3908 */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation1[] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(11, 3),
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F3918 */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation2[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F391C */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation3[] = {
    FACE_SHOW(12, 3),
    FACE_SHOW(14, 3),
    FACE_SHOW(13, 3),
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F392C */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation4[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F3930 */
FaceStep g_glydeAfterForbiddenIslandEyeAnimation5[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F3934 in DAT/ST1CT.BIN */
FaceAnimation g_glydeAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_glydeAfterForbiddenIslandEyeAnimation0,
    /* 1 */ g_glydeAfterForbiddenIslandEyeAnimation1,
    /* 2 */ g_glydeAfterForbiddenIslandEyeAnimation2,
    /* 3 */ g_glydeAfterForbiddenIslandEyeAnimation3,
    /* 4 */ g_glydeAfterForbiddenIslandEyeAnimation4,
    /* 5 */ g_glydeAfterForbiddenIslandEyeAnimation5,
};

/* 0x800F394C */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3950 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(11, 3), FACE_SHOW(9, 3),  FACE_SHOW(10, 3), FACE_SHOW(9, 3),
    FACE_SHOW(11, 3), FACE_SHOW(10, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x800F3970 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation2[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F3974 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation3[] = {
    FACE_SHOW(13, 3), FACE_SHOW(9, 3),  FACE_SHOW(12, 3), FACE_SHOW(9, 3),
    FACE_SHOW(13, 3), FACE_SHOW(12, 3), FACE_SHOW(13, 3), FACE_SHOW_LOOP(9, 1),
};

/* 0x800F3994 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation4[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F3998 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation5[] = {
    FACE_SHOW(15, 3), FACE_SHOW(9, 3),  FACE_SHOW(14, 3), FACE_SHOW(9, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x800F39B8 */
FaceStep g_glydeAfterForbiddenIslandMouthAnimation6[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F39BC in DAT/ST1CT.BIN */
FaceAnimation g_glydeAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_glydeAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_glydeAfterForbiddenIslandMouthAnimation1,
    /* 2 */ g_glydeAfterForbiddenIslandMouthAnimation2,
    /* 3 */ g_glydeAfterForbiddenIslandMouthAnimation3,
    /* 4 */ g_glydeAfterForbiddenIslandMouthAnimation4,
    /* 5 */ g_glydeAfterForbiddenIslandMouthAnimation5,
    /* 6 */ g_glydeAfterForbiddenIslandMouthAnimation6,
};

/* 0x800F5AE8 */
FaceStep g_glydeOpeningPart2EyeAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F5AEC */
FaceStep g_glydeOpeningPart2EyeAnimation1[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F5AF4 in DAT/ST03T.BIN */
FaceAnimation g_glydeOpeningPart2EyeAnimations[] = {
    /* 0 */ g_glydeOpeningPart2EyeAnimation0,
    /* 1 */ g_glydeOpeningPart2EyeAnimation1,
};

/* 0x800F5AFC */
FaceStep g_glydeOpeningPart2MouthAnimation0[] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F5B00 */
FaceStep g_glydeOpeningPart2MouthAnimation1[] = {
    FACE_SHOW(9, 3), FACE_SHOW(8, 3),  FACE_SHOW(10, 3), FACE_SHOW(8, 3),
    FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW(9, 3),  FACE_SHOW_LOOP(8, 3),
};

/* 0x800F5B20 in DAT/ST03T.BIN */
FaceAnimation g_glydeOpeningPart2MouthAnimations[] = {
    /* 0 */ g_glydeOpeningPart2MouthAnimation0,
    /* 1 */ g_glydeOpeningPart2MouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_glyde_opening_scenes_faces[] = {
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation0, sizeof(g_glydeOpeningPart1EyeAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation1, sizeof(g_glydeOpeningPart1EyeAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation2, sizeof(g_glydeOpeningPart1EyeAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation3, sizeof(g_glydeOpeningPart1EyeAnimation3)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation4, sizeof(g_glydeOpeningPart1EyeAnimation4)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimation5, sizeof(g_glydeOpeningPart1EyeAnimation5)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1EyeAnimations, sizeof(g_glydeOpeningPart1EyeAnimations)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1MouthAnimation0, sizeof(g_glydeOpeningPart1MouthAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1MouthAnimation1, sizeof(g_glydeOpeningPart1MouthAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1MouthAnimation2, sizeof(g_glydeOpeningPart1MouthAnimation2)},
    {"DAT/ST02T.BIN", (void *)&g_glydeOpeningPart1MouthAnimations, sizeof(g_glydeOpeningPart1MouthAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2EyeAnimation0, sizeof(g_glydeOpeningPart2EyeAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2EyeAnimation1, sizeof(g_glydeOpeningPart2EyeAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2EyeAnimations, sizeof(g_glydeOpeningPart2EyeAnimations)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2MouthAnimation0, sizeof(g_glydeOpeningPart2MouthAnimation0)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2MouthAnimation1, sizeof(g_glydeOpeningPart2MouthAnimation1)},
    {"DAT/ST03T.BIN", (void *)&g_glydeOpeningPart2MouthAnimations, sizeof(g_glydeOpeningPart2MouthAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation0, sizeof(g_glydeAfterForbiddenIslandEyeAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation1, sizeof(g_glydeAfterForbiddenIslandEyeAnimation1)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation2, sizeof(g_glydeAfterForbiddenIslandEyeAnimation2)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation3, sizeof(g_glydeAfterForbiddenIslandEyeAnimation3)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation4, sizeof(g_glydeAfterForbiddenIslandEyeAnimation4)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimation5, sizeof(g_glydeAfterForbiddenIslandEyeAnimation5)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandEyeAnimations, sizeof(g_glydeAfterForbiddenIslandEyeAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation0, sizeof(g_glydeAfterForbiddenIslandMouthAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation1, sizeof(g_glydeAfterForbiddenIslandMouthAnimation1)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation2, sizeof(g_glydeAfterForbiddenIslandMouthAnimation2)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation3, sizeof(g_glydeAfterForbiddenIslandMouthAnimation3)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation4, sizeof(g_glydeAfterForbiddenIslandMouthAnimation4)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation5, sizeof(g_glydeAfterForbiddenIslandMouthAnimation5)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimation6, sizeof(g_glydeAfterForbiddenIslandMouthAnimation6)},
    {"DAT/ST1CT.BIN", (void *)&g_glydeAfterForbiddenIslandMouthAnimations, sizeof(g_glydeAfterForbiddenIslandMouthAnimations)},
    {0},
};
