#ifndef MML2_SERA_ON_SULPHUR_BOTTOM_SCENE_H
#define MML2_SERA_ON_SULPHUR_BOTTOM_SCENE_H

#include "entity.h"
#include "face_animation.h"
#include "scene_actors.h"
#include "state_tables.h"

extern SceneActorData *g_seraOnSulphurBottomMotionTrack;
extern ActorFunc g_seraOnSulphurBottomStates[3];
extern ActorFunc *g_seraOnSulphurBottomSceneSteps[1];
extern FaceAnimation g_seraOnSulphurBottomEyeAnimations[2];
extern FaceAnimation g_seraOnSulphurBottomMouthAnimations[2];
extern FaceCue g_seraOnSulphurBottomVariant0EyeCues[2];
extern FaceCue g_seraOnSulphurBottomVariant0MouthCues[2];

void SeraOnSulphurBottom_RunVariantSceneStep(Actor *self);
void SeraOnSulphurBottom_AdvanceMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys);

#endif
