#ifndef MML2_FLUTTER_EVENT_74_STEPS_H
#define MML2_FLUTTER_EVENT_74_STEPS_H

#include "event_scene.h"
#include "event_timeline.h"
#include "menu_data.h"
#include "menus.h"
#include "scene_script.h"

extern SceneWord g_flutterEvent74CameraScript[2];
extern EventStep g_flutterEvent74Timeline[2];
extern DiaryMenuStateWord g_diaryMenu;
typedef void (*DiaryMenuStep)(EventScene *scene, DiaryMenu *menu);
extern DiaryMenuStep g_diaryMenuSteps[2];
void FlutterEvent74_ChooseDiaryEntry(EventScene *scene, DiaryMenu *menu);
void FlutterEvent74_ReadDiaryEntry(EventScene *scene, DiaryMenu *menu);
void FlutterEvent74_RunCue(EventScene *scene);

#endif
