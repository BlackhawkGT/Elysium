#include "message_trigger_controllers.h"
#include "state_tables.h"

void ShowMessageNow(SmallEntity *trigger);
void ShowMessageWhenPlayerNearXZ(SmallEntity *trigger);
void ShowMessageWhenPlayerNear3D(SmallEntity *trigger);
void ShowMessageOnCrossingXForward(SmallEntity *trigger);
void ShowMessageOnCrossingXBack(SmallEntity *trigger);
void ShowMessageOnCrossingZForward(SmallEntity *trigger);
void ShowMessageOnCrossingZBack(SmallEntity *trigger);
void MessageTrigger_ShowMessageWhenAllFlagsSet(SmallEntity *trigger);
void ShowMessageForEquippedWeapon(SmallEntity *trigger);
void ShowMessageWhenFlagsMatch(SmallEntity *trigger);
void ShowMessageAfterDelay(SmallEntity *trigger);

/* 0x800F2EE8 in DAT/ST11T.BIN */
SmallEntityFunc g_messageTriggerVariants[17] = {
    ShowMessageNow,
    ShowMessageWhenPlayerNearXZ,
    ShowMessageWhenPlayerNear3D,
    ShowMessageOnCrossingXForward,
    ShowMessageOnCrossingXBack,
    ShowMessageOnCrossingZForward,
    ShowMessageOnCrossingZBack,
    MessageTrigger_ShowMessageWhenAllFlagsSet,
    ShowMessageOnCrossingXForward,
    ShowMessageOnCrossingXBack,
    ShowMessageOnCrossingZForward,
    ShowMessageOnCrossingZBack,
    ShowMessageForEquippedWeapon,
    ShowMessageWhenFlagsMatch,
    ShowMessageAfterDelay,
    ShowMessageWhenPlayerNearXZ,
    ShowMessageWhenPlayerNear3D,
};
