#ifndef MML2_BLITZKRIEG_LINKED_POSE_H
#define MML2_BLITZKRIEG_LINKED_POSE_H

#include "scalar_types.h"

typedef struct FollowPosition {
    uint32_t x, y, z;
} FollowPosition;

typedef struct FollowMatrix {
    uint32_t v[8];
} FollowMatrix;

#endif
