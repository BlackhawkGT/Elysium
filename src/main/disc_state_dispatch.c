#include "main_disc_state_dispatch.h"

/* 0x80017D38 */
void StartNextDiscRequest(DiscReadState *record)
{
    uint8_t state = g_currentDiscRequest->state;

    if (state != 0) {
        record->state = state;
        g_discStateHandlers[record->state](record);
    }
}
