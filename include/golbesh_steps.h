#ifndef MML2_GOLBESH_STEPS_H
#define MML2_GOLBESH_STEPS_H

#include "state_tables.h"

extern ActorFunc g_golbeshLiftedSteps[];
void Golbesh_RunLiftedStep(Actor *self);
SceneObject *Golbesh_FireSprayShot(Actor *self, int extraPitch, int extraHeading, int alternate);

#endif
