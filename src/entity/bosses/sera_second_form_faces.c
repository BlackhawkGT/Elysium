#include "face_animation.h"

extern FaceStep g_seraSecondFormVariant3EyeAnimation0[];
extern FaceStep g_seraSecondFormVariant3EyeAnimation1[];
extern FaceStep g_seraSecondFormVariant3EyeAnimation2[];
extern FaceStep g_seraSecondFormVariant3MouthAnimation0[];
extern FaceStep g_seraSecondFormVariant3MouthAnimation1[];

/* 0x80101100 */
FaceStep g_seraSecondFormSceneEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x80101104 */
FaceStep g_seraSecondFormSceneEyeAnimation1[] = {
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x80101110 */
FaceStep g_seraSecondFormSceneEyeAnimation2[] = {
    FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(4, 3), FACE_SHOW_STOP(5, 3),
};

/* 0x80101124 */
FaceStep g_seraSecondFormSceneEyeAnimation3[] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(5, 3),
};

/* 0x80101130 */
FaceStep g_seraSecondFormSceneEyeAnimation4[] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x80101134 */
FaceAnimation g_seraSecondFormSceneEyeAnimations[] = {
    /* 0 */ g_seraSecondFormSceneEyeAnimation0,
    /* 1 */ g_seraSecondFormSceneEyeAnimation1,
    /* 2 */ g_seraSecondFormSceneEyeAnimation2,
    /* 3 */ g_seraSecondFormSceneEyeAnimation3,
    /* 4 */ g_seraSecondFormSceneEyeAnimation4,
};

/* 0x80101148 */
FaceStep g_seraSecondFormSceneMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x8010114C */
FaceStep g_seraSecondFormSceneMouthAnimation1[] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x8010116C */
FaceAnimation g_seraSecondFormSceneMouthAnimations[] = {
    /* 0 */ g_seraSecondFormSceneMouthAnimation0,
    /* 1 */ g_seraSecondFormSceneMouthAnimation1,
};

/* 0x801011D8 */
FaceAnimation g_seraSecondFormVariant3EyeAnimations[] = {
    /* 0 */ g_seraSecondFormVariant3EyeAnimation0,
    /* 1 */ g_seraSecondFormVariant3EyeAnimation1,
    /* 2 */ g_seraSecondFormVariant3EyeAnimation2,
};

/* 0x80101224 */
FaceAnimation g_seraSecondFormVariant3MouthAnimations[] = {
    /* 0 */ g_seraSecondFormVariant3MouthAnimation0,
    /* 1 */ g_seraSecondFormVariant3MouthAnimation1,
};
