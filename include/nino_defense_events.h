#ifndef MML2_NINO_DEFENSE_EVENTS_H
#define MML2_NINO_DEFENSE_EVENTS_H

#include "entity_spawn.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "scene_script.h"
#include "event_scene.h"

extern EntitySpawn g_ninoDefenseGun1[1];
extern EntitySpawn g_ninoDefenseGun2[1];
extern SceneWord g_ninoEvent35CameraScript[58];
extern EventStep g_ninoEvent35Timeline[4];
extern FaceAnimation g_ninoEvent35PlayerEyeAnimations[4];
extern FaceAnimation g_ninoEvent35PlayerMouthAnimations[4];
extern SceneWord g_ninoEvent36CameraScript[49];
extern EventStep g_ninoEvent36Timeline[3];
extern FaceAnimation g_ninoEvent36PlayerEyeAnimations[5];
extern FaceAnimation g_ninoEvent36PlayerMouthAnimations[2];

void NinoEvent34_HoldPlayerPose(void);
void NinoEvent35_PlayerTalks(EventScene *scene);
void NinoEvent35_SetMapPieceAndTurnPlayer(EventScene *scene);

#endif
