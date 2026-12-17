#ifndef MML2_PICKUP_STATES_H
#define MML2_PICKUP_STATES_H

struct Model;
struct DroppedPickupData;

typedef void (*DroppedPickupStateFunc)(struct Model *, struct DroppedPickupData *);

extern DroppedPickupStateFunc g_droppedPickupStates[4];

#endif
