#ifndef MML2_HOMING_TORPEDO_STEPS_H
#define MML2_HOMING_TORPEDO_STEPS_H

#include "scene_objects.h"

uint32_t HomingTorpedo_MoveAndCheckLifted(SceneObject *self);

extern void (*g_homingTorpedoHoverSteps[])(SceneObject *);
extern int16_t g_homingTorpedoGlowLevels[8];

#endif
