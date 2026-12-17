#include "ps1_libds.h"
#include "main_disc_stream_state.h"

/* 0x8001B050 */
void SetDiscReadMode(DiscReadState *state, uint32_t mode)
{
    uint32_t changed = state->readMode;
    uint16_t status;

    state->readMode = mode;
    changed &= 0x80;
    changed ^= mode & 0x80;
    WaitAndSendDiscCommand(DslSetmode, &state->readMode, 0);
    status = 3;
    if (changed == 0) {
        status = 1;
    }
    state->waitFrames = status;
}

/* 0x8001B164 */
void AbortDiscRead(DiscReadState *state)
{
    g_discRequestFlags |= DISC_ERROR;
    if (state->readStatus == 2) {
        DsEndReadySystem();
    }
    state->control.word = 0;
    g_discAudioJobsReady.word = 0;
}
