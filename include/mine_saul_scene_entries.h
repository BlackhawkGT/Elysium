#ifndef MML2_MINE_SAUL_SCENE_ENTRIES_H
#define MML2_MINE_SAUL_SCENE_ENTRIES_H

#include "event_timeline.h"
#include "scene_script.h"
#include "event_scene.h"

extern SceneWord g_abandonedMineEvent54Commands[45];
extern EventStep g_abandonedMineEvent54Timeline[6];
extern SceneWord g_saulKadaRuinsEvent47CameraScript[65];
extern EventStep g_saulKadaRuinsEvent47Timeline[7];

void SaulKadaRuinsEvent47_AllowSkipAfterFadeIn(EventScene *scene);
void AbandonedMineEvent54_WalkInAndStop(EventScene *scene);
void AbandonedMineEvent54_TurnPlayerAndHead(EventScene *scene);
void AbandonedMineEvent54_CallToRollAndWalkOver(EventScene *scene);
void AbandonedMineEvent54_PlacePlayerAndWalkIn(EventScene *scene);
void AbandonedMineEvent54_TalkWithRollAndJoe(EventScene *scene);

#endif
