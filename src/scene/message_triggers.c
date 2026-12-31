#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "message_trigger_controllers.h"
#include "scene_message_triggers.h"
#include "short_entity_states.h"

/* 0x800F60C8 */
void UpdateMessageTrigger(SmallEntity *trigger)
{
    if (g_playerLife < 0) {
        RemoveSmallEntity(trigger);
        return;
    }
    switch (trigger->state) {
        case 0:
            if ((g_storyProgress & 0xFF) > (signed char)trigger->spawn.settings.spawnSetting3) {
                RemoveSmallEntity(trigger);
                return;
            }
            ++trigger->state;
        case 1:
            if (g_eventSceneFlags || g_dialogueEvent.active)
                break;
            if (trigger->extra.gameFlag != -1 && IsGameFlagSet((uint16_t)trigger->extra.gameFlag)) {
                RemoveSmallEntity(trigger);
                return;
            }
            g_messageTriggerVariants[trigger->variant](trigger);
            break;
        case 2:
            RemoveSmallEntity(trigger);
            break;
    }
}

/* 0x800F6624 */
void MessageTrigger_ShowMessageWhenAllFlagsSet(SmallEntity *trigger)
{
    *(signed char *)&trigger->spawn.settings.spawnSetting4 = -1;
    ShowMessageWhenFlagsMatch(trigger);
}

/* 0x800FAFFC */
void ShowMessageWhenFlagsMatch(SmallEntity *trigger)
{
    int mustBeSet = (signed char)trigger->spawn.settings.spawnSetting4;
    unsigned matchCount = 0;
    short *flag = (short *)&trigger->position;
    unsigned count = 2;
    do {
        if (*flag != -1) {
            if (mustBeSet & 1)
                matchCount += IsGameFlagSet(*flag);
            else
                matchCount += (unsigned)IsGameFlagSet(*flag) ^ 1u;
        } else
            ++matchCount;
        ++flag;
        mustBeSet >>= 1;
    } while (count-- > 0);
    if (matchCount == 3)
        ShowMessageAndSetFlag(trigger);
}

/* 0x800FB0C0 */
void ShowMessageAfterDelay(SmallEntity *trigger)
{
    if (!trigger->position.x) {
        ShowMessageAndSetFlag(trigger);
        return;
    }
    --trigger->position.x;
}

/* 0x800F61CC */
void ShowMessageNow(SmallEntity *trigger)
{
    ShowMessageAndSetFlag(trigger);
}
