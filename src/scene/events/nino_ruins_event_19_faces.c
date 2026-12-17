#include "face_animation.h"

/* 0x800FAAC4 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FAAC8 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerEyeAnimation1[] = {
    FACE_SHOW(0, 12), FACE_SHOW(2, 1), FACE_SHOW(1, 1),       FACE_SHOW(0, 20),
    FACE_SHOW(2, 1),  FACE_SHOW(1, 1), FACE_SHOW_LOOP(0, 24),
};

/* 0x800FAAE4 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent19PlayerEyeAnimations[] = {
    /* 0 */ g_ninoRuinsEvent19PlayerEyeAnimation0,
    /* 1 */ g_ninoRuinsEvent19PlayerEyeAnimation1,
};

/* 0x800FAAEC in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800FAAF0 in DAT/ST35T.BIN */
FaceStep g_ninoRuinsEvent19PlayerMouthAnimation1[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_LOOP(1, 2),
};

/* 0x800FAB00 in DAT/ST3501T.BIN */
FaceAnimation g_ninoRuinsEvent19PlayerMouthAnimations[] = {
    /* 0 */ g_ninoRuinsEvent19PlayerMouthAnimation0,
    /* 1 */ g_ninoRuinsEvent19PlayerMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_19_faces[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent19PlayerEyeAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent19PlayerEyeAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimations, sizeof(g_ninoRuinsEvent19PlayerEyeAnimations)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent19PlayerMouthAnimation0)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent19PlayerMouthAnimation1)},
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimations, sizeof(g_ninoRuinsEvent19PlayerMouthAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimation0, sizeof(g_ninoRuinsEvent19PlayerEyeAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimation1, sizeof(g_ninoRuinsEvent19PlayerEyeAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerEyeAnimations, sizeof(g_ninoRuinsEvent19PlayerEyeAnimations)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimation0, sizeof(g_ninoRuinsEvent19PlayerMouthAnimation0)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimation1, sizeof(g_ninoRuinsEvent19PlayerMouthAnimation1)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19PlayerMouthAnimations, sizeof(g_ninoRuinsEvent19PlayerMouthAnimations)},
    {0},
};
