#include "face_animation.h"

/* 0x800FC1D0 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerEyeAnimation0[] = {
    FACE_SHOW(21, 2),
    FACE_SHOW_STOP(22, 1),
};

/* 0x800FC1D8 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerEyeAnimation1[] = {
    FACE_SHOW(23, 2),
    FACE_SHOW(24, 2),
    FACE_SHOW_STOP(25, 1),
};

/* 0x800FC1E4 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerEyeAnimation2[] = {
    FACE_SHOW(23, 2),
    FACE_SHOW(24, 2),
    FACE_SHOW_STOP(26, 1),
};

/* 0x800FC1F0 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerEyeAnimation3[] = {
    FACE_SHOW(23, 2),
    FACE_SHOW(21, 2),
    FACE_SHOW_STOP(22, 1),
};

/* 0x800FC1FC in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerEyeAnimation4[] = {
    FACE_SHOW(23, 2),
    FACE_SHOW(24, 2),
    FACE_SHOW_STOP(27, 1),
};

/* 0x800FC208 in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1BPlayerEyeAnimations[] = {
    /* 0 */ g_mandaEvent1BPlayerEyeAnimation0,
    /* 1 */ g_mandaEvent1BPlayerEyeAnimation1,
    /* 2 */ g_mandaEvent1BPlayerEyeAnimation2,
    /* 3 */ g_mandaEvent1BPlayerEyeAnimation3,
    /* 4 */ g_mandaEvent1BPlayerEyeAnimation4,
};

/* 0x800FC21C in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerMouthAnimation0[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x800FC23C in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerMouthAnimation1[] = {
    FACE_SHOW(25, 3), FACE_SHOW(23, 3), FACE_SHOW(24, 3), FACE_SHOW(23, 3),
    FACE_SHOW(25, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x800FC25C in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerMouthAnimation2[] = {
    FACE_SHOW(28, 3), FACE_SHOW(26, 3), FACE_SHOW(27, 3), FACE_SHOW(26, 3),
    FACE_SHOW(28, 3), FACE_SHOW(27, 3), FACE_SHOW(28, 3), FACE_SHOW_LOOP(26, 3),
};

/* 0x800FC27C in DAT/ST25T.BIN */
FaceStep g_mandaEvent1BPlayerMouthAnimation3[] = {
    FACE_SHOW(31, 3), FACE_SHOW(29, 3), FACE_SHOW(30, 3), FACE_SHOW(29, 3),
    FACE_SHOW(31, 3), FACE_SHOW(30, 3), FACE_SHOW(31, 3), FACE_SHOW_LOOP(29, 3),
};

/* 0x800FC29C in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1BPlayerMouthAnimations[] = {
    /* 0 */ g_mandaEvent1BPlayerMouthAnimation0,
    /* 1 */ g_mandaEvent1BPlayerMouthAnimation1,
    /* 2 */ g_mandaEvent1BPlayerMouthAnimation2,
    /* 3 */ g_mandaEvent1BPlayerMouthAnimation3,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1b_faces[] = {
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation0, sizeof(g_mandaEvent1BPlayerEyeAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation1, sizeof(g_mandaEvent1BPlayerEyeAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation2, sizeof(g_mandaEvent1BPlayerEyeAnimation2)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation3, sizeof(g_mandaEvent1BPlayerEyeAnimation3)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation4, sizeof(g_mandaEvent1BPlayerEyeAnimation4)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimations, sizeof(g_mandaEvent1BPlayerEyeAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation0, sizeof(g_mandaEvent1BPlayerMouthAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation1, sizeof(g_mandaEvent1BPlayerMouthAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation2, sizeof(g_mandaEvent1BPlayerMouthAnimation2)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation3, sizeof(g_mandaEvent1BPlayerMouthAnimation3)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimations, sizeof(g_mandaEvent1BPlayerMouthAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation0, sizeof(g_mandaEvent1BPlayerEyeAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation1, sizeof(g_mandaEvent1BPlayerEyeAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation2, sizeof(g_mandaEvent1BPlayerEyeAnimation2)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation3, sizeof(g_mandaEvent1BPlayerEyeAnimation3)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimation4, sizeof(g_mandaEvent1BPlayerEyeAnimation4)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerEyeAnimations, sizeof(g_mandaEvent1BPlayerEyeAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation0, sizeof(g_mandaEvent1BPlayerMouthAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation1, sizeof(g_mandaEvent1BPlayerMouthAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation2, sizeof(g_mandaEvent1BPlayerMouthAnimation2)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimation3, sizeof(g_mandaEvent1BPlayerMouthAnimation3)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1BPlayerMouthAnimations, sizeof(g_mandaEvent1BPlayerMouthAnimations)},
    {0},
};
