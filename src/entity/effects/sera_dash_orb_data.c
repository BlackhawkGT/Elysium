#include "scene_objects.h"
#include "sera_dash_orb_states.h"
#include "state_tables.h"

void SeraDashOrb_Init(SceneObject *self, SeraDashOrbData *data);
void SeraDashOrb_FollowPart(SceneObject *self, SeraDashOrbData *data);
void SeraDashOrb_CountDownAndRemove(SceneObject *self, SeraDashOrbData *data);

/* 0x800FB650 */
SeraDashOrbAction g_seraDashOrbStates[] = {
    SeraDashOrb_Init,
    SeraDashOrb_FollowPart,
    SeraDashOrb_CountDownAndRemove,
};
