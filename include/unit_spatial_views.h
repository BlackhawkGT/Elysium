#ifndef MML2_UNIT_SPATIAL_VIEWS_H
#define MML2_UNIT_SPATIAL_VIEWS_H

#include "struct_copies.h"

typedef union UnitSpatialData {
    Unit object;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        ResidualVector position;
    } motion;
} UnitSpatialData;

#define UNIT_SPATIAL_DATA(unit) ((UnitSpatialData *)(unit))

#endif
