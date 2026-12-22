#ifndef MML2_JOE_RETAINED_H
#define MML2_JOE_RETAINED_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "handler_tables.h"

typedef struct JoeRetainedData {
    FaceMotion face;
    uint8_t talking;
    signed char previousPose;
    uint8_t animationStartFrame;
    uint8_t spare[13];
} JoeRetainedData;

extern CollisionShape g_joeUnusedCollisionShape;
extern Handler g_joeUnusedStates[1];

#endif
