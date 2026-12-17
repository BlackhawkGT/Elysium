#include "main_disc_requests.h"

/* 0x8001BBA4 */
void PauseCurrentStream(void)
{
    g_discRequestWrite->state = 5;
    g_discRequestWrite->step = 0;
    g_discReadStatus = 0;
    g_discRequestWrite++;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001BBFC */
void QueueDiscStop(void)
{
    g_discRequestWrite->state = 6;
    g_discRequestWrite->step = 0;
    g_discReadStatus = 0;
    g_discRequestWrite++;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001BC54 */
void QueueDiscSound(uint32_t sound)
{
    MainDiscRequest *request;

    g_discRequestWrite->state = 7;
    g_discRequestWrite->step = 0;
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->fileIndex = sound;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001BCB0 */
void QueueDiscAudioFade(uint32_t argument, uint32_t step, uint32_t delay)
{
    MainDiscRequest *request;

    g_discRequestWrite->state = 8;
    g_discRequestWrite->step = 0;
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->fileIndex = argument;
    request->args.fade.step = step;
    request->args.fade.delay = delay;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}
