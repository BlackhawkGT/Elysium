#include "face_animation.h"

/* 0x801089C8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x801089CC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation1[] = {
    FACE_SHOW(27, 3),
    FACE_SHOW(28, 3),
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089D8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation2[] = {
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089DC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation3[] = {
    FACE_SHOW(31, 3),
    FACE_SHOW(34, 3),
    FACE_SHOW_STOP(30, 3),
};

/* 0x801089E8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerEyeAnimation4[] = {
    FACE_SHOW(31, 3),
    FACE_SHOW(32, 3),
    FACE_SHOW_STOP(33, 3),
};

/* 0x80108A24 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1FPlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent1FPlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent1FPlayerEyeAnimation1,
    /* 2 */ g_calbaniaEvent1FPlayerEyeAnimation2,
    /* 3 */ g_calbaniaEvent1FPlayerEyeAnimation3,
    /* 4 */ g_calbaniaEvent1FPlayerEyeAnimation4,
};

/* 0x801089F4 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(29, 3),
};

/* 0x801089F8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation1[] = {
    FACE_SHOW(29, 3),
    FACE_SHOW_STOP(30, 6),
};

/* 0x80108A00 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation2[] = {
    FACE_SHOW(21, 3), FACE_SHOW(30, 3), FACE_SHOW(22, 3), FACE_SHOW(30, 3),
    FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3), FACE_SHOW_LOOP(30, 3),
};

/* 0x80108A20 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent1FPlayerMouthAnimation3[] = {
    FACE_SHOW_STOP(30, 3),
};

/* 0x80108A38 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent1FPlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent1FPlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent1FPlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent1FPlayerMouthAnimation2,
    /* 3 */ g_calbaniaEvent1FPlayerMouthAnimation3,
};

/* 0x80108BA8 in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108BAC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerEyeAnimation1[] = {
    FACE_SHOW(20, 3),
    FACE_SHOW(22, 3),
    FACE_SHOW(21, 3),
    FACE_SHOW_STOP(25, 3),
};

/* 0x80108BC0 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent20PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent20PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent20PlayerEyeAnimation1,
};

/* 0x80108BBC in DAT/ST1FT.BIN */
FaceStep g_calbaniaEvent20PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x80108BC8 in DAT/ST1F01T.BIN */
FaceAnimation g_calbaniaEvent20PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent20PlayerMouthAnimation0,
};

/* 0x800FA898 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x800FA8A0 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x800FA8A8 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation2[] = {
    FACE_SHOW(26, 3),
    FACE_SHOW(25, 3),
    FACE_SHOW_LOOP(24, 70),
};

/* 0x800FA8F8 */
FaceStep g_calbaniaEvent24PlayerEyeAnimation3[] = {
    FACE_SHOW_STOP(27, 70),
};

/* 0x800FA92C in DAT/ST31T.BIN */
FaceAnimation g_calbaniaEvent24PlayerEyeAnimations[] = {
    /* 0 */ g_calbaniaEvent24PlayerEyeAnimation0,
    /* 1 */ g_calbaniaEvent24PlayerEyeAnimation1,
    /* 2 */ g_calbaniaEvent24PlayerEyeAnimation2,
    /* 3 */ g_calbaniaEvent24PlayerEyeAnimation3,
};

/* 0x800FA89C */
FaceStep g_calbaniaEvent24PlayerMouthAnimation0[] = {
    FACE_SHOW_STOP(20, 3),
};

/* 0x800FA8A4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation1[] = {
    FACE_SHOW_STOP(24, 3),
};

/* 0x800FA8B4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation2[] = {
    FACE_SHOW(26, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_LOOP(24, 3),
};

/* 0x800FA8D4 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation3[] = {
    FACE_SHOW(25, 2), FACE_SHOW(26, 4), FACE_SHOW(24, 8), FACE_SHOW(25, 3),          FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_JUMP(24, 3, -5),
};

/* 0x800FA8FC */
FaceStep g_calbaniaEvent24PlayerMouthAnimation4[] = {
    FACE_SHOW_STOP(21, 3),
};

/* 0x800FA900 */
FaceStep g_calbaniaEvent24PlayerMouthAnimation5[] = {
    FACE_SHOW(27, 8), FACE_SHOW(29, 3), FACE_SHOW(27, 8), FACE_SHOW(29, 3), FACE_SHOW(27, 3),      FACE_SHOW(28, 3),
    FACE_SHOW(27, 3), FACE_SHOW(29, 3), FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW_STOP(27, 3),
};

