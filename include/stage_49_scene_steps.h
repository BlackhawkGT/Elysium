#ifndef MML2_STAGE_49_SCENE_STEPS_H
#define MML2_STAGE_49_SCENE_STEPS_H
#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "event_scene.h"
extern SceneWord g_stage49EventCameraScript[125];
extern SceneWord g_stage49EventAlternateCameraScript[55];
extern EventStep g_stage49EventTimeline[8];
extern EventStep g_stage49EventAlternateTimeline[5];
extern FaceAnimation g_stage49EventPlayerEyeAnimations[3];
extern FaceAnimation g_stage49EventPlayerMouthAnimations[3];

void Stage49EventAlternateCue2(EventScene *scene);
void Stage49EventCue0(EventScene *scene);
void Stage49EventCue4(EventScene *scene);

#endif
