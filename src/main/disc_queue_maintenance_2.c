#include "main_disc_queue_maintenance.h"
#include "main_disc_queue_dispatch.h"

/* 0x8001B0AC */
void ShiftDiscRequestQueue(void)
{
    MainDiscRequest *request = g_discRequestQueue;
    uint32_t i;

    for (i = 0; i < 15; i++) {
        request->state = request[1].state;
        request->step = request[1].step;
        request->fileIndex = request[1].fileIndex;
        request->sector = request[1].sector;
        request->args = request[1].args;
        request++;
    }
    request->state = 0;
    g_discReadState.control.word = 0;
    g_discRequestWrite--;
    g_discReadState.state = g_currentDiscRequest->state;
    if (g_currentDiscRequest->state == 0) {
        g_discRequestFlags &= ~DISC_REQUESTS_QUEUED;
    }
}
