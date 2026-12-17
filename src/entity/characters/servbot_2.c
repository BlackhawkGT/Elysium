#include "scalar_types.h"
#include "entity.h"
#include "random.h"
#include "servbot.h"

/* 0x800EE7F8 */
void Servbot_PickRandomTurn(Actor *self)
{
    uint32_t turnKind;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ServbotData *data = SERVBOT_DATA(self);
    if (((signed char)self->spawn.settings.spawnSetting2 & 0x80) == 0) {
        turnKind = self->spawn.settings.spawnSetting2 & 7;
        switch (turnKind) {
            case 0:
            case 4:
                data->lookMode = 1;
                break;
            case 1:
            case 2:
            case 5:
            case 6:
                data->lookMode = g_servbotTurnChoices[turnKind][NEXT_RANDOM2() & 7];
                break;
        }
    }
}
