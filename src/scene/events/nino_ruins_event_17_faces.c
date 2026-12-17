#include "face_animation.h"

/* 0x800FA904 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent17PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA908 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent17PlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800FA924 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent17PlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent17PlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent17PlayerEyeAnimation1,
};

/* 0x800FA92C in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent17PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FA930 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent17PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800FA940 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent17PlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent17PlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent17PlayerMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_17_faces[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent17PlayerEyeAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent17PlayerEyeAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimations, sizeof(g_ninoRuinsEvent17PlayerEyeAnimations)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent17PlayerMouthAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent17PlayerMouthAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimations, sizeof(g_ninoRuinsEvent17PlayerMouthAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent17PlayerEyeAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent17PlayerEyeAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerEyeAnimations, sizeof(g_ninoRuinsEvent17PlayerEyeAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent17PlayerMouthAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent17PlayerMouthAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent17PlayerMouthAnimations, sizeof(g_ninoRuinsEvent17PlayerMouthAnimations)},
    {0},
};
