#ifndef MML2_AQUA_BLASTER_STREAM_H
#define MML2_AQUA_BLASTER_STREAM_H

#include "entity.h"

typedef struct SparkPoint {
    short x, y, z, w;
} SparkPoint;

typedef struct SparkTrail {
    short n, live;
    SparkPoint pos[10];
    SparkPoint vel[10];
} SparkTrail;

void DrawAquaBlasterStreamTrail(Model *self, SparkTrail *sparks, int fading);

typedef void (*AquaBlasterStreamFunc)(Model *self, SparkTrail *data);
extern AquaBlasterStreamFunc g_aquaBlasterStreamStates[];

#endif
