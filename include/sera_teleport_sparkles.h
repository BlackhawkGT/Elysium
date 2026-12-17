#ifndef MML2_SERA_TELEPORT_SPARKLES_H
#define MML2_SERA_TELEPORT_SPARKLES_H

#include "scalar_types.h"

typedef struct {
    short x, y, z, angle;
} Sparkle;

typedef struct {
    short done;
    short count;
    Sparkle sparkles[16];
    uint8_t sizes[16];
    uint8_t timer[16];
} SparkleSet;

#endif
