#include "face_animation.h"

/* 0x800F9538 */
FaceStep g_yunaBodySulphurBottomDeckEyeAnimation0[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F953C */
FaceAnimation g_yunaBodySulphurBottomDeckEyeAnimations[] = {
    /* 0 */ g_yunaBodySulphurBottomDeckEyeAnimation0,
};

/* 0x800F9540 */
FaceStep g_yunaBodySulphurBottomDeckMouthAnimation0[] = {
    FACE_SHOW_STOP(15, 1),
};

/* 0x800F9544 */
FaceAnimation g_yunaBodySulphurBottomDeckMouthAnimations[] = {
    /* 0 */ g_yunaBodySulphurBottomDeckMouthAnimation0,
};

/* 0x80101028 */
FaceStep g_yunaBodyMotherZoneFEyeAnimation0[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(1, 1),
};

/* 0x80101034 */
FaceStep g_yunaBodyMotherZoneFEyeAnimation1[] = {
    FACE_SHOW(6, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(4, 1),
};

/* 0x80101040 */
FaceStep g_yunaBodyMotherZoneFEyeAnimation2[] = {
    FACE_SHOW(9, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(7, 1),
};

/* 0x8010104C in DAT/ST5CT.BIN */
FaceAnimation g_yunaBodyMotherZoneFEyeAnimations[] = {
    /* 0 */ g_yunaBodyMotherZoneFEyeAnimation0,
    /* 1 */ g_yunaBodyMotherZoneFEyeAnimation1,
    /* 2 */ g_yunaBodyMotherZoneFEyeAnimation2,
};

/* 0x800F2050 */
FaceStep g_yunaBodyStage52EyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F205C */
FaceStep g_yunaBodyStage52EyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F2068 */
FaceStep g_yunaBodyStage52EyeAnimation2[] = {
    FACE_SHOW(4, 2),
    FACE_SHOW(5, 2),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F2074 */
FaceStep g_yunaBodyStage52EyeAnimation3[] = {
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F2080 */
FaceStep g_yunaBodyStage52EyeAnimation4[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW(5, 3),
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F2090 in DAT/ST52T.BIN */
FaceAnimation g_yunaBodyStage52EyeAnimations[] = {
    /* 0 */ g_yunaBodyStage52EyeAnimation0,
    /* 1 */ g_yunaBodyStage52EyeAnimation1,
    /* 2 */ g_yunaBodyStage52EyeAnimation2,
    /* 3 */ g_yunaBodyStage52EyeAnimation3,
    /* 4 */ g_yunaBodyStage52EyeAnimation4,
};

/* 0x800F20A4 */
FaceStep g_yunaBodyStage52MouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F20C4 */
FaceStep g_yunaBodyStage52MouthAnimation1[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F20E4 */
FaceStep g_yunaBodyStage52MouthAnimation2[] = {
    FACE_SHOW(7, 4), FACE_SHOW(0, 4), FACE_SHOW(6, 4), FACE_SHOW(0, 4),
    FACE_SHOW(7, 4), FACE_SHOW(6, 4), FACE_SHOW(7, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F2104 in DAT/ST52T.BIN */
FaceAnimation g_yunaBodyStage52MouthAnimations[] = {
    /* 0 */ g_yunaBodyStage52MouthAnimation0,
    /* 1 */ g_yunaBodyStage52MouthAnimation1,
    /* 2 */ g_yunaBodyStage52MouthAnimation2,
};

/* 0x80101058 */
FaceStep g_yunaBodyMotherZoneFMouthAnimation0[] = {
    FACE_SHOW(6, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW(4, 4),
    FACE_SHOW(6, 4), FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW_LOOP(4, 4),
};

/* 0x80101078 */
FaceStep g_yunaBodyMotherZoneFMouthAnimation1[] = {
    FACE_SHOW(3, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW(1, 4),
    FACE_SHOW(3, 4), FACE_SHOW(2, 4), FACE_SHOW(3, 4), FACE_SHOW_LOOP(1, 4),
};

/* 0x80101098 */
FaceAnimation g_yunaBodyMotherZoneFMouthAnimations[] = {
    /* 0 */ g_yunaBodyMotherZoneFMouthAnimation0,
    /* 1 */ g_yunaBodyMotherZoneFMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_yuna_body_faces[] = {
    {"DAT/ST4BT.BIN", (void *)&g_yunaBodySulphurBottomDeckEyeAnimation0, sizeof(g_yunaBodySulphurBottomDeckEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaBodySulphurBottomDeckEyeAnimations, sizeof(g_yunaBodySulphurBottomDeckEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaBodySulphurBottomDeckMouthAnimation0, sizeof(g_yunaBodySulphurBottomDeckMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaBodySulphurBottomDeckMouthAnimations, sizeof(g_yunaBodySulphurBottomDeckMouthAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimation0, sizeof(g_yunaBodyStage52EyeAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimation1, sizeof(g_yunaBodyStage52EyeAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimation2, sizeof(g_yunaBodyStage52EyeAnimation2)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimation3, sizeof(g_yunaBodyStage52EyeAnimation3)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimation4, sizeof(g_yunaBodyStage52EyeAnimation4)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52EyeAnimations, sizeof(g_yunaBodyStage52EyeAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52MouthAnimation0, sizeof(g_yunaBodyStage52MouthAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52MouthAnimation1, sizeof(g_yunaBodyStage52MouthAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52MouthAnimation2, sizeof(g_yunaBodyStage52MouthAnimation2)},
    {"DAT/ST52T.BIN", (void *)&g_yunaBodyStage52MouthAnimations, sizeof(g_yunaBodyStage52MouthAnimations)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFEyeAnimation0, sizeof(g_yunaBodyMotherZoneFEyeAnimation0)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFEyeAnimation1, sizeof(g_yunaBodyMotherZoneFEyeAnimation1)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFEyeAnimation2, sizeof(g_yunaBodyMotherZoneFEyeAnimation2)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFEyeAnimations, sizeof(g_yunaBodyMotherZoneFEyeAnimations)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFMouthAnimation0, sizeof(g_yunaBodyMotherZoneFMouthAnimation0)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFMouthAnimation1, sizeof(g_yunaBodyMotherZoneFMouthAnimation1)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaBodyMotherZoneFMouthAnimations, sizeof(g_yunaBodyMotherZoneFMouthAnimations)},
    {0},
};
