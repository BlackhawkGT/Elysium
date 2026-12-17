#include "collision_shape.h"
#include "face_animation.h"
#include "state_tables.h"

/* 0x800F5874 */
FaceStep g_megaManKitchenOutfitEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5878 */
FaceStep g_megaManKitchenOutfitEyeAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F587C */
FaceStep g_megaManKitchenOutfitEyeAnimation2[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(3, 3),
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F5888 */
FaceStep g_megaManKitchenOutfitEyeAnimation3[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F588C */
FaceStep g_megaManKitchenOutfitEyeAnimation4[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F5890 */
FaceStep g_megaManKitchenOutfitEyeAnimation5[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F5894 */
FaceStep g_megaManKitchenOutfitEyeAnimation6[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F58A0 */
FaceStep g_megaManKitchenOutfitEyeAnimation7[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F58A4 */
FaceStep g_megaManKitchenOutfitEyeAnimation8[] = {
    FACE_SHOW(10, 3),
    FACE_SHOW(11, 3),
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F58B0 */
FaceStep g_megaManKitchenOutfitEyeAnimation9[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F58B4 */
FaceStep g_megaManKitchenOutfitEyeAnimation10[] = {
    FACE_SHOW(2, 2),
    FACE_SHOW(3, 2),
    FACE_SHOW(4, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F58C4 */
FaceStep g_megaManKitchenOutfitEyeAnimation11[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(3, 2),
    FACE_SHOW(4, 2),
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F58D4 */
FaceStep g_megaManKitchenOutfitEyeAnimation12[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(3, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F58E4 */
FaceStep g_megaManKitchenOutfitEyeAnimation13[1] = {
    /* 0 */ FACE_SHOW_STOP(7, 1),
};

/* 0x800F58E8 */
FaceAnimation g_megaManKitchenOutfitEyeAnimations[14] = {
    g_megaManKitchenOutfitEyeAnimation0,  g_megaManKitchenOutfitEyeAnimation1,  g_megaManKitchenOutfitEyeAnimation2,
    g_megaManKitchenOutfitEyeAnimation3,  g_megaManKitchenOutfitEyeAnimation4,  g_megaManKitchenOutfitEyeAnimation5,
    g_megaManKitchenOutfitEyeAnimation6,  g_megaManKitchenOutfitEyeAnimation7,  g_megaManKitchenOutfitEyeAnimation8,
    g_megaManKitchenOutfitEyeAnimation9,  g_megaManKitchenOutfitEyeAnimation10, g_megaManKitchenOutfitEyeAnimation11,
    g_megaManKitchenOutfitEyeAnimation12, g_megaManKitchenOutfitEyeAnimation13,
};

/* 0x800F5920 */
FaceStep g_megaManKitchenOutfitMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5924 */
FaceStep g_megaManKitchenOutfitMouthAnimation1[] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F5928 */
FaceStep g_megaManKitchenOutfitMouthAnimation2[] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F592C */
FaceStep g_megaManKitchenOutfitMouthAnimation3[] = {
    FACE_SHOW(2, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4),
    FACE_SHOW(2, 4), FACE_SHOW(3, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(4, 4),
};

/* 0x800F594C */
FaceStep g_megaManKitchenOutfitMouthAnimation4[] = {
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(6, 4), FACE_SHOW(4, 4),
    FACE_SHOW(5, 4), FACE_SHOW(6, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(4, 4),
};

/* 0x800F596C */
FaceStep g_megaManKitchenOutfitMouthAnimation5[] = {
    FACE_SHOW(7, 4), FACE_SHOW(4, 4), FACE_SHOW(8, 4), FACE_SHOW(4, 4),
    FACE_SHOW(7, 4), FACE_SHOW(8, 4), FACE_SHOW(7, 4), FACE_SHOW_LOOP(4, 4),
};

/* 0x800F598C */
FaceStep g_megaManKitchenOutfitMouthAnimation6[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F5990 */
FaceStep g_megaManKitchenOutfitMouthAnimation7[] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F5994 */
FaceStep g_megaManKitchenOutfitMouthAnimation8[] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F5998 */
FaceStep g_megaManKitchenOutfitMouthAnimation9[] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F599C */
FaceStep g_megaManKitchenOutfitMouthAnimation10[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F59A0 */
FaceStep g_megaManKitchenOutfitMouthAnimation11[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F59A4 */
FaceStep g_megaManKitchenOutfitMouthAnimation12[] = {
    FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),      FACE_SHOW(2, 3),
    FACE_SHOW(0, 3), FACE_SHOW(2, 3), FACE_SHOW_STOP(1, 3),
};

/* 0x800F59C0 */
FaceStep g_megaManKitchenOutfitMouthAnimation13[] = {
    FACE_SHOW(3, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW_STOP(5, 3),
};

/* 0x800F59D8 */
FaceStep g_megaManKitchenOutfitMouthAnimation14[] = {
    FACE_SHOW(7, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(8, 3),
    FACE_SHOW_STOP(7, 3),
};

/* 0x800F59E8 */
FaceStep g_megaManKitchenOutfitMouthAnimation15[] = {
    FACE_SHOW(1, 3), FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3),
    FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800F5A08 */
FaceStep g_megaManKitchenOutfitMouthAnimation16[] = {
    FACE_SHOW_STOP(12, 1),
};

/* 0x800F5A0C */
FaceStep g_megaManKitchenOutfitMouthAnimation17[] = {
    FACE_SHOW(4, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3),      FACE_SHOW(6, 3),
    FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_STOP(6, 3),
};

/* 0x800F5A28 */
FaceStep g_megaManKitchenOutfitMouthAnimation18[] = {
    FACE_SHOW(7, 3), FACE_SHOW(9, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),
    FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x800F5A48 */
FaceStep g_megaManKitchenOutfitMouthAnimation19[] = {
    FACE_SHOW_STOP(9, 1),
};

/* 0x800F5A4C */
FaceStep g_megaManKitchenOutfitMouthAnimation20[] = {
    FACE_SHOW_STOP(13, 1),
};

/* 0x800F5A50 */
FaceStep g_megaManKitchenOutfitMouthAnimation21[] = {
    FACE_SHOW_STOP(10, 1),
};

/* 0x800F5A54 */
FaceStep g_megaManKitchenOutfitMouthAnimation22[] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F5A58 */
FaceAnimation g_megaManKitchenOutfitMouthAnimations[23] = {
    /* 0 */ g_megaManKitchenOutfitMouthAnimation0,
    /* 1 */ g_megaManKitchenOutfitMouthAnimation1,
    /* 2 */ g_megaManKitchenOutfitMouthAnimation2,
    /* 3 */ g_megaManKitchenOutfitMouthAnimation3,
    /* 4 */ g_megaManKitchenOutfitMouthAnimation4,
    /* 5 */ g_megaManKitchenOutfitMouthAnimation5,
    /* 6 */ g_megaManKitchenOutfitMouthAnimation6,
    /* 7 */ g_megaManKitchenOutfitMouthAnimation7,
    /* 8 */ g_megaManKitchenOutfitMouthAnimation8,
    /* 9 */ g_megaManKitchenOutfitMouthAnimation9,
    /* 10 */ g_megaManKitchenOutfitMouthAnimation10,
    /* 11 */ g_megaManKitchenOutfitMouthAnimation11,
    /* 12 */ g_megaManKitchenOutfitMouthAnimation12,
    /* 13 */ g_megaManKitchenOutfitMouthAnimation13,
    /* 14 */ g_megaManKitchenOutfitMouthAnimation14,
    /* 15 */ g_megaManKitchenOutfitMouthAnimation15,
    /* 16 */ g_megaManKitchenOutfitMouthAnimation16,
    /* 17 */ g_megaManKitchenOutfitMouthAnimation17,
    /* 18 */ g_megaManKitchenOutfitMouthAnimation18,
    /* 19 */ g_megaManKitchenOutfitMouthAnimation19,
    /* 20 */ g_megaManKitchenOutfitMouthAnimation20,
    /* 21 */ g_megaManKitchenOutfitMouthAnimation21,
    /* 22 */ g_megaManKitchenOutfitMouthAnimation22,
};
