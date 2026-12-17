#include "face_animation.h"

/* 0x80108574 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x8010857C in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(26, 3),
};

/* 0x80108584 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerEyeAnimation2[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(24, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x801085B4 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3BPlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent3BPlayerEyeAnimation0,
    /* 1 */ g_ninoEvent3BPlayerEyeAnimation1,
    /* 2 */ g_ninoEvent3BPlayerEyeAnimation2,
};

/* 0x80108578 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x80108580 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerMouthAnimation1[] = {
    FACE_SHOW_STOP(26, 3),
};

/* 0x80108590 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(25, 3),
};

/* 0x80108594 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3BPlayerMouthAnimation3[] = {
    FACE_SHOW(28, 3), FACE_SHOW(26, 3), FACE_SHOW(27, 3), FACE_SHOW(26, 3),
    FACE_SHOW(28, 3), FACE_SHOW(27, 3), FACE_SHOW(28, 3), FACE_SHOW_LOOP(26, 3),
};

/* 0x801085C0 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3BPlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent3BPlayerMouthAnimation0,
    /* 1 */ g_ninoEvent3BPlayerMouthAnimation1,
    /* 2 */ g_ninoEvent3BPlayerMouthAnimation2,
    /* 3 */ g_ninoEvent3BPlayerMouthAnimation3,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3b_faces[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation0, sizeof(g_ninoEvent3BPlayerEyeAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation1, sizeof(g_ninoEvent3BPlayerEyeAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation2, sizeof(g_ninoEvent3BPlayerEyeAnimation2)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimations, sizeof(g_ninoEvent3BPlayerEyeAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation0, sizeof(g_ninoEvent3BPlayerMouthAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation1, sizeof(g_ninoEvent3BPlayerMouthAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation2, sizeof(g_ninoEvent3BPlayerMouthAnimation2)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation3, sizeof(g_ninoEvent3BPlayerMouthAnimation3)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimations, sizeof(g_ninoEvent3BPlayerMouthAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation0, sizeof(g_ninoEvent3BPlayerEyeAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation1, sizeof(g_ninoEvent3BPlayerEyeAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation2, sizeof(g_ninoEvent3BPlayerEyeAnimation2)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimations, sizeof(g_ninoEvent3BPlayerEyeAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation0, sizeof(g_ninoEvent3BPlayerMouthAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation1, sizeof(g_ninoEvent3BPlayerMouthAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation2, sizeof(g_ninoEvent3BPlayerMouthAnimation2)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation3, sizeof(g_ninoEvent3BPlayerMouthAnimation3)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimations, sizeof(g_ninoEvent3BPlayerMouthAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation0, sizeof(g_ninoEvent3BPlayerEyeAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation1, sizeof(g_ninoEvent3BPlayerEyeAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimation2, sizeof(g_ninoEvent3BPlayerEyeAnimation2)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerEyeAnimations, sizeof(g_ninoEvent3BPlayerEyeAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation0, sizeof(g_ninoEvent3BPlayerMouthAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation1, sizeof(g_ninoEvent3BPlayerMouthAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation2, sizeof(g_ninoEvent3BPlayerMouthAnimation2)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimation3, sizeof(g_ninoEvent3BPlayerMouthAnimation3)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BPlayerMouthAnimations, sizeof(g_ninoEvent3BPlayerMouthAnimations)},
    {0},
};
