#include "entity_helpers.h"
#include "face_animation.h"
#include "gatz_human_form.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "sera_on_sulphur_bottom_scene.h"
#include "state_tables.h"

/* 0x800F42A0 */
ActorFunc g_gatzHumanFormStates[] = {
    GatzHumanForm_Init,
    GatzHumanForm_RunSceneStepAndAnimate,
    RemoveActorState,
};

extern ActorFunc g_gatzHumanFormVariant0SceneSteps[];

/* 0x800F42B8 */
ActorFunc *g_gatzHumanFormSceneSteps[1] = {
    g_gatzHumanFormVariant0SceneSteps,
};

/* 0x800F62C4 */
SceneActorData *g_gatzHumanFormMotionTrack = 0;

/* 0x800F4390 */
FaceCue g_gatzHumanFormVariant0Cue1EyeCues[5] = {
    { 0, 0, 0 }, { 1060, 2, 0 }, { 1470, 3, 0 }, { 1790, 0, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F43A4 */
FaceCue g_gatzHumanFormVariant0Cue1MouthCues[24] = {
    { 0, 0, 0 },    { 157, 1, 0 },  { 216, 0, 0 },  { 238, 1, 0 },  { 260, 0, 0 },  { 270, 1, 0 },
    { 310, 0, 0 },  { 340, 1, 0 },  { 392, 0, 0 },  { 425, 1, 0 },  { 484, 0, 0 },  { 1060, 2, 0 },
    { 1125, 0, 0 }, { 1140, 2, 0 }, { 1170, 0, 0 }, { 1470, 3, 0 }, { 1480, 1, 0 }, { 1505, 0, 0 },
    { 1530, 1, 0 }, { 1568, 0, 0 }, { 1790, 4, 0 }, { 1796, 5, 0 }, { 1808, 0, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F4380 */
FaceCue g_gatzHumanFormVariant0EyeCues[2] = {
    { 1, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F4388 */
FaceCue g_gatzHumanFormVariant0MouthCues[2] = {
    { 1, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F42BC */
FaceStep g_gatzHumanFormEyeAnimation0[1] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F42C0 */
FaceStep g_gatzHumanFormEyeAnimation1[4] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 3),
};

/* 0x800F42D0 */
FaceStep g_gatzHumanFormEyeAnimation2[4] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(11, 3),
};

/* 0x800F42E0 */
FaceStep g_gatzHumanFormEyeAnimation3[4] = {
    FACE_SHOW(11, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 3),
};

/* 0x800F42F0 */
FaceAnimation g_gatzHumanFormEyeAnimations[] = {
    g_gatzHumanFormEyeAnimation0,
    g_gatzHumanFormEyeAnimation1,
    g_gatzHumanFormEyeAnimation2,
    g_gatzHumanFormEyeAnimation3,
};

/* 0x800F4300 */
FaceStep g_gatzHumanFormMouthAnimation0[1] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F4304 */
FaceStep g_gatzHumanFormMouthAnimation1[8] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F4324 */
FaceStep g_gatzHumanFormMouthAnimation2[8] = {
    FACE_SHOW(11, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(11, 3), FACE_SHOW(9, 3), FACE_SHOW(11, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F4344 */
FaceStep g_gatzHumanFormMouthAnimation3[1] = {
    FACE_SHOW_STOP(10, 18),
};

/* 0x800F4348 */
FaceStep g_gatzHumanFormMouthAnimation4[2] = {
    FACE_SHOW(10, 3),
    FACE_SHOW_STOP(8, 15),
};

/* 0x800F4350 */
FaceStep g_gatzHumanFormMouthAnimation5[6] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3), FACE_SHOW(8, 3), FACE_SHOW(10, 3), FACE_SHOW_STOP(8, 3),
};

/* 0x800F4368 */
FaceAnimation g_gatzHumanFormMouthAnimations[6] = {
    g_gatzHumanFormMouthAnimation0, g_gatzHumanFormMouthAnimation1, g_gatzHumanFormMouthAnimation2,
    g_gatzHumanFormMouthAnimation3, g_gatzHumanFormMouthAnimation4, g_gatzHumanFormMouthAnimation5,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_cutscene_actors_gatz_human_form_data[] = {
    {"DAT/ST1CT.BIN", &g_gatzHumanFormMotionTrack, sizeof(g_gatzHumanFormMotionTrack)},
    {0},
};
