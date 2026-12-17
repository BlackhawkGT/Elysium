#include "face_animation.h"

/* 0x80108280 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108288 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerEyeAnimation1[] = {
    FACE_SHOW(21, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW_STOP(23, 3),
};

/* 0x801082B8 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3APlayerEyeAnimations[] = {
    /* 0 */ g_ninoEvent3APlayerEyeAnimation0,
    /* 1 */ g_ninoEvent3APlayerEyeAnimation1,
};

/* 0x80108284 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108294 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation1[] = {
    FACE_SHOW(23, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3),
    FACE_SHOW(23, 3), FACE_SHOW(22, 3), FACE_SHOW(23, 3), FACE_SHOW_LOOP(21, 3),
};

/* 0x801082B4 in DAT/ST18T.BIN */
FaceStep g_ninoEvent3APlayerMouthAnimation2[] = {
    FACE_SHOW_STOP(21, 3),
};

/* 0x801082C0 in DAT/ST1802T.BIN */
FaceAnimation g_ninoEvent3APlayerMouthAnimations[] = {
    /* 0 */ g_ninoEvent3APlayerMouthAnimation0,
    /* 1 */ g_ninoEvent3APlayerMouthAnimation1,
    /* 2 */ g_ninoEvent3APlayerMouthAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3a_faces[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation0, sizeof(g_ninoEvent3APlayerEyeAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation1, sizeof(g_ninoEvent3APlayerEyeAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimations, sizeof(g_ninoEvent3APlayerEyeAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation0, sizeof(g_ninoEvent3APlayerMouthAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation1, sizeof(g_ninoEvent3APlayerMouthAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation2, sizeof(g_ninoEvent3APlayerMouthAnimation2)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimations, sizeof(g_ninoEvent3APlayerMouthAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation0, sizeof(g_ninoEvent3APlayerEyeAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation1, sizeof(g_ninoEvent3APlayerEyeAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimations, sizeof(g_ninoEvent3APlayerEyeAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation0, sizeof(g_ninoEvent3APlayerMouthAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation1, sizeof(g_ninoEvent3APlayerMouthAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation2, sizeof(g_ninoEvent3APlayerMouthAnimation2)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimations, sizeof(g_ninoEvent3APlayerMouthAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation0, sizeof(g_ninoEvent3APlayerEyeAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimation1, sizeof(g_ninoEvent3APlayerEyeAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerEyeAnimations, sizeof(g_ninoEvent3APlayerEyeAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation0, sizeof(g_ninoEvent3APlayerMouthAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation1, sizeof(g_ninoEvent3APlayerMouthAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimation2, sizeof(g_ninoEvent3APlayerMouthAnimation2)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3APlayerMouthAnimations, sizeof(g_ninoEvent3APlayerMouthAnimations)},
    {0},
};
