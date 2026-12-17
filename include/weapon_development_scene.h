#ifndef MML2_WEAPON_DEVELOPMENT_SCENE_H
#define MML2_WEAPON_DEVELOPMENT_SCENE_H

#include "event_scene.h"
#include "event_timeline.h"
#include "menus.h"
#include "scene_script.h"

#define FADE_WIPE_FROM_LEFT 0x30
#define FADE_WIPE_FROM_RIGHT 0x31

extern WeaponDevelopmentMenu g_defensePlatformCWeaponDevelopmentMenu;
extern WeaponDevelopmentMenu g_flutterWeaponDevelopmentMenu;
extern SceneWord g_defensePlatformCWeaponDevelopmentCameraScript[11];
extern EventStep g_defensePlatformCWeaponDevelopmentTimeline[3];
extern SceneWord g_flutterWeaponDevelopmentCameraScript[11];
extern EventStep g_flutterWeaponDevelopmentTimeline[3];

void StartDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);
void FinishDefensePlatformCWeaponDevelopmentEvent(EventScene *scene);
void StartFlutterWeaponDevelopmentEvent(EventScene *scene);
void FinishFlutterWeaponDevelopmentEvent(EventScene *scene);
void WeaponDevelopment_RedrawLastFrame(void);
void BuildWeaponDevelopmentItemList(WeaponDevelopmentMenu *menu, int mode);
void DefensePlatformCWeaponDevelopmentEvent_RunMenu(EventScene *scene);
void DefensePlatformCWeaponDevelopmentEvent_TurnActor(EventScene *scene);
void FlutterWeaponDevelopmentEvent_SpawnActor(EventScene *scene);
void FlutterWeaponDevelopmentEvent_RunMenu(EventScene *scene);

#endif
