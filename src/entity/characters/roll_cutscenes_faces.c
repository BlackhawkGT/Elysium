#include "face_animation.h"
#include "game_globals.h"

extern FaceStep g_rollFlutterBeforeElysiumEyeAnimation0[1];
extern FaceStep g_rollFlutterBeforeElysiumMouthAnimation0[8];

/* 0x800ED880 in DAT/ST39T.BIN */
FaceAnimation g_rollFlutterBeforeElysiumEyeAnimations[1] = {
    g_rollFlutterBeforeElysiumEyeAnimation0,
};

/* 0x800ED8A4 in DAT/ST39T.BIN */
FaceAnimation g_rollFlutterBeforeElysiumMouthAnimations[1] = {
    g_rollFlutterBeforeElysiumMouthAnimation0,
};

extern FaceStep g_rollAfterGeetzBattleEyeAnimation0[];
extern FaceStep g_rollAfterGeetzBattleEyeAnimation1[];
extern FaceStep g_rollAfterGeetzBattleEyeAnimation2[];
extern FaceStep g_rollAfterGeetzBattleEyeAnimation3[];
extern FaceStep g_rollNinoRoofSceneEyeAnimation0[];
extern FaceStep g_rollNinoRoofSceneEyeAnimation1[];
extern FaceStep g_rollNinoRoofSceneMouthAnimation0[];
extern FaceStep g_rollNinoRoofSceneMouthAnimation1[];
extern FaceStep g_rollNinoRoofSceneMouthAnimation2[];
extern FaceStep g_rollNinoRoofSceneMouthAnimation3[];

/* 0x80106BDC in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80106BE4 in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneEyeAnimation1[] = {
    FACE_SHOW_STOP(5, 3),
};

/* 0x80106BEC in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneEyeAnimation2[] = {
    FACE_SHOW(6, 3),
    FACE_SHOW(7, 3),
    FACE_SHOW_STOP(8, 3),
};

/* 0x80106C1C in DAT/ST1703T.BIN */
FaceAnimation g_rollFlyingShipDockSceneEyeAnimations[] = {
    /* 0 */ g_rollFlyingShipDockSceneEyeAnimation0,
    /* 1 */ g_rollFlyingShipDockSceneEyeAnimation1,
    /* 2 */ g_rollFlyingShipDockSceneEyeAnimation2,
};

/* 0x80106BE0 in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80106BE8 in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneMouthAnimation1[] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x80106BF8 in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneMouthAnimation2[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x80106C18 in DAT/ST17T.BIN */
FaceStep g_rollFlyingShipDockSceneMouthAnimation3[] = {
    FACE_SHOW_LOOP(3, 3),
};

/* 0x80106C28 in DAT/ST1703T.BIN */
FaceAnimation g_rollFlyingShipDockSceneMouthAnimations[] = {
    /* 0 */ g_rollFlyingShipDockSceneMouthAnimation0,
    /* 1 */ g_rollFlyingShipDockSceneMouthAnimation1,
    /* 2 */ g_rollFlyingShipDockSceneMouthAnimation2,
    /* 3 */ g_rollFlyingShipDockSceneMouthAnimation3,
};

/* 0x800F1CF8 in DAT/ST52T.BIN */
FaceAnimation g_rollAfterGeetzBattleEyeAnimations[] = {
    /* 0 */ g_rollAfterGeetzBattleEyeAnimation0,
    /* 1 */ g_rollAfterGeetzBattleEyeAnimation1,
    /* 2 */ g_rollAfterGeetzBattleEyeAnimation2,
    /* 3 */ g_rollAfterGeetzBattleEyeAnimation3,
};

/* 0x800F1D08 */
FaceStep g_rollAfterGeetzBattleMouthAnimation0[] = {
    FACE_SHOW(2, 4),
    FACE_SHOW(0, 4),
    FACE_SHOW(1, 4),
    FACE_SHOW_STOP(0, 4),
};

/* 0x800F1D18 */
FaceStep g_rollAfterGeetzBattleMouthAnimation1[] = {
    FACE_SHOW(5, 4),
    FACE_SHOW(3, 4),
    FACE_SHOW(4, 4),
    FACE_SHOW_STOP(3, 4),
};

/* 0x800F1D28 */
FaceStep g_rollAfterGeetzBattleMouthAnimation2[] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F1D48 */
FaceStep g_rollAfterGeetzBattleMouthAnimation3[] = {
    FACE_SHOW(6, 4),
    FACE_SHOW(3, 4),
    FACE_SHOW(5, 4),
    FACE_SHOW_STOP(3, 4),
};

