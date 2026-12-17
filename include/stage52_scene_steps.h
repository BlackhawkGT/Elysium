#ifndef MML2_STAGE52_SCENE_STEPS_H
#define MML2_STAGE52_SCENE_STEPS_H
#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "entity_spawn.h"
#include "event_scene.h"
extern SceneWord g_stage52EventCameraScript[];
extern EventStep g_stage52EventTimeline[7];
extern FaceAnimation g_stage52EventPlayerEyeAnimations[];
extern FaceAnimation g_stage52EventPlayerMouthAnimations[];
void Stage52EventCue0(EventScene *scene);
void Stage52EventCue1(EventScene *scene);
void Stage52EventCue2(EventScene *scene);
void Stage52EventCue3(EventScene *scene);
void Stage52EventCue4(EventScene *scene);
void Stage52EventCue5(EventScene *scene);

#endif
