#ifndef MML2_DROPSHIP_PARACHUTE_H
#define MML2_DROPSHIP_PARACHUTE_H

#include "entity.h"
#include "small_actors.h"

#define DROPSHIP_PARACHUTE_DATA(e) ((DropshipParachuteData *)&(e)->data)

/* The cord drawn from the dropship to its parachute. */
typedef struct ParachuteCordData {
    Actor *dropship;
    Actor *parachute;
} ParachuteCordData;

#define PARACHUTE_CORD_DATA(e) ((ParachuteCordData *)&(e)->data)

typedef void (*DropshipParachuteAction)(Actor *self, DropshipParachuteData *data);
typedef void (*ParachuteCordAction)(Unit *self, ParachuteCordData *cord);

extern DropshipParachuteAction g_dropshipParachuteStates[];

void UpdateDropshipParachute(Actor *self);
void DropshipParachute_Init(Actor *self, DropshipParachuteData *data);
void DropshipParachute_FollowParent(Actor *self, DropshipParachuteData *data);

#endif
