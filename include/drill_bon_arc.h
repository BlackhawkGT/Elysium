#ifndef MML2_DRILL_BON_ARC_H
#define MML2_DRILL_BON_ARC_H

#include "struct_copies.h"

typedef union TargetSpot {
    WorldPoint v;
    EntityPosition position;
    short s[6];
} TargetSpot;

#endif
