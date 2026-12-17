#ifndef MML2_BONNE_DRACHE_KIMOTOMA_STATES_H
#define MML2_BONNE_DRACHE_KIMOTOMA_STATES_H

#include "scalar_types.h"
#include "collision_shape.h"

struct Model;
struct EventScene;

extern void (*g_bonneDracheKimotomaStates[])(struct Model *self);
extern CollisionShape g_bonneDracheKimotomaCollisionShape;
void BonneDrache_Kimotoma_LandOnFloor(struct Model *self, struct EventScene *scene);
void BonneDrache_Kimotoma_AccelerateUp(struct Model *self, struct EventScene *scene);

#endif
