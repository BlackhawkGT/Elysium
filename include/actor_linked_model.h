#ifndef MML2_ACTOR_LINKED_MODEL_H
#define MML2_ACTOR_LINKED_MODEL_H

#include "collision_shape.h"
#include "entity.h"

typedef struct ActorLinkedModelData {
    Actor *owner;
    uint32_t _04[3];
} ActorLinkedModelData;

extern CollisionShape g_actorLinkedModelCollisionShape;

void UpdateActorLinkedModel(Model *self);

#endif
