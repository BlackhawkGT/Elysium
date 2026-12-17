#ifndef MML2_SULPHUR_BOTTOM_SAILOR_MOTION_H
#define MML2_SULPHUR_BOTTOM_SAILOR_MOTION_H

#include "face_animation.h"
#include "scene_actors.h"

extern FaceCue g_sulphurBottomSailorPrimaryCues[2];
extern FaceCue g_sulphurBottomSailorSecondaryCues[2];
extern SceneActorData *g_sulphurBottomSailorMotionTrack;

void StepSulphurBottomSailorMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues);

#endif
