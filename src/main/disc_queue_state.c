#include "main_tables.h"

/* 0x8001A19C */
int GetFreeSoundJobSlot(void)
{
    uint8_t *jobs = g_discAudioJobsReady.ready.soundJobs;

    if (jobs[0] == 0) {
        return 0;
    }
    if (jobs[1] == 0) {
        return 1;
    }
    return -1;
}
