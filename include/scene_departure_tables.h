#ifndef MML2_SCENE_DEPARTURE_TABLES_H
#define MML2_SCENE_DEPARTURE_TABLES_H
#include "scene_script.h"
#include "event_timeline.h"
#include "event_scene.h"
extern SceneWord g_ninoEvent32CameraScript[66];
extern EventStep g_ninoEvent32Timeline[5];
extern SceneWord g_ninoEvent3DCameraScript[37];
extern EventStep g_ninoEvent3DTimeline[3];
extern SceneWord g_stage46Event31CameraScript[129];
extern EventStep g_stage46Event31Timeline[5];
extern SceneWord g_stage46Event3CCameraScript[57];
extern EventStep g_stage46Event3CTimeline[5];

void NinoEvent32_SwapModelsAndStartVoice(EventScene *scene);
void NinoEvent32_UnlockSkip(EventScene *scene);
void NinoEvent32_ChangeArea(EventScene *scene);
void NinoEvent32_FadeOut(EventScene *scene);
void Stage46Event31_StandThenChangeToArea1(EventScene *scene);
void Stage46Event31_ChangeToArea2(EventScene *scene);
void Stage46Event31_LaunchMissilesThenChangeToArea1(EventScene *scene);
void Stage46Event31_DefenseGunsFireAndFadeOut(EventScene *scene);

#endif
