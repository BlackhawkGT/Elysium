#include "main_disc_fade_callback.h"

/* 0x8001AA5C */
void DiscVoiceReadCallback(uint8_t interrupt, uint8_t *result)
{
    DiscReadState *state = &g_discReadState;

    switch (interrupt) {
        case DslComplete:
            if (state->fadeStep <= 0) {
                FadeDiscVolumeFromZero(state->volume);
                state->fadeStep = 0;
            } else {
                FadeDiscVolumeFromZero((state->volume * state->fadeLevel) >> 7);
            }
            state->readStatus = 3;
            break;
        case DslDiskError:
            state->control.word = 0;
            g_discReadStatus |= 2;
            g_discRequestFlags |= DISC_ERROR;
            break;
    }
}
