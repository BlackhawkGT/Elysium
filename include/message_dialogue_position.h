#ifndef MML2_MESSAGE_DIALOGUE_POSITION_H
#define MML2_MESSAGE_DIALOGUE_POSITION_H

#include "entity.h"

extern EntityPosition g_dialogueTargetPoint;

void BeginDialogueEvent(struct EntityPosition *targetPos, struct EntityRotation *targetRot, int flags, int window,
                        int messageId);

#endif
