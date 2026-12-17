#include "message_trigger_controllers.h"
#include "message_triggers_near_player.h"
#include "scene_message_triggers.h"
#include "state_tables.h"

void TutorialHints_StartDialogueNow(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingXForward(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingXBack(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingZForward(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingZBack(SmallEntity *trigger);
void TutorialHints_StartDialogueWhenAllFlagsSet(SmallEntity *self);
void TutorialHints_StartDialogueForEquippedWeapon(SmallEntity *trigger);

/* 0x800F0670 */
SmallEntityFunc g_tutorialHintVariants[] = {
    TutorialHints_StartDialogueNow,
    TutorialHints_StartDialogueIfPlayerNearXZ,
    TutorialHints_StartDialogueIfPlayerNear3D,
    TutorialHints_StartDialogueOnCrossingXForward,
    TutorialHints_StartDialogueOnCrossingXBack,
    TutorialHints_StartDialogueOnCrossingZForward,
    TutorialHints_StartDialogueOnCrossingZBack,
    TutorialHints_StartDialogueWhenAllFlagsSet,
    TutorialHints_StartDialogueOnCrossingXForward,
    TutorialHints_StartDialogueOnCrossingXBack,
    TutorialHints_StartDialogueOnCrossingZForward,
    TutorialHints_StartDialogueOnCrossingZBack,
    TutorialHints_StartDialogueForEquippedWeapon,
};
