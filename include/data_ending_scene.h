#ifndef MML2_DATA_ENDING_SCENE_H
#define MML2_DATA_ENDING_SCENE_H

#include "entity.h"
#include "face_animation.h"
#include "state_tables.h"

extern ActorDataFunc g_dataEndingStates[2];
extern ShortVector g_dataEndingDestination;
extern FaceCue g_dataEndingMotionCues[];

void Data_Ending_PlayScriptedMotion(Actor *self, FaceCue *keys);

#endif
