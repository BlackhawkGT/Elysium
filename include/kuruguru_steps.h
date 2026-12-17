#ifndef MML2_KURUGURU_STEPS_H
#define MML2_KURUGURU_STEPS_H

#include "callbacks_entity.h"
#include "entity.h"
#include "reaverbot_functions.h"
#include "state_tables.h"

#define KURUGURU_FLINCHED 0x01
#define KURUGURU_HEAVY_HIT 0x02
#define KURUGURU_IGNORES_WALLS 0x04
#define KURUGURU_NO_FALL 0x08
#define KURUGURU_NO_LOCK_ON 0x80

void Kuruguru_HaltWithMotion0(Actor *self);
void Kuruguru_ExplodeAndDropPickups(Actor *self);
int Kuruguru_TakeDamage(Actor *self);
uint32_t Kuruguru_FallAndBounce(Actor *self, uint32_t heading);

extern ActorFunc g_kuruguruStates[4];
extern ActorFunc g_kuruguruSteps[15];
extern ActorFunc g_kuruguruCarriedSteps[3];

#endif
