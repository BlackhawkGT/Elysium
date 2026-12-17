#ifndef MML2_ACTOR_PART_FLAGS_H
#define MML2_ACTOR_PART_FLAGS_H

#include "entity.h"

typedef union ActorPartFlags {
    ActorPart part;
    struct {
        uint8_t positionJoint;
        signed char parent;
        uint8_t joint;
        signed char display;
    } signedFlags;
} ActorPartFlags;

#define ACTOR_PART_DATA(part) ((ActorPartFlags *)&(part))

#endif
