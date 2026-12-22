#ifndef MML2_JOE_STEPS_H
#define MML2_JOE_STEPS_H

#include "collision_shape.h"
#include "entity.h"
#include "event_scene.h"
#include "handler_tables.h"
#include "state_tables.h"

typedef struct JoeData {
    FaceMotion face;
    uint8_t talking;
    uint8_t unused;
    uint8_t animationStartFrame;
    uint8_t previousPose;
    uint8_t spare[12];
} JoeData;

#define JOE_DATA(e) ((JoeData *)&(e)->data)

extern Handler g_joeStates[3];
extern void (*g_joeSteps[2])(Actor *self, JoeData *track);
extern CollisionShape g_joeCollisionShape;
extern CollisionCylinder g_joeExtraCollisionShapes[1];
void Joe_RunStep(Actor *self, JoeData *track);

#endif
