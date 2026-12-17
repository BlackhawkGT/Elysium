#ifndef MML2_GATZ_HUMAN_FORM_H
#define MML2_GATZ_HUMAN_FORM_H

#include "face_animation.h"
#include "state_tables.h"

extern ActorFunc g_gatzHumanFormStates[3];
extern ActorFunc *g_gatzHumanFormSceneSteps[1];
extern FaceAnimation g_gatzHumanFormEyeAnimations[4];
extern FaceAnimation g_gatzHumanFormMouthAnimations[6];
extern FaceCue g_gatzHumanFormVariant0EyeCues[2];
extern FaceCue g_gatzHumanFormVariant0MouthCues[2];

void UpdateGatzHumanForm(Actor *self);
void GatzHumanForm_Init(Actor *self);
void GatzHumanForm_RunSceneStepAndAnimate(Actor *self);
void GatzHumanForm_StepMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);
void GatzHumanForm_Variant0_TalkOnCue0(Actor *self);
void GatzHumanForm_Variant0_LeapAwayOnCue2(Actor *self);

#endif
