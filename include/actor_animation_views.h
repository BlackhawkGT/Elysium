#ifndef MML2_ACTOR_ANIMATION_VIEWS_H
#define MML2_ACTOR_ANIMATION_VIEWS_H

#include "entity.h"

/* One frame of an entity's animationFrames list, copied onto animationPose, frameTimer, animationEvents and
   animationStatus. */
typedef struct AnimationFrame {
    uint8_t pose;
    uint8_t duration;
    uint8_t events;
    uint8_t status;
} AnimationFrame;

typedef union ActorAnimationState {
    struct {
        uint8_t animationPose;
        uint8_t frameTimer;
        uint8_t animationEvents;
        uint8_t animationStatus;
    } values;
    uint32_t word;
} ActorAnimationState;

typedef union ActorAnimationData {
    Actor actor;
    struct {
        uint8_t _00[offsetof(Actor, animationPose)];
        ActorAnimationState state;
    } primaryAnimation;
} ActorAnimationData;

#define ACTOR_ANIMATION_DATA(actor) ((ActorAnimationData *)(actor))

#endif
