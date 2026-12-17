/* The pose of the model being animated, kept in fast memory from 0x1F8000E0. The animation code unpacks the current
   frame into it, update functions adjust it (a head turned toward the player), and the part matrices are built from
   it. */
#ifndef MML2_POSE_H
#define MML2_POSE_H

#include "scalar_types.h"
#include "struct_copies.h"
#include "texture_coords.h"

/* Angles in 4096ths of a turn. */
typedef struct PartAngles {
    int16_t pitch;
    int16_t heading;
    int16_t roll;
    int16_t pad;
} PartAngles;

typedef struct PosePosition {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t pad;
} PosePosition;

typedef struct Pose {
    PosePosition root; /* where the root part sits */
    PartAngles parts[24];
} Pose;

typedef union ModelWork {
    Pose pose;
    int16_t poseValues[sizeof(Pose) / sizeof(int16_t)];
    union {
        int32_t signedValue;
        uint32_t value;
    } drawFlags;
} ModelWork;

#define g_modelWork (*(ModelWork *)FAST_MEMORY(0x1F8000E0))
#define g_pose (*(Pose *)FAST_MEMORY(0x1F8000E0))
/* The part angles on their own; some functions reach them through this pointer instead of g_pose. */
#define g_poseParts ((PartAngles *)FAST_MEMORY(0x1F8000E8))

typedef union SecondaryModelWork {
    Pose pose;
    int16_t poseValues[sizeof(Pose) / sizeof(int16_t)];
    WorldPoint projectedPoint;
} SecondaryModelWork;

#define g_secondaryModelWork (*(SecondaryModelWork *)FAST_MEMORY(0x1F800160))
#define g_secondaryPose (g_secondaryModelWork.pose)

#endif
