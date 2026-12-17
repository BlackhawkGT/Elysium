#include "face_animation.h"

/* 0x801086D0 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x801086D4 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x801086E4 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerEyeAnimation2[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(24, 3),
};

/* 0x80108738 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1DPlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent1DPlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent1DPlayerEyeAnimation1,
    /* 2 */ g_calbaniaEvent1DPlayerEyeAnimation2,
};

/* 0x801086F4 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x801086F8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerMouthAnimation1[] = {
    FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(20, 3), FACE_SHOW(22, 3),
    FACE_SHOW(20, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW_LOOP(21, 3),
};

/* 0x80108718 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1DPlayerMouthAnimation2[] = {
    FACE_SHOW(20, 3), FACE_SHOW(23, 3), FACE_SHOW(20, 3), FACE_SHOW(24, 3),
    FACE_SHOW(20, 3), FACE_SHOW(23, 3), FACE_SHOW(24, 3), FACE_SHOW_LOOP(23, 3),
};

/* 0x80108744 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1DPlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent1DPlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent1DPlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent1DPlayerMouthAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1d_faces[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation0, sizeof(g_calbaniaEvent1DPlayerEyeAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation1, sizeof(g_calbaniaEvent1DPlayerEyeAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation2, sizeof(g_calbaniaEvent1DPlayerEyeAnimation2)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimations, sizeof(g_calbaniaEvent1DPlayerEyeAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation0, sizeof(g_calbaniaEvent1DPlayerMouthAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation1, sizeof(g_calbaniaEvent1DPlayerMouthAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation2, sizeof(g_calbaniaEvent1DPlayerMouthAnimation2)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimations, sizeof(g_calbaniaEvent1DPlayerMouthAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation0, sizeof(g_calbaniaEvent1DPlayerEyeAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation1, sizeof(g_calbaniaEvent1DPlayerEyeAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation2, sizeof(g_calbaniaEvent1DPlayerEyeAnimation2)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimations, sizeof(g_calbaniaEvent1DPlayerEyeAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation0, sizeof(g_calbaniaEvent1DPlayerMouthAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation1, sizeof(g_calbaniaEvent1DPlayerMouthAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation2, sizeof(g_calbaniaEvent1DPlayerMouthAnimation2)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimations, sizeof(g_calbaniaEvent1DPlayerMouthAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation0, sizeof(g_calbaniaEvent1DPlayerEyeAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation1, sizeof(g_calbaniaEvent1DPlayerEyeAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimation2, sizeof(g_calbaniaEvent1DPlayerEyeAnimation2)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerEyeAnimations, sizeof(g_calbaniaEvent1DPlayerEyeAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation0, sizeof(g_calbaniaEvent1DPlayerMouthAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation1, sizeof(g_calbaniaEvent1DPlayerMouthAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimation2, sizeof(g_calbaniaEvent1DPlayerMouthAnimation2)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DPlayerMouthAnimations, sizeof(g_calbaniaEvent1DPlayerMouthAnimations)},
    {0},
};
