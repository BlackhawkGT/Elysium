#include "face_animation.h"

/* 0x80107BFC in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107C04 in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(21, 3),
};

/* 0x80107C28 in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerEyeAnimation2[] = {
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107C30 in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerEyeAnimation3[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x80107C3C in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerEyeAnimation4[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107C48 in DAT/ST1703T.BIN */
FaceAnimation g_ninoEvent36PlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent36PlayerEyeAnimation0,
    /* 1 */ g_ninoEvent36PlayerEyeAnimation1,
    /* 2 */ g_ninoEvent36PlayerEyeAnimation2,
    /* 3 */ g_ninoEvent36PlayerEyeAnimation3,
    /* 4 */ g_ninoEvent36PlayerEyeAnimation4,
};

/* 0x80107C00 in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80107C08 in DAT/ST17T.BIN */
FaceStep g_ninoEvent36PlayerMouthAnimation1[] = {
    FACE_SHOW(22, 3), FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3),
    FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(20, 3),
};

/* 0x80107C5C in DAT/ST1703T.BIN */
FaceAnimation g_ninoEvent36PlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent36PlayerMouthAnimation0,
    /* 1 */ g_ninoEvent36PlayerMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_36_faces[] = {
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation0, sizeof(g_ninoEvent36PlayerEyeAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation1, sizeof(g_ninoEvent36PlayerEyeAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation2, sizeof(g_ninoEvent36PlayerEyeAnimation2)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation3, sizeof(g_ninoEvent36PlayerEyeAnimation3)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation4, sizeof(g_ninoEvent36PlayerEyeAnimation4)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimations, sizeof(g_ninoEvent36PlayerEyeAnimations)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation0, sizeof(g_ninoEvent36PlayerMouthAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation1, sizeof(g_ninoEvent36PlayerMouthAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimations, sizeof(g_ninoEvent36PlayerMouthAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation0, sizeof(g_ninoEvent36PlayerEyeAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation1, sizeof(g_ninoEvent36PlayerEyeAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation2, sizeof(g_ninoEvent36PlayerEyeAnimation2)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation3, sizeof(g_ninoEvent36PlayerEyeAnimation3)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation4, sizeof(g_ninoEvent36PlayerEyeAnimation4)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimations, sizeof(g_ninoEvent36PlayerEyeAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation0, sizeof(g_ninoEvent36PlayerMouthAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation1, sizeof(g_ninoEvent36PlayerMouthAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimations, sizeof(g_ninoEvent36PlayerMouthAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation0, sizeof(g_ninoEvent36PlayerEyeAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation1, sizeof(g_ninoEvent36PlayerEyeAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation2, sizeof(g_ninoEvent36PlayerEyeAnimation2)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation3, sizeof(g_ninoEvent36PlayerEyeAnimation3)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation4, sizeof(g_ninoEvent36PlayerEyeAnimation4)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimations, sizeof(g_ninoEvent36PlayerEyeAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation0, sizeof(g_ninoEvent36PlayerMouthAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation1, sizeof(g_ninoEvent36PlayerMouthAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimations, sizeof(g_ninoEvent36PlayerMouthAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation0, sizeof(g_ninoEvent36PlayerEyeAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation1, sizeof(g_ninoEvent36PlayerEyeAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation2, sizeof(g_ninoEvent36PlayerEyeAnimation2)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation3, sizeof(g_ninoEvent36PlayerEyeAnimation3)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimation4, sizeof(g_ninoEvent36PlayerEyeAnimation4)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerEyeAnimations, sizeof(g_ninoEvent36PlayerEyeAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation0, sizeof(g_ninoEvent36PlayerMouthAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimation1, sizeof(g_ninoEvent36PlayerMouthAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_ninoEvent36PlayerMouthAnimations, sizeof(g_ninoEvent36PlayerMouthAnimations)},
    {0},
};
