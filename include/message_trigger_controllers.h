#ifndef MML2_MESSAGE_TRIGGER_CONTROLLERS_H
#define MML2_MESSAGE_TRIGGER_CONTROLLERS_H

#include "callbacks.h"
#include "entity.h"
#include "state_tables.h"

extern SmallEntityFunc g_messageTriggerVariants[];
extern SmallEntityFunc g_tutorialHintVariants[];

void UpdateMessageTrigger(SmallEntity *trigger);
void UpdateTutorialHints(SmallEntity *self);

#endif
