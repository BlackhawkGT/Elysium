#ifndef MML2_GLYDE_DRACHE_SCENE_MOTION_H
#define MML2_GLYDE_DRACHE_SCENE_MOTION_H
#include "entity.h"
typedef union DracheSceneMotionData {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, velocity.x)];
        uint32_t velocityXY;
        int16_t velocityZ;
        int16_t travelHeading;
        uint32_t accelerationXY;
    } motion;
} DracheSceneMotionData;
#define DRACHE_SCENE_MOTION(model) (((DracheSceneMotionData *)(model))->motion)
void GlydeDrache_MoveForward(Model *self);
void GlydeDrache_FollowSceneCues(Model *self);
#endif
