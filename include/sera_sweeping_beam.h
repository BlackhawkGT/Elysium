#ifndef MML2_SERA_SWEEPING_BEAM_H
#define MML2_SERA_SWEEPING_BEAM_H

#include "scene_objects.h"

typedef union SeraSweepingBeamObject {
    SceneObject object;
    struct {
        uint8_t _00[offsetof(SceneObject, mapCollision)];
        SeraChildRingData seraChildRing;
    } work;
} SeraSweepingBeamObject;

typedef int (*SeraSweepingBeamState)(SceneObject *, SeraChildRingData *);

extern SeraSweepingBeamState g_seraSweepingBeamStates[3];

int SeraSweepingBeam_SpawnChildRing(SceneObject *self, SeraChildRingData *data);
int SeraSweepingBeam_SweepBeamTowardPlayer(SceneObject *self, SeraChildRingData *beam);
int SeraSweepingBeam_TestBeamAgainstEntities(SceneObject *self, SeraChildRingData *beam);
void RemoveSeraSweepingBeamWithChildren(SceneObject *self, SeraChildRingData *data);

#endif
