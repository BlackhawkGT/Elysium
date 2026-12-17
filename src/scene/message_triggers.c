#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "message_trigger_controllers.h"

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
