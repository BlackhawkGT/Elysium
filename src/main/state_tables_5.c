#include "main_tables.h"

/* 0x8001A1DC */
int GetFreeMusicJobSlot(void)
{
    DiscAudioJobsReady *status = &g_discAudioJobsReady;

    if (status->ready.musicJobs[0] == 0) {
        return 0;
    }
    if (status->ready.musicJobs[1] == 0) {
        return 1;
    }
    return -1;
}
