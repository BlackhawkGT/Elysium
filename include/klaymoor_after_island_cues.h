#ifndef MML2_KLAYMOOR_AFTER_ISLAND_CUES_H
#define MML2_KLAYMOOR_AFTER_ISLAND_CUES_H
#include "face_animation.h"
#include "scene_actors.h"
extern SceneActorData *g_klaymoorMotionTrack;
extern FaceCue g_klaymoorAfterForbiddenIslandVariant1EyeCues[2];
extern FaceCue g_klaymoorAfterForbiddenIslandVariant1MouthCues[1];
struct Actor;

void Klaymoor_AfterForbiddenIsland_RunSceneStepAndAnimate(struct Actor *self);

#endif