/* 0x800FA93C in DAT/ST31T.BIN */
FaceAnimation g_calbaniaEvent24PlayerMouthAnimations[] = {
    /* 0 */ g_calbaniaEvent24PlayerMouthAnimation0,
    /* 1 */ g_calbaniaEvent24PlayerMouthAnimation1,
    /* 2 */ g_calbaniaEvent24PlayerMouthAnimation2,
    /* 3 */ g_calbaniaEvent24PlayerMouthAnimation3,
    /* 4 */ g_calbaniaEvent24PlayerMouthAnimation4,
    /* 5 */ g_calbaniaEvent24PlayerMouthAnimation5,
};

/* 0x800FC614 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerEyeAnimation0[] = {
    FACE_SHOW(21, 2),
    FACE_SHOW(22, 2),
    FACE_SHOW_STOP(23, 1),
};

/* 0x800FC620 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerEyeAnimation1[] = {
    FACE_SHOW(25, 2),
    FACE_SHOW(22, 2),
    FACE_SHOW_STOP(24, 1),
};

/* 0x800FC62C in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1CPlayerEyeAnimations[] = {
    /* 0 */ g_mandaEvent1CPlayerEyeAnimation0,
    /* 1 */ g_mandaEvent1CPlayerEyeAnimation1,
};

/* 0x800FC634 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation0[] = {
    FACE_SHOW(23, 3), FACE_SHOW(21, 3), FACE_SHOW(22, 3), FACE_SHOW(21, 3),
    FACE_SHOW(23, 3), FACE_SHOW(22, 3), FACE_SHOW(23, 3), FACE_SHOW_LOOP(21, 3),
};

/* 0x800FC654 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation1[] = {
    FACE_SHOW(26, 3), FACE_SHOW(24, 3), FACE_SHOW(25, 3), FACE_SHOW(24, 3),
    FACE_SHOW(26, 3), FACE_SHOW(25, 3), FACE_SHOW(26, 3), FACE_SHOW_LOOP(24, 3),
};

/* 0x800FC674 in DAT/ST25T.BIN */
FaceStep g_mandaEvent1CPlayerMouthAnimation2[] = {
    FACE_SHOW(29, 3), FACE_SHOW(27, 3), FACE_SHOW(28, 3), FACE_SHOW(27, 3),
    FACE_SHOW(29, 3), FACE_SHOW(28, 3), FACE_SHOW(29, 3), FACE_SHOW_LOOP(27, 3),
};

