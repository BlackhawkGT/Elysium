#ifndef MML2_SAUL_KADA_RUINS_SCENE_STEPS_H
#define MML2_SAUL_KADA_RUINS_SCENE_STEPS_H

#include "entity_spawn.h"
#include "event_timeline.h"
#include "face_animation.h"
#include "position_spot.h"
#include "scene_script.h"
#include "event_scene.h"

extern SceneWord g_saulKadaRuinsEvent41CameraScript[81];
extern EventStep g_saulKadaRuinsEvent41Timeline[9];
extern FaceAnimation g_saulKadaRuinsEvent41PlayerEyeAnimations[4];
extern FaceAnimation g_saulKadaRuinsEvent41PlayerMouthAnimations[4];
extern EntitySpawn g_saulKadaRuinsEvent41Stalactite[6];
extern PositionSpot g_saulKadaRuinsEvent41RisingSmokeSpots[3];
extern SceneWord g_saulKadaRuinsEvent44CameraScript[97];
extern EventStep g_saulKadaRuinsEvent44Timeline[8];

void SaulKadaRuinsEvent41_SpawnSmoke(PositionSpot *position);

void SaulKadaRuinsEvent41_SetMapPiecesAndStartEffect(EventScene *scene);
void SaulKadaRuinsEvent41_PlacePlayer(EventScene *scene);
void SaulKadaRuinsEvent41_MovePlayerAside(EventScene *scene);
void SaulKadaRuinsEvent44_TurnPlayerAndWait(EventScene *scene);

#endif
