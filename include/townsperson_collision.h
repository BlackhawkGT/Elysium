#ifndef MML2_TOWNSPERSON_COLLISION_H
#define MML2_TOWNSPERSON_COLLISION_H

#include "callbacks_entity.h"
#include "entity.h"
#include "scalar_types.h"

extern ActorFunc g_townspersonYosyonkeAVariant2Steps[3];

uint32_t Townsperson_YosyonkeA_SetWallAndFloorHitFlags(Actor *self);
uint32_t Townsperson_YosyonkeA_MoveWithCollision(Actor *self);

#endif
