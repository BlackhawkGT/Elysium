#ifndef MML2_NINO_SULPHUR_SCENE_STEPS_H
#define MML2_NINO_SULPHUR_SCENE_STEPS_H

#include "event_timeline.h"
#include "face_animation.h"
#include "scene_script.h"
#include "event_scene.h"

extern SceneWord g_ninoRuinsEvent17CameraScript[51];
extern EventStep g_ninoRuinsEvent17Timeline[5];
extern FaceAnimation g_ninoRuinsEvent17PlayerEyeAnimations[2];
extern FaceAnimation g_ninoRuinsEvent17PlayerMouthAnimations[2];
extern SceneWord g_sulphurBottomEvent65CameraScript[47];
extern EventStep g_sulphurBottomEvent65Timeline[5];

void NinoRuinsEvent17_PlayVoiceAndRunIn(EventScene *scene);
void NinoRuinsEvent17_PlacePlayerAndStop(EventScene *scene);
void NinoRuinsEvent17_HidePlayerAndAnimateKlaymoor(EventScene *scene);
void SulphurBottomEvent65_WalkInAndHearKeyPraise(EventScene *scene);
void SulphurBottomEvent65_TalkAboutNextKey(EventScene *scene);
void SulphurBottomEvent65_TalkAboutNinoIsland(EventScene *scene);
void SulphurBottomEvent65_TalkAboutNinoDefensesAndFade(EventScene *scene);

#endif
