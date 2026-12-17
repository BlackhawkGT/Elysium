#include "main_disc_state_dispatch.h"

/* 0x80017D90 */
int CheckDiscReadError(DiscReadState *record)
{
    uint16_t flags = g_discRequestFlags;

    if (flags & DISC_LID_OPENED) {
        record->state = 0xB;
        record->control.word = 0;
        return -1;
    }
    if ((flags & (MAIN_DISC_WRONG_FORMAT | MAIN_DISC_EXECUTABLE_MISSING)) || g_discFileTableIndex == 0xFF) {
        record->state = 0xA;
        record->control.word = 0;
        return -1;
    }
    return 0;
}
