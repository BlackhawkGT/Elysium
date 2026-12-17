#ifndef MML2_ACTOR_ANIMATION_STATUS_H
#define MML2_ACTOR_ANIMATION_STATUS_H

#include "entity.h"

typedef union ActorAnimationStatusData {
    Actor actor;
    struct {
        uint8_t _00[offsetof(Actor, animationPose)];
        signed char animationPose;
        uint8_t _9D[2];
        signed char animationStatus;
    } status;
} ActorAnimationStatusData;

#define ACTOR_ANIMATION_POSE(actor) (((ActorAnimationStatusData *)(actor))->status.animationPose)
#define ACTOR_ANIMATION_STATUS(actor) (((ActorAnimationStatusData *)(actor))->status.animationStatus)

#endif
