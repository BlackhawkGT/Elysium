#ifndef MML2_SCENE_MESSAGE_TRIGGERS_H
#define MML2_SCENE_MESSAGE_TRIGGERS_H

#include "entity.h"

void ShowMessageAndSetFlag(SmallEntity *trigger);
void StartDialogueAndSetFlag(SmallEntity *trigger);
void BeginDialogueAndSetFlag(SmallEntity *trigger);
void RunDialogueTriggerEvent(SmallEntity *trigger);
void ShowMessageWhenFlagsMatch(SmallEntity *trigger);
void ShowMessageOnCrossingXForward(SmallEntity *trigger);
void ShowMessageOnCrossingXBack(SmallEntity *trigger);
void ShowMessageOnCrossingZForward(SmallEntity *trigger);
void ShowMessageOnCrossingZBack(SmallEntity *trigger);
void MessageTrigger_ShowMessageWhenAllFlagsSet(SmallEntity *trigger);
void ShowMessageForEquippedWeapon(SmallEntity *trigger);
void ShowMessageNow(SmallEntity *trigger);

#include "game_globals.h"
#endif
