#ifndef MML2_TOWNSPERSON_YOSYONKE_WALK_H
#define MML2_TOWNSPERSON_YOSYONKE_WALK_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_townspersonYosyonkeVariant1Steps[7];

uint32_t Townsperson_StoreWallHits(Actor *self);
uint32_t Townsperson_Wanderer_MoveWithCollision(Actor *self);

#endif
