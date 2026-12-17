#ifndef MML2_SERA_SCENE_H
#define MML2_SERA_SCENE_H

#include "entity.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "state_tables.h"
#include "struct_copies.h"

extern ActorFunc g_seraAfterForbiddenIslandStates[3];
extern ActorFunc *g_seraAfterForbiddenIslandSceneSteps[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0EyeCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0MouthCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue3EyeCues[3];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue3MouthCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue4EyeCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue4MouthCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue6EyeCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue6MouthCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant1Cue0EyeCues[5];
extern FaceCue g_seraAfterForbiddenIslandVariant1Cue0MouthCues[10];
extern FaceCue g_seraAfterForbiddenIslandVariant1Cue1EyeCues[4];
extern FaceCue g_seraAfterForbiddenIslandVariant1Cue1MouthCues[4];

void Sera_AfterForbiddenIsland_RunVariantSceneStep(Actor *self);
void Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(Actor *self, HeadingVector *unusedPoint);

#endif
