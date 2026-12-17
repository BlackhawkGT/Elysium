#ifndef MML2_GROUND_IMPACT_RING_VIEW_H
#define MML2_GROUND_IMPACT_RING_VIEW_H

#include "entity.h"

typedef union GroundImpactRingUnit {
    Unit unit;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        uint32_t xy;
        uint16_t z;
        uint8_t _16[0x12];
    } position;
} GroundImpactRingUnit;

#define GROUND_IMPACT_RING_DATA(self) ((GroundImpactRingUnit *)(self))

#endif
