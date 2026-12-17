#ifndef MML2_WOLFON_STATES_H
#define MML2_WOLFON_STATES_H

#include "entity.h"

/* Its life ran out and it started its defeat step. */
#define WOLFON_DEFEATED 0x02
#define WOLFON_TAKES_HITS 0x10

extern ActorFunc g_wolfonSteps[];

int Wolfon_TakeDamage(Actor *self);
uint32_t Wolfon_MoveWithCollision(Actor *self);
int Wolfon_ApplyDamage(Actor *self);
uint32_t Wolfon_MoveOnFloor(Actor *self);
extern ActorFunc g_wolfonSaulKadaSteps[];
void Wolfon_SetHitCapsules(Actor *self);
void Wolfon_UpdateHitCapsules(Actor *self);

#endif
