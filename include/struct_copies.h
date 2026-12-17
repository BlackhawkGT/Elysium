#ifndef MML2_STRUCT_COPIES_H
#define MML2_STRUCT_COPIES_H

#include "entity.h"
#include "scalar_types.h"

typedef struct EntityFacing {
    EntityRotation rotation;
    int16_t moveHeading;
} EntityFacing;
#define COPY_FACING(destination, source) (*(EntityFacing *)&(destination) = *(EntityFacing *)&(source))
#define SAVE_PREVIOUS_FACING(entity) \
    (*(EntityFacing *)&(entity)->previousRotation = *(EntityFacing *)&(entity)->rotation)

typedef struct MatrixCopy {
    uint32_t v[8];
} MatrixCopy;
typedef struct RecoveredShortVector3 {
    int16_t x;
    int16_t y;
    int16_t z;
} RecoveredShortVector3;
typedef struct ResidualVector {
    int16_t x, y, z, pad;
} ResidualVector;
typedef struct PackedAngleVector {
    int x, z;
} PackedAngleVector;

typedef struct {
    uint32_t x, y, z;
} EffectPosition;

typedef struct NeighborPosition {
    uint32_t x, y, z;
} NeighborPosition;

typedef struct TrailVector {
    int16_t x, y, z, pad;
} TrailVector;

typedef union HeadingVector {
    PackedAngleVector result;
    ResidualVector parts;
    PaddedShortVector point;
    EntityRotation angles;
} HeadingVector;

typedef struct WorldPoint {
    int x, y, z;
} WorldPoint;

typedef struct LongVector {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} LongVector;

/* A point whose x and y are also read as one word, as GPU packets take them. */
typedef union PackedPoint {
    PaddedShortVector coordinates;
    struct {
        uint32_t xy;
        uint16_t z;
        int16_t pad;
    } packed;
} PackedPoint;

typedef struct ArcVelocity {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t w;
} ArcVelocity;

#endif
