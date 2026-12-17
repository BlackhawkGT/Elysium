#ifndef MML2_MESSAGE_TRIGGERS_NEAR_PLAYER_H
#define MML2_MESSAGE_TRIGGERS_NEAR_PLAYER_H

#include "entity.h"

void TutorialHints_StartDialogueIfPlayerNearXZ(SmallEntity *self);
void TutorialHints_StartDialogueIfPlayerNear3D(SmallEntity *self);
void ShowMessageWhenPlayerNearXZ(SmallEntity *trigger);
void ShowMessageWhenPlayerNear3D(SmallEntity *trigger);

#endif
