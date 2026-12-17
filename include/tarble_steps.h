#ifndef MML2_TARBLE_STEPS_H
#define MML2_TARBLE_STEPS_H

#include "callbacks_entity.h"
#include "entity.h"
#include "state_tables.h"

#define TARBLE_CONTACT_WALL_X 1
#define TARBLE_CONTACT_WALL_Z 2

/* TarbleData.status bits. */
#define TARBLE_NO_HIT_SPHERE 0x01
#define TARBLE_IGNORES_HITS 0x02
#define TARBLE_NO_FALL 0x08
#define TARBLE_HURTS_ON_TOUCH 0x10
#define TARBLE_ATTACKING 0x20
#define TARBLE_BOUNCES 0x40
#define TARBLE_NO_LOCK_ON 0x80

void Tarble_HaltWithMotion1(Actor *self);
void Tarble_HaltAndClearGravity(Actor *self);
uint32_t Tarble_SetWallAndFloorHitFlags(Actor *self);
uint32_t Tarble_MoveWithCollision(Actor *self);
void Tarble_FallAfterThrow(Actor *self);

extern ActorFunc g_tarbleStates[5];
extern ActorFunc g_tarbleLungerSteps[10];
extern ActorFunc g_tarbleLiftedSteps[2];

#endif
