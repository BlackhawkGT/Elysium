#include "face_animation.h"

/* 0x800FA6A4 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent15PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA6A8 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent15PlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800FA6C4 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent15PlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent15PlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent15PlayerEyeAnimation1,
};

/* 0x800FA6CC in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent15PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA6D0 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent15PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800FA6E0 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent15PlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent15PlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent15PlayerMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_15_faces[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent15PlayerEyeAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent15PlayerEyeAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimations, sizeof(g_ninoRuinsEvent15PlayerEyeAnimations)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent15PlayerMouthAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent15PlayerMouthAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimations, sizeof(g_ninoRuinsEvent15PlayerMouthAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent15PlayerEyeAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent15PlayerEyeAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerEyeAnimations, sizeof(g_ninoRuinsEvent15PlayerEyeAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent15PlayerMouthAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent15PlayerMouthAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent15PlayerMouthAnimations, sizeof(g_ninoRuinsEvent15PlayerMouthAnimations)},
    {0},
};
