#ifndef MML2_MOTHER_ZONE_SCENE_STEPS_H
#define MML2_MOTHER_ZONE_SCENE_STEPS_H

#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "entity_spawn.h"

extern SceneWord g_motherZoneEvent6DCameraScript[];
extern EventStep g_motherZoneEvent6DTimeline[10];
extern FaceAnimation g_motherZoneEvent6DPlayerEyeAnimations[];
extern FaceAnimation g_motherZoneEvent6DPlayerMouthAnimations[];
extern EntitySpawn g_motherZoneEvent6DSera[1];
void MotherZoneEvent6D_SpawnSeraAndExplosions(EventScene *scene);
void MotherZoneEvent6D_WalkPlayerInAndPose(EventScene *scene);
void MotherZoneEvent6D_HideSera(EventScene *scene);
void MotherZoneEvent6D_ShowSera(EventScene *scene);
void MotherZoneEvent6D_PlacePlayerAndYuna(EventScene *scene);
void MotherZoneEvent6D_MoveYunaBody(EventScene *scene);
void MotherZoneEvent6D_HidePlayer(EventScene *scene);
void MotherZoneEvent6D_ShowPlayerAndPlaceYuna(EventScene *scene);
void MotherZoneEvent6D_PlayerTalksAndFadeToWhite(EventScene *scene);

#endif
