#ifndef MML2_NINO_RUINS_EVENT_5F_H
#define MML2_NINO_RUINS_EVENT_5F_H

#include "event_scene.h"
#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"

void NinoRuinsEvent5F_RemoveMidosusAndFinish(EventScene *scene);

extern SceneWord g_ninoRuinsEvent5FUnderwaterCameraCommands[44];
extern SceneWord g_ninoRuinsEvent5FCameraCommands[44];
extern EventStep g_ninoRuinsEvent5FUnderwaterTimeline[4];
extern EventStep g_ninoRuinsEvent5FTimeline[4];
extern FaceAnimation g_ninoRuinsEvent5FPlayerEyeAnimations[2];
extern FaceAnimation g_ninoRuinsEvent5FPlayerMouthAnimations[2];

#endif
