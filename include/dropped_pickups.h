#ifndef MML2_DROPPED_PICKUPS_H
#define MML2_DROPPED_PICKUPS_H

#include "scalar_types.h"

typedef struct DropRow {
    uint8_t counts[7];
    uint8_t chance;
} DropRow;

extern DropRow g_dropTables[54][3];

#endif
