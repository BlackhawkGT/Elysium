#include "main_disc_restart_state.h"

/* 0x8001ABF0 */
void ProcessDiscRestart(DiscReadState *state)
{
    switch (state->control.bytes.step) {
        case 0:
            state->control.bytes.step = 1;
            SuspendTask(0);
            SuspendTask(1);
            SuspendTask(2);
            CreateCooperativeTask(3, RunDiscRestartTask);
            g_discRequestFlags &= ~DISC_DRIVE_BUSY;
            state->discReady = 0;
            break;
        case 1:
            if (g_discRequestFlags & DISC_LID_OPENED) {
                state->control.bytes.step = 2;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_LID_OPENED) == 0) {
                state->control.bytes.step = 3;
                state->discReady = 1;
            }
            break;
        case 3:
            if (state->discReady == 0) {
                state->control.bytes.step = 4;
            }
            break;
        case 4:
            CheckMainDisc();
            *(uint32_t *)&state->control = 0;
            state->state = g_currentDiscRequest->state;
            break;
    }
}
