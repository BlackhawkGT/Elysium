#ifndef MML2_GALGALFUMMI_TONGUE_SEGMENT_H
#define MML2_GALGALFUMMI_TONGUE_SEGMENT_H

#include "entity.h"
#include "hit_record.h"

typedef struct GalgalfummiTongueSegment {
    EntityMatrix matrix;
    uint16_t flags, reserved22;
    Model *parent;
    HitRecord hit;
    uint32_t projectedRing[4];
    uint32_t *parentRing;
    int16_t radius, length;
    struct EntityBody *owner;
    uint8_t _4C[12];
} GalgalfummiTongueSegment;

/* While a segment draws, fast memory at 0x1F800100 holds the segment's ring of four screen points, the next ring's
   points, their depths and their colors. */
typedef struct TongueRing {
    uint32_t points[4];
    uint32_t nextPoints[4];
    int depths[4];
    uint32_t colors[4];
} TongueRing;

#define g_tongueVertices ((SVECTOR *)FAST_MEMORY(0x1F8000E8))
#define g_tongueRing (*(TongueRing *)FAST_MEMORY(0x1F800100))

extern uint32_t g_galgalfummiTongueColors[4];

void GalgalfummiTongue_FollowParent(Model *self);
void GalgalfummiTongue_DrawGeometry(Model *self);

#endif
