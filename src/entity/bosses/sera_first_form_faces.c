#include "face_animation.h"

extern FaceStep g_seraFirstFormEyeAnimation0[];
extern FaceStep g_seraFirstFormEyeAnimation1[];
extern FaceStep g_seraFirstFormEyeAnimation2[];
extern FaceStep g_seraFirstFormEyeAnimation3[];
extern FaceStep g_seraFirstFormEyeAnimation4[];
extern FaceStep g_seraFirstFormEyeAnimation5[];
extern FaceStep g_seraFirstFormRunSceneEyeAnimation0[];
extern FaceStep g_seraFirstFormRunSceneEyeAnimation1[];
extern FaceStep g_seraFirstFormRunSceneMouthAnimation0[];
extern FaceStep g_seraFirstFormRunSceneMouthAnimation1[];

/* 0x800FB0F0 */
FaceAnimation g_seraFirstFormEyeAnimations[] = {
    /* 0 */ g_seraFirstFormEyeAnimation0,
    /* 1 */ g_seraFirstFormEyeAnimation1,
    /* 2 */ g_seraFirstFormEyeAnimation2,
    /* 3 */ g_seraFirstFormEyeAnimation3,
    /* 4 */ g_seraFirstFormEyeAnimation4,
    /* 5 */ g_seraFirstFormEyeAnimation5,
};

/* 0x800FB14C */
FaceAnimation g_seraFirstFormRunSceneEyeAnimations[] = {
    /* 0 */ g_seraFirstFormRunSceneEyeAnimation0,
    /* 1 */ g_seraFirstFormRunSceneEyeAnimation1,
};

/* 0x800FB178 */
FaceAnimation g_seraFirstFormRunSceneMouthAnimations[] = {
    /* 0 */ g_seraFirstFormRunSceneMouthAnimation0,
    /* 1 */ g_seraFirstFormRunSceneMouthAnimation1,
};

extern FaceStep g_seraFirstFormMouthAnimation0[];

/* 0x800FB128 */
FaceAnimation g_seraFirstFormMouthAnimations[1] = {
    /* 0 */ g_seraFirstFormMouthAnimation0,
};
