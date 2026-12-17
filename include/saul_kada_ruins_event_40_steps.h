#ifndef MML2_SAUL_KADA_RUINS_EVENT_40_STEPS_H
#define MML2_SAUL_KADA_RUINS_EVENT_40_STEPS_H

#include "scene_script.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "entity_spawn.h"

extern SceneWord g_saulKadaRuinsEvent40CameraScript[117];
extern EventStep g_saulKadaRuinsEvent40Timeline[12];
extern FaceAnimation g_saulKadaRuinsEvent40PlayerEyeAnimations[3];
extern FaceAnimation g_saulKadaRuinsEvent40PlayerMouthAnimations[4];
extern EntitySpawn g_saulKadaRuinsEvent40Stalactite[3];
extern EntitySpawn g_saulKadaRuinsEvent40PaletteFade[1];
extern EntitySpawn g_saulKadaRuinsEvent40Entities[6];
extern EntitySpawn g_saulKadaRuinsEvent40PaletteFades[3];

void SaulKadaRuinsEvent40_SpawnSmoke(int16_t *position);

#endif