/* 0x800FC694 in DAT/ST2502T.BIN */
FaceAnimation g_mandaEvent1CPlayerMouthAnimations[] = {
    /* 0 */ g_mandaEvent1CPlayerMouthAnimation0,
    /* 1 */ g_mandaEvent1CPlayerMouthAnimation1,
    /* 2 */ g_mandaEvent1CPlayerMouthAnimation2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_manda_event_1c_2_faces[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation0, sizeof(g_calbaniaEvent1FPlayerEyeAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation1, sizeof(g_calbaniaEvent1FPlayerEyeAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation2, sizeof(g_calbaniaEvent1FPlayerEyeAnimation2)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation3, sizeof(g_calbaniaEvent1FPlayerEyeAnimation3)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation4, sizeof(g_calbaniaEvent1FPlayerEyeAnimation4)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimations, sizeof(g_calbaniaEvent1FPlayerEyeAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation0, sizeof(g_calbaniaEvent1FPlayerMouthAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation1, sizeof(g_calbaniaEvent1FPlayerMouthAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation2, sizeof(g_calbaniaEvent1FPlayerMouthAnimation2)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation3, sizeof(g_calbaniaEvent1FPlayerMouthAnimation3)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimations, sizeof(g_calbaniaEvent1FPlayerMouthAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation0, sizeof(g_calbaniaEvent20PlayerEyeAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation1, sizeof(g_calbaniaEvent20PlayerEyeAnimation1)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimations, sizeof(g_calbaniaEvent20PlayerEyeAnimations)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimation0, sizeof(g_calbaniaEvent20PlayerMouthAnimation0)},
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimations, sizeof(g_calbaniaEvent20PlayerMouthAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation0, sizeof(g_calbaniaEvent1FPlayerEyeAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation1, sizeof(g_calbaniaEvent1FPlayerEyeAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation2, sizeof(g_calbaniaEvent1FPlayerEyeAnimation2)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation3, sizeof(g_calbaniaEvent1FPlayerEyeAnimation3)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation4, sizeof(g_calbaniaEvent1FPlayerEyeAnimation4)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimations, sizeof(g_calbaniaEvent1FPlayerEyeAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation0, sizeof(g_calbaniaEvent1FPlayerMouthAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation1, sizeof(g_calbaniaEvent1FPlayerMouthAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation2, sizeof(g_calbaniaEvent1FPlayerMouthAnimation2)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation3, sizeof(g_calbaniaEvent1FPlayerMouthAnimation3)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimations, sizeof(g_calbaniaEvent1FPlayerMouthAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation0, sizeof(g_calbaniaEvent20PlayerEyeAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation1, sizeof(g_calbaniaEvent20PlayerEyeAnimation1)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimations, sizeof(g_calbaniaEvent20PlayerEyeAnimations)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimation0, sizeof(g_calbaniaEvent20PlayerMouthAnimation0)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimations, sizeof(g_calbaniaEvent20PlayerMouthAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation0, sizeof(g_calbaniaEvent1FPlayerEyeAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation1, sizeof(g_calbaniaEvent1FPlayerEyeAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation2, sizeof(g_calbaniaEvent1FPlayerEyeAnimation2)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation3, sizeof(g_calbaniaEvent1FPlayerEyeAnimation3)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimation4, sizeof(g_calbaniaEvent1FPlayerEyeAnimation4)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerEyeAnimations, sizeof(g_calbaniaEvent1FPlayerEyeAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation0, sizeof(g_calbaniaEvent1FPlayerMouthAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation1, sizeof(g_calbaniaEvent1FPlayerMouthAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation2, sizeof(g_calbaniaEvent1FPlayerMouthAnimation2)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimation3, sizeof(g_calbaniaEvent1FPlayerMouthAnimation3)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FPlayerMouthAnimations, sizeof(g_calbaniaEvent1FPlayerMouthAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation0, sizeof(g_calbaniaEvent20PlayerEyeAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimation1, sizeof(g_calbaniaEvent20PlayerEyeAnimation1)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20PlayerEyeAnimations, sizeof(g_calbaniaEvent20PlayerEyeAnimations)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimation0, sizeof(g_calbaniaEvent20PlayerMouthAnimation0)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20PlayerMouthAnimations, sizeof(g_calbaniaEvent20PlayerMouthAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimation0, sizeof(g_mandaEvent1CPlayerEyeAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimation1, sizeof(g_mandaEvent1CPlayerEyeAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimations, sizeof(g_mandaEvent1CPlayerEyeAnimations)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation0, sizeof(g_mandaEvent1CPlayerMouthAnimation0)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation1, sizeof(g_mandaEvent1CPlayerMouthAnimation1)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation2, sizeof(g_mandaEvent1CPlayerMouthAnimation2)},
    {"DAT/ST2502T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimations, sizeof(g_mandaEvent1CPlayerMouthAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimation0, sizeof(g_mandaEvent1CPlayerEyeAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimation1, sizeof(g_mandaEvent1CPlayerEyeAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerEyeAnimations, sizeof(g_mandaEvent1CPlayerEyeAnimations)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation0, sizeof(g_mandaEvent1CPlayerMouthAnimation0)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation1, sizeof(g_mandaEvent1CPlayerMouthAnimation1)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimation2, sizeof(g_mandaEvent1CPlayerMouthAnimation2)},
    {"DAT/ST25T.BIN", (void *)&g_mandaEvent1CPlayerMouthAnimations, sizeof(g_mandaEvent1CPlayerMouthAnimations)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerEyeAnimation0, sizeof(g_calbaniaEvent24PlayerEyeAnimation0)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerEyeAnimation1, sizeof(g_calbaniaEvent24PlayerEyeAnimation1)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerEyeAnimation2, sizeof(g_calbaniaEvent24PlayerEyeAnimation2)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerEyeAnimation3, sizeof(g_calbaniaEvent24PlayerEyeAnimation3)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerEyeAnimations, sizeof(g_calbaniaEvent24PlayerEyeAnimations)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation0, sizeof(g_calbaniaEvent24PlayerMouthAnimation0)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation1, sizeof(g_calbaniaEvent24PlayerMouthAnimation1)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation2, sizeof(g_calbaniaEvent24PlayerMouthAnimation2)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation3, sizeof(g_calbaniaEvent24PlayerMouthAnimation3)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation4, sizeof(g_calbaniaEvent24PlayerMouthAnimation4)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimation5, sizeof(g_calbaniaEvent24PlayerMouthAnimation5)},
    {"DAT/ST31T.BIN", (void *)&g_calbaniaEvent24PlayerMouthAnimations, sizeof(g_calbaniaEvent24PlayerMouthAnimations)},
    {0},
};
