#include "balfura_geetz_gatz_data.h"
#include "boss_functions.h"
#include "game_macros.h"
#include "dialogue_event.h"
#include "entity.h"
#include "game_functions.h"
#include "random.h"

/* 0x800EC6EC */
void GeetzBattle_ShowRandomMessage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts = data->sideParts;
    uint32_t message;
    if ((data->statusData.status & GEETZ_FIRST_MESSAGE_SHOWN) == 0) {
        data->statusData.status |= GEETZ_FIRST_MESSAGE_SHOWN;
        parts->messageMask |= 2;
        message = 1;
    } else {
        message = NEXT_RANDOM2() & 3;
        if ((data->statusData.status & GEETZ_FIRST_MESSAGES_USED) == 0) {
            while ((parts->messageMask >> message) & 1) {
                ++message;
                message &= 3;
            }
            parts->messageMask |= 1 << message;
            if ((parts->messageMask & 0xf) == 0xf) {
                data->statusData.status |= GEETZ_FIRST_MESSAGES_USED;
            }
        } else {
            while ((parts->messageMask >> (message + 4)) & 1) {
                ++message;
                message &= 3;
            }
            message += 4;
            parts->messageMask |= 1 << message;
            if ((parts->messageMask & 0xf0) == 0xf0) {
                data->statusData.status &= ~GEETZ_FIRST_MESSAGES_USED;
                parts->messageMask = 0;
            }
        }
    }
    OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_geetzBattleMessages[message * 2]);
}
