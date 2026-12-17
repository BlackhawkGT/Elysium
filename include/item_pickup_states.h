#ifndef MML2_ITEM_PICKUP_STATES_H
#define MML2_ITEM_PICKUP_STATES_H

#include "entity.h"

extern void (*g_itemPickupStates[2])(Model *self);

void ItemPickup_Init(Model *self);
void ItemPickup_WaitForPickup(Model *self);

#endif
