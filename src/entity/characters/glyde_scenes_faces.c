#include "face_animation.h"

/* 0x800EE98C in DAT/ST53T.BIN */
FaceStep g_glydeTrainScenesEyeAnimation0[] = {
    FACE_SHOW(8, 2),
    FACE_SHOW(10, 2),
    FACE_SHOW(9, 2),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800EE99C in DAT/ST5301T.BIN */
FaceAnimation g_glydeTrainScenesEyeAnimations[] = {
    /* 0 */ g_glydeTrainScenesEyeAnimation0,
};

/* 0x800EE9A0 in DAT/ST53T.BIN */
FaceStep g_glydeTrainScenesMouthAnimation0[] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800EE9C0 in DAT/ST5301T.BIN */
FaceAnimation g_glydeTrainScenesMouthAnimations[] = {
    /* 0 */ g_glydeTrainScenesMouthAnimation0,
};

/* 0x800EE9FC in DAT/ST53T.BIN */
FaceStep g_glydeTrainScenesVariant1EyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EEA0C in DAT/ST5301T.BIN */
FaceAnimation g_glydeTrainScenesVariant1EyeAnimations[] = {
    /* 0 */ g_glydeTrainScenesVariant1EyeAnimation0,
};

/* 0x800EEA10 in DAT/ST53T.BIN */
FaceStep g_glydeTrainScenesVariant1MouthAnimation0[] = {
    FACE_SHOW(13, 3), FACE_SHOW(11, 3), FACE_SHOW(12, 3), FACE_SHOW(11, 3),
    FACE_SHOW(13, 3), FACE_SHOW(12, 3), FACE_SHOW(13, 3), FACE_SHOW_LOOP(11, 3),
};

/* 0x800EEA30 in DAT/ST53T.BIN */
FaceStep g_glydeTrainScenesVariant1MouthAnimation1[] = {
    FACE_SHOW(14, 3),
    FACE_SHOW_LOOP(15, 3),
};

/* 0x800EEA38 in DAT/ST5301T.BIN */
FaceAnimation g_glydeTrainScenesVariant1MouthAnimations[] = {
    /* 0 */ g_glydeTrainScenesVariant1MouthAnimation0,
    /* 1 */ g_glydeTrainScenesVariant1MouthAnimation1,
};

/* 0x801076B8 in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofEyeAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x801076FC in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofEyeAnimation1[] = {
    FACE_SHOW_STOP(7, 3),
};

/* 0x80107724 in DAT/ST1802T.BIN */
FaceAnimation g_glydeNinoRoofEyeAnimations[] = {
    /* 0 */ g_glydeNinoRoofEyeAnimation0,
    /* 1 */ g_glydeNinoRoofEyeAnimation1,
};

/* 0x801076BC in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofMouthAnimation0[] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x801076C0 in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofMouthAnimation1[] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3),      FACE_SHOW(3, 3),
    FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x801076DC in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofMouthAnimation2[] = {
    FACE_SHOW(6, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3),
    FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW_LOOP(4, 3),
};

/* 0x80107700 in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofMouthAnimation3[] = {
    FACE_SHOW_STOP(7, 3),
};

/* 0x80107704 in DAT/ST18T.BIN */
FaceStep g_glydeNinoRoofMouthAnimation4[] = {
    FACE_SHOW(7, 3), FACE_SHOW(9, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),
    FACE_SHOW(7, 3), FACE_SHOW(8, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(9, 3),
};

/* 0x8010772C in DAT/ST1802T.BIN */
FaceAnimation g_glydeNinoRoofMouthAnimations[] = {
    /* 0 */ g_glydeNinoRoofMouthAnimation0,
    /* 1 */ g_glydeNinoRoofMouthAnimation1,
    /* 2 */ g_glydeNinoRoofMouthAnimation2,
    /* 3 */ g_glydeNinoRoofMouthAnimation3,
    /* 4 */ g_glydeNinoRoofMouthAnimation4,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_glyde_scenes_faces[] = {
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofEyeAnimation0, sizeof(g_glydeNinoRoofEyeAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofEyeAnimation1, sizeof(g_glydeNinoRoofEyeAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofEyeAnimations, sizeof(g_glydeNinoRoofEyeAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimation0, sizeof(g_glydeNinoRoofMouthAnimation0)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimation1, sizeof(g_glydeNinoRoofMouthAnimation1)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimation2, sizeof(g_glydeNinoRoofMouthAnimation2)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimation3, sizeof(g_glydeNinoRoofMouthAnimation3)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimation4, sizeof(g_glydeNinoRoofMouthAnimation4)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofMouthAnimations, sizeof(g_glydeNinoRoofMouthAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofEyeAnimation0, sizeof(g_glydeNinoRoofEyeAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofEyeAnimation1, sizeof(g_glydeNinoRoofEyeAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofEyeAnimations, sizeof(g_glydeNinoRoofEyeAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimation0, sizeof(g_glydeNinoRoofMouthAnimation0)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimation1, sizeof(g_glydeNinoRoofMouthAnimation1)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimation2, sizeof(g_glydeNinoRoofMouthAnimation2)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimation3, sizeof(g_glydeNinoRoofMouthAnimation3)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimation4, sizeof(g_glydeNinoRoofMouthAnimation4)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofMouthAnimations, sizeof(g_glydeNinoRoofMouthAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofEyeAnimation0, sizeof(g_glydeNinoRoofEyeAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofEyeAnimation1, sizeof(g_glydeNinoRoofEyeAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofEyeAnimations, sizeof(g_glydeNinoRoofEyeAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimation0, sizeof(g_glydeNinoRoofMouthAnimation0)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimation1, sizeof(g_glydeNinoRoofMouthAnimation1)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimation2, sizeof(g_glydeNinoRoofMouthAnimation2)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimation3, sizeof(g_glydeNinoRoofMouthAnimation3)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimation4, sizeof(g_glydeNinoRoofMouthAnimation4)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofMouthAnimations, sizeof(g_glydeNinoRoofMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesEyeAnimation0, sizeof(g_glydeTrainScenesEyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesEyeAnimations, sizeof(g_glydeTrainScenesEyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesMouthAnimation0, sizeof(g_glydeTrainScenesMouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesMouthAnimations, sizeof(g_glydeTrainScenesMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimation0, sizeof(g_glydeTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimations, sizeof(g_glydeTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation0, sizeof(g_glydeTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation1, sizeof(g_glydeTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimations, sizeof(g_glydeTrainScenesVariant1MouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesEyeAnimation0, sizeof(g_glydeTrainScenesEyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesEyeAnimations, sizeof(g_glydeTrainScenesEyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesMouthAnimation0, sizeof(g_glydeTrainScenesMouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesMouthAnimations, sizeof(g_glydeTrainScenesMouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimation0, sizeof(g_glydeTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimations, sizeof(g_glydeTrainScenesVariant1EyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation0, sizeof(g_glydeTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation1, sizeof(g_glydeTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimations, sizeof(g_glydeTrainScenesVariant1MouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesEyeAnimation0, sizeof(g_glydeTrainScenesEyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesEyeAnimations, sizeof(g_glydeTrainScenesEyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesMouthAnimation0, sizeof(g_glydeTrainScenesMouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesMouthAnimations, sizeof(g_glydeTrainScenesMouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimation0, sizeof(g_glydeTrainScenesVariant1EyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1EyeAnimations, sizeof(g_glydeTrainScenesVariant1EyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation0, sizeof(g_glydeTrainScenesVariant1MouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimation1, sizeof(g_glydeTrainScenesVariant1MouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1MouthAnimations, sizeof(g_glydeTrainScenesVariant1MouthAnimations)},
    {0},
};