/* 0x800F1D58 */
FaceStep g_rollAfterGeetzBattleMouthAnimation4[] = {
    FACE_SHOW(6, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(6, 4), FACE_SHOW(4, 4), FACE_SHOW(6, 4), FACE_SHOW_LOOP(3, 4),
};

/* 0x800F1D78 in DAT/ST52T.BIN */
FaceAnimation g_rollAfterGeetzBattleMouthAnimations[] = {
    /* 0 */ g_rollAfterGeetzBattleMouthAnimation0,
    /* 1 */ g_rollAfterGeetzBattleMouthAnimation1,
    /* 2 */ g_rollAfterGeetzBattleMouthAnimation2,
    /* 3 */ g_rollAfterGeetzBattleMouthAnimation3,
    /* 4 */ g_rollAfterGeetzBattleMouthAnimation4,
};

/* 0x800F25EC */
FaceStep g_rollNinoArrivalEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F25F4 */
FaceStep g_rollNinoArrivalEyeAnimation1[] = {
    FACE_SHOW(1, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(3, 2),
};

/* 0x800F2604 */
FaceStep g_rollNinoArrivalEyeAnimation2[] = {
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F260C in DAT/ST46T.BIN */
FaceAnimation g_rollNinoArrivalEyeAnimations[] = {
    /* 0 */ g_rollNinoArrivalEyeAnimation0,
    /* 1 */ g_rollNinoArrivalEyeAnimation1,
    /* 2 */ g_rollNinoArrivalEyeAnimation2,
};

/* 0x800F25F0 */
FaceStep g_rollNinoArrivalMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x800F2600 */
FaceStep g_rollNinoArrivalMouthAnimation1[] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x800F2608 */
FaceStep g_rollNinoArrivalMouthAnimation2[] = {
    FACE_SHOW_STOP(2, 3),
};

/* 0x800F2618 in DAT/ST46T.BIN */
FaceAnimation g_rollNinoArrivalMouthAnimations[] = {
    /* 0 */ g_rollNinoArrivalMouthAnimation0,
    /* 1 */ g_rollNinoArrivalMouthAnimation1,
    /* 2 */ g_rollNinoArrivalMouthAnimation2,
};

/* 0x801072D8 in DAT/ST1802T.BIN */
FaceAnimation g_rollNinoRoofSceneEyeAnimations[] = {
    /* 0 */ g_rollNinoRoofSceneEyeAnimation0,
    /* 1 */ g_rollNinoRoofSceneEyeAnimation1,
};

/* 0x801072E0 in DAT/ST1802T.BIN */
FaceAnimation g_rollNinoRoofSceneMouthAnimations[] = {
    /* 0 */ g_rollNinoRoofSceneMouthAnimation0,
    /* 1 */ g_rollNinoRoofSceneMouthAnimation1,
    /* 2 */ g_rollNinoRoofSceneMouthAnimation2,
    /* 3 */ g_rollNinoRoofSceneMouthAnimation3,
};

/* 0x800F8DD0 */
FaceStep g_rollSulphurBottomEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F8DD4 */
FaceStep g_rollSulphurBottomEyeAnimation1[] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x800F8DE0 in DAT/ST4BT.BIN */
FaceAnimation g_rollSulphurBottomEyeAnimations[] = {
    /* 0 */ g_rollSulphurBottomEyeAnimation0,
    /* 1 */ g_rollSulphurBottomEyeAnimation1,
};

/* 0x800F8DE8 */
FaceStep g_rollSulphurBottomMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F8DEC */
FaceStep g_rollSulphurBottomMouthAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F8DF0 in DAT/ST4BT.BIN */
FaceAnimation g_rollSulphurBottomMouthAnimations[] = {
    /* 0 */ g_rollSulphurBottomMouthAnimation0,
    /* 1 */ g_rollSulphurBottomMouthAnimation1,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_cutscenes_faces[] = {
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation0, sizeof(g_rollFlyingShipDockSceneEyeAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation1, sizeof(g_rollFlyingShipDockSceneEyeAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation2, sizeof(g_rollFlyingShipDockSceneEyeAnimation2)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimations, sizeof(g_rollFlyingShipDockSceneEyeAnimations)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation0, sizeof(g_rollFlyingShipDockSceneMouthAnimation0)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation1, sizeof(g_rollFlyingShipDockSceneMouthAnimation1)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation2, sizeof(g_rollFlyingShipDockSceneMouthAnimation2)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation3, sizeof(g_rollFlyingShipDockSceneMouthAnimation3)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimations, sizeof(g_rollFlyingShipDockSceneMouthAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation0, sizeof(g_rollFlyingShipDockSceneEyeAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation1, sizeof(g_rollFlyingShipDockSceneEyeAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation2, sizeof(g_rollFlyingShipDockSceneEyeAnimation2)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimations, sizeof(g_rollFlyingShipDockSceneEyeAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation0, sizeof(g_rollFlyingShipDockSceneMouthAnimation0)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation1, sizeof(g_rollFlyingShipDockSceneMouthAnimation1)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation2, sizeof(g_rollFlyingShipDockSceneMouthAnimation2)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation3, sizeof(g_rollFlyingShipDockSceneMouthAnimation3)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimations, sizeof(g_rollFlyingShipDockSceneMouthAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation0, sizeof(g_rollFlyingShipDockSceneEyeAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation1, sizeof(g_rollFlyingShipDockSceneEyeAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation2, sizeof(g_rollFlyingShipDockSceneEyeAnimation2)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimations, sizeof(g_rollFlyingShipDockSceneEyeAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation0, sizeof(g_rollFlyingShipDockSceneMouthAnimation0)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation1, sizeof(g_rollFlyingShipDockSceneMouthAnimation1)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation2, sizeof(g_rollFlyingShipDockSceneMouthAnimation2)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation3, sizeof(g_rollFlyingShipDockSceneMouthAnimation3)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimations, sizeof(g_rollFlyingShipDockSceneMouthAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation0, sizeof(g_rollFlyingShipDockSceneEyeAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation1, sizeof(g_rollFlyingShipDockSceneEyeAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimation2, sizeof(g_rollFlyingShipDockSceneEyeAnimation2)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneEyeAnimations, sizeof(g_rollFlyingShipDockSceneEyeAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation0, sizeof(g_rollFlyingShipDockSceneMouthAnimation0)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation1, sizeof(g_rollFlyingShipDockSceneMouthAnimation1)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation2, sizeof(g_rollFlyingShipDockSceneMouthAnimation2)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimation3, sizeof(g_rollFlyingShipDockSceneMouthAnimation3)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneMouthAnimations, sizeof(g_rollFlyingShipDockSceneMouthAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofSceneEyeAnimations, sizeof(g_rollNinoRoofSceneEyeAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofSceneMouthAnimations, sizeof(g_rollNinoRoofSceneMouthAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofSceneEyeAnimations, sizeof(g_rollNinoRoofSceneEyeAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofSceneMouthAnimations, sizeof(g_rollNinoRoofSceneMouthAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofSceneEyeAnimations, sizeof(g_rollNinoRoofSceneEyeAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofSceneMouthAnimations, sizeof(g_rollNinoRoofSceneMouthAnimations)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterBeforeElysiumEyeAnimations, sizeof(g_rollFlutterBeforeElysiumEyeAnimations)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterBeforeElysiumMouthAnimations, sizeof(g_rollFlutterBeforeElysiumMouthAnimations)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterBeforeElysiumEyeAnimations, sizeof(g_rollFlutterBeforeElysiumEyeAnimations)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterBeforeElysiumMouthAnimations, sizeof(g_rollFlutterBeforeElysiumMouthAnimations)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalEyeAnimation0, sizeof(g_rollNinoArrivalEyeAnimation0)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalEyeAnimation1, sizeof(g_rollNinoArrivalEyeAnimation1)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalEyeAnimation2, sizeof(g_rollNinoArrivalEyeAnimation2)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalEyeAnimations, sizeof(g_rollNinoArrivalEyeAnimations)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalMouthAnimation0, sizeof(g_rollNinoArrivalMouthAnimation0)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalMouthAnimation1, sizeof(g_rollNinoArrivalMouthAnimation1)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalMouthAnimation2, sizeof(g_rollNinoArrivalMouthAnimation2)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalMouthAnimations, sizeof(g_rollNinoArrivalMouthAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomEyeAnimation0, sizeof(g_rollSulphurBottomEyeAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomEyeAnimation1, sizeof(g_rollSulphurBottomEyeAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomEyeAnimations, sizeof(g_rollSulphurBottomEyeAnimations)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomMouthAnimation0, sizeof(g_rollSulphurBottomMouthAnimation0)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomMouthAnimation1, sizeof(g_rollSulphurBottomMouthAnimation1)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomMouthAnimations, sizeof(g_rollSulphurBottomMouthAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleEyeAnimations, sizeof(g_rollAfterGeetzBattleEyeAnimations)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimation0, sizeof(g_rollAfterGeetzBattleMouthAnimation0)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimation1, sizeof(g_rollAfterGeetzBattleMouthAnimation1)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimation2, sizeof(g_rollAfterGeetzBattleMouthAnimation2)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimation3, sizeof(g_rollAfterGeetzBattleMouthAnimation3)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimation4, sizeof(g_rollAfterGeetzBattleMouthAnimation4)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleMouthAnimations, sizeof(g_rollAfterGeetzBattleMouthAnimations)},
    {0},
};
