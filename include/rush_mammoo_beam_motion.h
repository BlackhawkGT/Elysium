#ifndef MML2_RUSH_MAMMOO_BEAM_MOTION_H
#define MML2_RUSH_MAMMOO_BEAM_MOTION_H

#include "scene_objects.h"
#include "struct_copies.h"

int GetClampedAngleDelta(unsigned a, unsigned b, int step);
void RushMammooBeam_Move(SceneObject *self);
void RushMammooBeam_TurnTowardPlayer(SceneObject *self);

#endif
