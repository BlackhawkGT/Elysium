#include "face_animation.h"

/* 0x800F96E0 */
FaceStep g_seraSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F96E4 */
FaceStep g_seraSulphurBottomEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F96F0 */
FaceAnimation g_seraSulphurBottomEyeAnimations[] = {
    /* 0 */ g_seraSulphurBottomEyeAnimation0,
    /* 1 */ g_seraSulphurBottomEyeAnimation1,
};

/* 0x800F96F8 */
FaceStep g_seraSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F96FC */
FaceStep g_seraSulphurBottomMouthAnimation1[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F971C */
FaceStep g_seraSulphurBottomMouthAnimation2[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F973C */
FaceStep g_seraSulphurBottomMouthAnimation3[] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F9740 */
FaceAnimation g_seraSulphurBottomMouthAnimations[] = {
    /* 0 */ g_seraSulphurBottomMouthAnimation0,
    /* 1 */ g_seraSulphurBottomMouthAnimation1,
    /* 2 */ g_seraSulphurBottomMouthAnimation2,
    /* 3 */ g_seraSulphurBottomMouthAnimation3,
};

/* 0x800F2120 */
FaceStep g_seraAfterGeetzBattleEyeAnimation0[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F212C in DAT/ST52T.BIN */
FaceAnimation g_seraAfterGeetzBattleEyeAnimations[] = {
    /* 0 */ g_seraAfterGeetzBattleEyeAnimation0,
};

/* 0x800F2130 */
FaceStep g_seraAfterGeetzBattleMouthAnimation0[] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F2150 in DAT/ST52T.BIN */
FaceAnimation g_seraAfterGeetzBattleMouthAnimations[] = {
    /* 0 */ g_seraAfterGeetzBattleMouthAnimation0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_sera_sulphur_bottom_faces[] = {
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomEyeAnimation0, sizeof(g_seraSulphurBottomEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomEyeAnimation1, sizeof(g_seraSulphurBottomEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomEyeAnimations, sizeof(g_seraSulphurBottomEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomMouthAnimation0, sizeof(g_seraSulphurBottomMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomMouthAnimation1, sizeof(g_seraSulphurBottomMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomMouthAnimation2, sizeof(g_seraSulphurBottomMouthAnimation2)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomMouthAnimation3, sizeof(g_seraSulphurBottomMouthAnimation3)},
    {"DAT/ST4BT.BIN", (void *)&g_seraSulphurBottomMouthAnimations, sizeof(g_seraSulphurBottomMouthAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleEyeAnimation0, sizeof(g_seraAfterGeetzBattleEyeAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleEyeAnimations, sizeof(g_seraAfterGeetzBattleEyeAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleMouthAnimation0, sizeof(g_seraAfterGeetzBattleMouthAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_seraAfterGeetzBattleMouthAnimations, sizeof(g_seraAfterGeetzBattleMouthAnimations)},
    {0},
};
