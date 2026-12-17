#ifndef MML2_ABANDONED_MINE_SCENE_STEPS_H
#define MML2_ABANDONED_MINE_SCENE_STEPS_H

#include "entity_spawn.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "event_scene.h"

extern SceneWord g_abandonedMineEvent50Commands[31];
extern EventStep g_abandonedMineEvent50Timeline[7];
extern uint32_t g_abandonedMineEvent50CueStart;
extern EntitySpawn g_abandonedMineEvent51Entities[3];
extern SceneWord g_abandonedMineEvent51Commands[53];
extern EventStep g_abandonedMineEvent51Timeline[5];
extern SceneWord g_abandonedMineEvent52Commands[31];
extern EventStep g_abandonedMineEvent52Timeline[3];

void AbandonedMineEvent50_TurnPlayerAndHead(EventScene *scene);
void AbandonedMineEvent50_TurnPlayerTowardElevator(EventScene *scene);
void AbandonedMineEvent50_WalkOntoElevator(EventScene *scene);
void AbandonedMineEvent51_WalkPlayerForward(EventScene *scene);
void AbandonedMineEvent51_StopAndTurnPlayer(EventScene *scene);
void AbandonedMineEvent51_StartWalkingToJoe(EventScene *scene);
void AbandonedMineEvent51_TalkWithInjuredJoe(EventScene *scene);

#endif
