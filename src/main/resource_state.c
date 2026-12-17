#include "main_resource_state.h"

/* 0x8001DC9C */
int ResetSequenceChannelActivity(AudioState *callbackSelf)
{
    uint32_t flags = g_playingLoopingSounds;
    LoopingSound *record = g_loopingSounds;

    while (flags != 0) {
        if ((int32_t)flags < 0) {
            record->active = 0;
        }
        flags <<= 1;
        record++;
    }
    g_keepLoopingSounds = 0;
    return 0;
}
