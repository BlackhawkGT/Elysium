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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_message_triggers_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1001T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST10T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1101T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST11T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST12T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST13T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST14T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST15T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST16T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST17T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1D01T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1DT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST1ET.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST26T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST27T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST28T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST2BT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST2DT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST2ET.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST2FT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3001T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST30T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST31T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3302T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST33T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST34T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3501T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST35T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST36T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST37T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST38T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3BT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3C01T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST3CT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST40T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST41T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST42T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST43T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST44T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST48T.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {"DAT/ST4CT.BIN", (void *)&g_messageTriggerVariants, sizeof(g_messageTriggerVariants)},
    {0},
};
