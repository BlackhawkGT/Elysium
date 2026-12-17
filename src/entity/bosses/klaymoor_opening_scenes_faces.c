#include "face_animation.h"

/* 0x800F420C */
FaceStep g_klaymoorAfterForbiddenIslandEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4210 */
FaceAnimation g_klaymoorAfterForbiddenIslandEyeAnimations[] = {
    /* 0 */ g_klaymoorAfterForbiddenIslandEyeAnimation0,
};

/* 0x800F4214 */
FaceStep g_klaymoorAfterForbiddenIslandMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4218 */
FaceStep g_klaymoorAfterForbiddenIslandMouthAnimation1[] = {
    FACE_SHOW(0, 3),
    FACE_SHOW_LOOP(1, 3),
};

/* 0x800F4220 */
FaceAnimation g_klaymoorAfterForbiddenIslandMouthAnimations[] = {
    /* 0 */ g_klaymoorAfterForbiddenIslandMouthAnimation0,
    /* 1 */ g_klaymoorAfterForbiddenIslandMouthAnimation1,
};

/* 0x800F1340 */
FaceStep g_klaymoorOpeningEyeAnimation0[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F1344 */
FaceStep g_klaymoorOpeningEyeAnimation1[] = {
    FACE_SHOW(1, 4),
    FACE_SHOW_STOP(2, 4),
};

/* 0x800F134C */
FaceAnimation g_klaymoorOpeningEyeAnimations[] = {
    /* 0 */ g_klaymoorOpeningEyeAnimation0,
    /* 1 */ g_klaymoorOpeningEyeAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_opening_scenes_faces[] = {
    {"DAT/ST02T.BIN", (void *)&g_klaymoorOpeningEyeAnimation0, sizeof(g_klaymoorOpeningEyeAnimation0)},
    {"DAT/ST02T.BIN", (void *)&g_klaymoorOpeningEyeAnimation1, sizeof(g_klaymoorOpeningEyeAnimation1)},
    {"DAT/ST02T.BIN", (void *)&g_klaymoorOpeningEyeAnimations, sizeof(g_klaymoorOpeningEyeAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandEyeAnimation0, sizeof(g_klaymoorAfterForbiddenIslandEyeAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandEyeAnimations, sizeof(g_klaymoorAfterForbiddenIslandEyeAnimations)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandMouthAnimation0, sizeof(g_klaymoorAfterForbiddenIslandMouthAnimation0)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandMouthAnimation1, sizeof(g_klaymoorAfterForbiddenIslandMouthAnimation1)},
    {"DAT/ST1CT.BIN", (void *)&g_klaymoorAfterForbiddenIslandMouthAnimations, sizeof(g_klaymoorAfterForbiddenIslandMouthAnimations)},
    {0},
};
