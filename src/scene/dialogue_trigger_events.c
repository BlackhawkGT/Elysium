#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scene_message_triggers.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_video_task.h"

/* 0x800F6780 */
void ShowMessageAndSetFlag(SmallEntity *trigger)
{
    ResetMessageBox(4, 1);
    WriteOriginalStackAfterMessageTrigger(trigger, OpenMessageBox(4, g_loadedMessages, trigger->spawn.values.spawnValue)); /* original stack */
    trigger->state = 2;
    if (trigger->extra.gameFlag != -1)
        SetGameFlag(trigger->extra.gameFlag);
}

/* 0x800F5720 */
void RunDialogueTriggerEvent(SmallEntity *trigger)
{
    int canStartDialogue = 1;
    switch (trigger->state) {
        case 0:
            if (!g_eventSceneFlags && !g_dialogueEvent.active) {
                ResetSceneViewState();
                ++trigger->state;
            }
            return;
        case 1:
            if (!TryEnterPlayerEventState())
                ++trigger->state;
            return;
        case 2:
            if ((trigger->spawn.settings.spawnSetting3 & 1) && g_screenFadeDirection)
                canStartDialogue = 0;
            if (canStartDialogue) {
                BeginDialogueAndSetFlag(trigger);
                ++trigger->state;
            }
            return;
        case 3:
            if (!g_dialogueEvent.active) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerAirborne = 0;
                RemoveSmallEntity(trigger);
            }
    }
}
