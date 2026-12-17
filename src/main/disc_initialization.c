#include "ps1_libds.h"
#include "main_disc_queue_maintenance.h"
#include "main_disc_state_dispatch.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_disc_control_wait.h"
#include "runtime_startup.h"
#include "main_disc_initialization.h"

/* 0x80017858 */
void InitializeDiscSystem(void)
{
    DiscReadState *state = &g_discReadState;
    state->readMode = 0xA0;
    state->readStatus = 0;
    state->state = 0;
    state->control.word = 0;
    state->files.both = -1;
    state->pendingSeekOffset = 0;
    g_discAudioJobsReady.word = 0;
    g_discRequestFlags = 0;
    g_discReadStatus = 0;
    g_discFileTableSelection.word = 0;
    ClearDiscRequestQueue();
    while (DsInit() == 0) {}
    WaitAndSendDiscCommand(DslSetmode, &state->readMode, 0);
    DsReadySystemMode(0);
}

/* 0x800178E8 */
void ClearDiscRequestQueue(void)
{
    int i;
    DiscReadState *state;
    for (i = 15; i >= 0; i--) {
        g_discRequestQueue[i].state = 0;
    }
    g_discRequestWrite = g_discRequestQueue;
    g_currentDiscRequest = g_discRequestQueue;
    state = &g_discReadState;
    state->readStatus = 0;
    state->state = 0;
    state->control.word = 0;
#if MML2_REGION_JP
    g_discRequestFlags = 0;
#endif
}
