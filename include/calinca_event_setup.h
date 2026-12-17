#ifndef MML2_CALINCA_EVENT_SETUP_H
#define MML2_CALINCA_EVENT_SETUP_H

#include "event_timeline.h"
#include "event_scene.h"
#include "scene_script.h"

extern SceneWord g_calincaEvent12CameraScript[38];
extern EventStep g_calincaEvent12Timeline[2];
extern SceneWord g_calincaEvent72CameraScript[32];
extern EventStep g_calincaEvent72Timeline[5];
void CalincaEvent72_FadeAndFinish(EventScene *scene);

#endif
