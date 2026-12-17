#ifndef MML2_SERA_DASH_ORB_STATES_H
#define MML2_SERA_DASH_ORB_STATES_H

#include "scene_objects.h"

#define SERA_DASH_ORB_DATA(e) ((SeraDashOrbData *)&(e)->data)

typedef void (*SeraDashOrbAction)(SceneObject *self, SeraDashOrbData *data);

extern SeraDashOrbAction g_seraDashOrbStates[3];

#endif
