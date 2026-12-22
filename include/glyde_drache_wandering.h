#ifndef MML2_GLYDE_DRACHE_WANDERING_H
#define MML2_GLYDE_DRACHE_WANDERING_H
#include "glyde_drache_defense_cruise.h"
struct Model;
extern uint8_t g_wanderingDracheCruiseTimes[16];
extern GlydeDracheTurnLimit g_wanderingDracheTurnLimits[8];
extern uint8_t g_wanderingDracheStraightTimes[16];
void GlydeDracheAce_Variant3_WanderAndWatchPlayer(struct Model *self);
#endif
