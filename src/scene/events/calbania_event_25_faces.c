#include "face_animation.h"

/* 0x8010323C in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent25PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(27, 3),
};

/* 0x80103244 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent25PlayerEyeAnimation1[] = {
    FACE_SHOW(27, 3),
    FACE_SHOW(29, 3),
    FACE_SHOW(28, 3),
    FACE_SHOW_LOOP(27, 80),
};

/* 0x80103280 in DAT/ST3001T.BIN */
FaceAnimation g_calbaniaEvent25PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent25PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent25PlayerEyeAnimation1,
};

/* 0x80103240 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent25PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(33, 3),
};

/* 0x80103254 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent25PlayerMouthAnimation1[] = {
    FACE_SHOW(33, 9),
    FACE_SHOW(31, 3),
    FACE_SHOW(32, 13),
    FACE_SHOW_STOP(33, 3),
};

/* 0x80103264 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent25PlayerMouthAnimation2[] = {
    FACE_SHOW(33, 3), FACE_SHOW(30, 3), FACE_SHOW(32, 3),      FACE_SHOW(30, 3),
    FACE_SHOW(32, 3), FACE_SHOW(31, 3), FACE_SHOW_LOOP(32, 3),
};

/* 0x80103288 in DAT/ST3001T.BIN */
FaceAnimation g_calbaniaEvent25PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent25PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent25PlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent25PlayerMouthAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_25_faces[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimation0, sizeof(g_calbaniaEvent25PlayerEyeAnimation0)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimation1, sizeof(g_calbaniaEvent25PlayerEyeAnimation1)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimations, sizeof(g_calbaniaEvent25PlayerEyeAnimations)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation0, sizeof(g_calbaniaEvent25PlayerMouthAnimation0)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation1, sizeof(g_calbaniaEvent25PlayerMouthAnimation1)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation2, sizeof(g_calbaniaEvent25PlayerMouthAnimation2)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimations, sizeof(g_calbaniaEvent25PlayerMouthAnimations)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimation0, sizeof(g_calbaniaEvent25PlayerEyeAnimation0)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimation1, sizeof(g_calbaniaEvent25PlayerEyeAnimation1)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerEyeAnimations, sizeof(g_calbaniaEvent25PlayerEyeAnimations)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation0, sizeof(g_calbaniaEvent25PlayerMouthAnimation0)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation1, sizeof(g_calbaniaEvent25PlayerMouthAnimation1)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimation2, sizeof(g_calbaniaEvent25PlayerMouthAnimation2)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent25PlayerMouthAnimations, sizeof(g_calbaniaEvent25PlayerMouthAnimations)},
    {0},
};
