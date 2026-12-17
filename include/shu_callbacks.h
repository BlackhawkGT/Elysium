#ifndef MML2_SHU_CALLBACKS_H
#define MML2_SHU_CALLBACKS_H

#include "state_tables.h"

struct Actor;

int CheckShuHit(struct Actor *self);
uint32_t IsShuAwayFromTarget(struct Actor *self);

extern ActorFunc g_shuStayingSteps[];
extern ActorFunc g_shuWanderingSteps[];

void Shu_RunStayingSteps(Actor *self);
void Shu_RunWanderingSteps(Actor *self);

#endif
