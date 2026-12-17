#ifndef MML2_PIG_BEHAVIOR_H
#define MML2_PIG_BEHAVIOR_H

struct Actor;

int Pig_CheckPartnerNear(struct Actor *self);
void WakePigNearPlayer(struct Actor *self);

extern signed char g_pigWanderTimes[];
extern signed char g_pigIdleTimes[];

#endif
