#ifndef MML2_MESSAGE_TRIGGERS_NEAR_PLAYER_H
#define MML2_MESSAGE_TRIGGERS_NEAR_PLAYER_H

#include "entity.h"

#define VECTOR_DECL          \
    EntityPosition position; \
    int radius
#define VECTOR_FILL(p)                                           \
    radius = *(signed char *)&(p)->spawn.settings.spawnSetting4; \
    position.x.value = (int)(p)->position.x * 65536;             \
    position.y.value = (int)(p)->position.y * 65536;             \
    position.z.value = (int)(p)->position.z * 65536

void TutorialHints_StartDialogueIfPlayerNearXZ(SmallEntity *self);
void TutorialHints_StartDialogueIfPlayerNear3D(SmallEntity *self);
void ShowMessageWhenPlayerNearXZ(SmallEntity *trigger);
void ShowMessageWhenPlayerNear3D(SmallEntity *trigger);

#endif
