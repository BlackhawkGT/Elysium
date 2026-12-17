#ifndef MML2_RUSH_MAMMOO_COLLISION_H
#define MML2_RUSH_MAMMOO_COLLISION_H

#include "hit_record.h"
#include "struct_copies.h"

#define g_hitCapsuleEnd (*(PaddedShortVector *)FAST_MEMORY(0x1F800128))
void RushMammoo_SetHitCapsules(Actor *self, int defeated);

#endif
