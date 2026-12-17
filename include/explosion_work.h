#ifndef MML2_EXPLOSION_WORK_H
#define MML2_EXPLOSION_WORK_H

#include "scalar_types.h"

typedef struct ExplosionWork {
    int16_t brightness;
    uint16_t unused;
    signed char framesLeft[4];
    signed char angle[4];
    signed char size[4];
    signed char spread[4];
    uint8_t *texture;
} ExplosionWork;

typedef union ExplosionClusterPoint {
    struct {
        uint16_t x, y, z, size;
    } components;
    uint16_t values[4];
    struct {
        uint32_t xy, z;
    } packed;
} ExplosionClusterPoint;

typedef struct ExplosionClusterWork {
    int16_t timeLeft, activeCount;
    signed char framesLeft[4];
    ExplosionClusterPoint points[4];
} ExplosionClusterWork;

struct Model;
typedef void (*ExplosionClusterFunc)(struct Model *self, ExplosionClusterWork *data);

#endif
