#ifndef MML2_SERVBOT_ENDING_H
#define MML2_SERVBOT_ENDING_H

#include "state_tables.h"

extern ActorDataFunc g_servbotEndingStates[3];
extern ActorSceneFunc g_servbotEndingSteps[3];

void Servbot_Ending_Init(Actor *self, void *context);
void Servbot_Ending_RunStep(Actor *self, void *context);
void Servbot_Ending_PaceBackAndForth(Actor *self, EventScene *context);
void Servbot_Ending_StandThenWalk(Actor *self, EventScene *context);
void Servbot_Ending_TalkThenWalk(Actor *self, EventScene *context);

#endif
