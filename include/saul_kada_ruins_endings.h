#ifndef MML2_SAUL_KADA_RUINS_ENDINGS_H
#define MML2_SAUL_KADA_RUINS_ENDINGS_H

#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "entity_spawn.h"
#include "event_scene.h"

extern SceneWord g_saulKadaRuinsEvent43CameraScript[65];
extern EventStep g_saulKadaRuinsEvent43Timeline[6];
extern FaceAnimation g_saulKadaRuinsEvent43PlayerEyeAnimations[3];
extern FaceAnimation g_saulKadaRuinsEvent43PlayerMouthAnimations[3];
extern EntitySpawn g_saulKadaRuinsEvent43Entities[2];
extern SceneWord g_saulKadaRuinsEvent45CameraScript[63];
extern EventStep g_saulKadaRuinsEvent45Timeline[5];
extern FaceAnimation g_saulKadaRuinsEvent45PlayerEyeAnimations[2];
extern FaceAnimation g_saulKadaRuinsEvent45PlayerMouthAnimations[2];
extern EntitySpawn g_saulKadaRuinsEvent45Entities[5];
extern EntitySpawn g_saulKadaRuinsEvent45MessageTrigger[1];
extern SceneWord g_saulKadaRuinsEvent63CameraScript[18];
extern EventStep g_saulKadaRuinsEvent63Timeline[2];
extern EntitySpawn g_saulKadaRuinsEvent63Entities[5];
extern EntitySpawn g_saulKadaRuinsEvent63MessageTrigger[1];
void SaulKadaRuinsEvent43_SpawnStageModelRow(void);

void SaulKadaRuinsEvent43_PlacePlayer(EventScene *scene);

#endif
