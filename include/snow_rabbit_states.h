#ifndef MML2_SNOW_RABBIT_STATES_H
#define MML2_SNOW_RABBIT_STATES_H

#include "state_tables.h"

#define SNOW_RABBIT_NO_HIT_SPHERE 0x01
#define SNOW_RABBIT_IGNORES_HITS 0x02
#define SNOW_RABBIT_NO_FALL 0x08
#define SNOW_RABBIT_HURTS_ON_TOUCH 0x10
#define SNOW_RABBIT_ATTACKING 0x20
#define SNOW_RABBIT_BOUNCES 0x40

extern ActorFunc g_snowRabbitCarriedSteps[2];
extern ActorFunc g_snowRabbitSteps[5];
extern ActorFunc g_snowRabbitStates[4];
void SnowRabbit_HaltWithMotion8(Actor *self);
uint32_t SnowRabbit_CheckHit(Actor *self);
uint32_t SnowRabbit_MoveWithCollision(Actor *self);
uint32_t MoveSnowRabbitWithBounce(Actor *self, uint32_t heading);
void SnowRabbit_Init(Actor *self);
void SnowRabbit_Wander(Actor *self);
void SnowRabbit_FlyAfterThrow(Actor *self);

#endif
