#include "state_tables.h"

void WojigaironHomingOrb_Init(SceneObject *self);
void WojigaironHomingOrb_HomeInOnPlayer(SceneObject *self);
void WojigaironHomingOrb_FadeOutAndRemove(SceneObject *self);

/* 0x800F68FC in DAT/ST3302T.BIN */
SceneObjectFunc g_wojigaironHomingOrbStates[] = {
    WojigaironHomingOrb_Init,
    WojigaironHomingOrb_HomeInOnPlayer,
    WojigaironHomingOrb_FadeOutAndRemove,
};
