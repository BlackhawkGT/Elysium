#include "face_animation.h"

/* 0x801071BC in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x801071C4 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation1[] = {
    FACE_SHOW(6, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3),
    FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW_LOOP(4, 3),
};

/* 0x801071E4 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation2[] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),
    FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x801071C0 in DAT/ST17T.BIN */
FaceStep g_johnnyEyeAnimation3[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107204 in DAT/ST1703T.BIN */
FaceAnimation g_johnnyEyeAnimations[] = {
    /* 0 */ g_johnnyEyeAnimation0,
    /* 1 */ g_johnnyEyeAnimation1,
    /* 2 */ g_johnnyEyeAnimation2,
    /* 3 */ g_johnnyEyeAnimation3,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_faces[] = {
    {"DAT/ST1703T.BIN", (void *)&g_johnnyEyeAnimation0, sizeof(g_johnnyEyeAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_johnnyEyeAnimation1, sizeof(g_johnnyEyeAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_johnnyEyeAnimation2, sizeof(g_johnnyEyeAnimation2)},
    {"DAT/ST1703T.BIN", (void *)&g_johnnyEyeAnimation3, sizeof(g_johnnyEyeAnimation3)},
    {"DAT/ST1703T.BIN", (void *)&g_johnnyEyeAnimations, sizeof(g_johnnyEyeAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyEyeAnimation0, sizeof(g_johnnyEyeAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyEyeAnimation1, sizeof(g_johnnyEyeAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyEyeAnimation2, sizeof(g_johnnyEyeAnimation2)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyEyeAnimation3, sizeof(g_johnnyEyeAnimation3)},
    {"DAT/ST1704T.BIN", (void *)&g_johnnyEyeAnimations, sizeof(g_johnnyEyeAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyEyeAnimation0, sizeof(g_johnnyEyeAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyEyeAnimation1, sizeof(g_johnnyEyeAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyEyeAnimation2, sizeof(g_johnnyEyeAnimation2)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyEyeAnimation3, sizeof(g_johnnyEyeAnimation3)},
    {"DAT/ST1706T.BIN", (void *)&g_johnnyEyeAnimations, sizeof(g_johnnyEyeAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyEyeAnimation0, sizeof(g_johnnyEyeAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyEyeAnimation1, sizeof(g_johnnyEyeAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyEyeAnimation2, sizeof(g_johnnyEyeAnimation2)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyEyeAnimation3, sizeof(g_johnnyEyeAnimation3)},
    {"DAT/ST17T.BIN", (void *)&g_johnnyEyeAnimations, sizeof(g_johnnyEyeAnimations)},
    {0},
};
