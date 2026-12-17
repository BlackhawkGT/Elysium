#ifndef MML2_RETAINED_ACTOR_MAP_HELPERS_H
#define MML2_RETAINED_ACTOR_MAP_HELPERS_H

#include "scalar_types.h"

typedef struct ActorMapContactWork {
    uint8_t _00[0x11];
    uint8_t collisionFlags;
    uint8_t _12[0x0E];
} ActorMapContactWork;

typedef struct ActorLinkedFlagsWork {
    uint32_t flags;
    uint8_t _04[4];
    const uint32_t *flagsSource;
    uint8_t _0C[0x14];
} ActorLinkedFlagsWork;

#endif
