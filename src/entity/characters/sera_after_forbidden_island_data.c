#include "entity.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "game_globals.h"
#include "sera_after_forbidden_island.h"
#include "sera_scene.h"
#include "state_tables.h"
#include "face_animation.h"
#include "gatz_human_form.h"
#include "scalar_types.h"

void Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue0(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue1(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_RiseWithLight(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations0And1(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations1And2(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_StandOnFloor(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_PlayAnimation3WithLight(Actor *self);
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations3To5(Actor *self);
void Sera_AfterForbiddenIsland_Variant1_PlayAnimations6To8(Actor *self);
void Sera_AfterForbiddenIsland_Variant1_PlayAnimations6And7(Actor *self);

/* 0x800F4614 */
ActorFunc g_seraAfterForbiddenIslandVariant0SceneSteps[] = {
    Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue0,     Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue1,
    Sera_AfterForbiddenIsland_Variant0_RiseWithLight,           Sera_AfterForbiddenIsland_Variant0_PlayAnimations0And1,
    Sera_AfterForbiddenIsland_Variant0_PlayAnimations1And2,     Sera_AfterForbiddenIsland_Variant0_StandOnFloor,
    Sera_AfterForbiddenIsland_Variant0_PlayAnimation3WithLight, Sera_AfterForbiddenIsland_Variant0_PlayAnimations3To5,
};

/* 0x800F4634 */
ActorFunc g_seraAfterForbiddenIslandVariant1SceneSteps[] = {
    Sera_AfterForbiddenIsland_Variant1_PlayAnimations6To8,
    Sera_AfterForbiddenIsland_Variant1_PlayAnimations6And7,
};

void Sera_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F4608 */
ActorFunc g_seraAfterForbiddenIslandStates[] = {
    Sera_AfterForbiddenIsland_Init,
    Sera_AfterForbiddenIsland_RunVariantSceneStep,
    RemoveActorState,
};

/* 0x800F463C */
ActorFunc *g_seraAfterForbiddenIslandSceneSteps[] = {
    g_seraAfterForbiddenIslandVariant0SceneSteps,
    g_seraAfterForbiddenIslandVariant1SceneSteps,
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

/* 0x800F4644 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F4648 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation1[3] = {
    FACE_SHOW(0, 5),
    FACE_SHOW(1, 5),
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F4654 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation2[1] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F4658 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation3[4] = {
    FACE_SHOW(3, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F4668 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation4[3] = {
    FACE_SHOW(5, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 2),
};

/* 0x800F4674 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation5[3] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F4680 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation6[1] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F4684 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation7[1] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F4688 */
FaceStep g_seraAfterForbiddenIslandEyeAnimation8[4] = {
    FACE_SHOW(3, 2),
    FACE_SHOW(0, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(5, 2),
};

/* 0x800F4698 */
FaceAnimation g_seraAfterForbiddenIslandEyeAnimations[] = {
    g_seraAfterForbiddenIslandEyeAnimation0, g_seraAfterForbiddenIslandEyeAnimation1,
    g_seraAfterForbiddenIslandEyeAnimation2, g_seraAfterForbiddenIslandEyeAnimation3,
    g_seraAfterForbiddenIslandEyeAnimation4, g_seraAfterForbiddenIslandEyeAnimation5,
    g_seraAfterForbiddenIslandEyeAnimation6, g_seraAfterForbiddenIslandEyeAnimation7,
    g_seraAfterForbiddenIslandEyeAnimation8,
};

/* 0x800F46BC */
FaceStep g_seraAfterForbiddenIslandMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F46C0 */
FaceStep g_seraAfterForbiddenIslandMouthAnimation1[8] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),
    FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F46E0 */
FaceStep g_seraAfterForbiddenIslandMouthAnimation2[1] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F46E4 */
FaceStep g_seraAfterForbiddenIslandMouthAnimation3[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F46E8 */
FaceAnimation g_seraAfterForbiddenIslandMouthAnimations[] = {
    g_seraAfterForbiddenIslandMouthAnimation0,
    g_seraAfterForbiddenIslandMouthAnimation1,
    g_seraAfterForbiddenIslandMouthAnimation2,
    g_seraAfterForbiddenIslandMouthAnimation3,
};

/* 0x800F46F8 */
FaceCue g_seraAfterForbiddenIslandVariant0EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F4700 */
FaceCue g_seraAfterForbiddenIslandVariant0MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F4708 */
FaceCue g_seraAfterForbiddenIslandVariant0Cue3EyeCues[3] = {
    { 0, 0, 0 },
    { 15, 1, 0 },
    { FACE_CUES_END },
};

/* 0x800F4714 */
FaceCue g_seraAfterForbiddenIslandVariant0Cue3MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F471C */
FaceCue g_seraAfterForbiddenIslandVariant0Cue4EyeCues[2] = {
    { 0, 6, 0 },
    { FACE_CUES_END },
};

/* 0x800F4724 */
FaceCue g_seraAfterForbiddenIslandVariant0Cue4MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F478C */
FaceCue g_seraAfterForbiddenIslandVariant1Cue1EyeCues[4] = {
    { 0, 0, 0 },
    { 307, 1, 0 },
    { 561, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F479C */
FaceCue g_seraAfterForbiddenIslandVariant1Cue1MouthCues[4] = {
    { 0, 0, 0 },
    { 166, 1, 0 },
    { 193, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F62CC */
SeraAfterForbiddenIslandData *g_seraAfterForbiddenIslandMotionTrack = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_sera_after_forbidden_island_data[] = {
    {"DAT/ST1CT.BIN", &g_seraAfterForbiddenIslandMotionTrack, sizeof(g_seraAfterForbiddenIslandMotionTrack)},
    {0},
};
