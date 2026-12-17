#ifndef MML2_NINO_RUINS_EVENT_16_STEPS_H
#define MML2_NINO_RUINS_EVENT_16_STEPS_H

#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"

extern SceneWord g_ninoRuinsEvent16CameraScript[31];
extern EventStep g_ninoRuinsEvent16Timeline[5];
extern FaceAnimation g_ninoRuinsEvent16PlayerEyeAnimations[2];
extern FaceAnimation g_ninoRuinsEvent16PlayerMouthAnimations[2];
void NinoRuinsEvent16_PlayVoiceClip(EventScene *scene);
void NinoRuinsEvent16_PlacePlayer(EventScene *scene);
void NinoRuinsEvent16_StartKlaymoorAnimation26(EventScene *scene);
void NinoRuinsEvent16_AnimateAndSlideKlaymoor(EventScene *scene);

#endif
