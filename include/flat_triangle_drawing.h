#ifndef MML2_FLAT_TRIANGLE_DRAWING_H
#define MML2_FLAT_TRIANGLE_DRAWING_H

#include "struct_copies.h"
#include "work_point.h"

/* One corner of a ground debris shard. The angle offsets are in 64ths of a turn. */
typedef struct DebrisShardCorner {
    signed char radius;
    signed char angleOffset;
    signed char pitchOffset;
    uint8_t _03;
} DebrisShardCorner;

void DrawRotatedFlatTriangle(const int16_t *position, uint32_t angles, uint32_t color,
                             const DebrisShardCorner *offsets);

#endif
