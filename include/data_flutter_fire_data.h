#ifndef MML2_DATA_FLUTTER_FIRE_DATA_H
#define MML2_DATA_FLUTTER_FIRE_DATA_H

#include "scalar_types.h"

typedef struct DataPathPoint {
    int16_t x, y, z;
    uint16_t link;
} DataPathPoint;

#define DATA_PATH_POINT(data, table)                                                                      \
    ((DataPathPoint *)((data)->path * 8 * sizeof(DataPathPoint) + (data)->point * sizeof(DataPathPoint) + \
                       (uintptr_t)(table)))

#endif
