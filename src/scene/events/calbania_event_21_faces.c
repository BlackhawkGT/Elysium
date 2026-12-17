#include "face_animation.h"

/* 0x80102CB8 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent21PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80102CC0 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent21PlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(20, 3),
};

/* 0x80102CD4 in DAT/ST3001T.BIN */
FaceAnimation g_calbaniaEvent21PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent21PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent21PlayerEyeAnimation1,
};

/* 0x80102CBC in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent21PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80102CD0 in DAT/ST30T.BIN */
FaceStep g_calbaniaEvent21PlayerMouthAnimation1[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80102CDC in DAT/ST3001T.BIN */
FaceAnimation g_calbaniaEvent21PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent21PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent21PlayerMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_21_faces[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimation0, sizeof(g_calbaniaEvent21PlayerEyeAnimation0)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimation1, sizeof(g_calbaniaEvent21PlayerEyeAnimation1)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimations, sizeof(g_calbaniaEvent21PlayerEyeAnimations)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimation0, sizeof(g_calbaniaEvent21PlayerMouthAnimation0)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimation1, sizeof(g_calbaniaEvent21PlayerMouthAnimation1)},
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimations, sizeof(g_calbaniaEvent21PlayerMouthAnimations)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimation0, sizeof(g_calbaniaEvent21PlayerEyeAnimation0)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimation1, sizeof(g_calbaniaEvent21PlayerEyeAnimation1)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerEyeAnimations, sizeof(g_calbaniaEvent21PlayerEyeAnimations)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimation0, sizeof(g_calbaniaEvent21PlayerMouthAnimation0)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimation1, sizeof(g_calbaniaEvent21PlayerMouthAnimation1)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21PlayerMouthAnimations, sizeof(g_calbaniaEvent21PlayerMouthAnimations)},
    {0},
};
