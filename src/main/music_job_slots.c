#include "main_tables.h"

/* 0x8001AF9C */
int IsCurrentStreamPlaying(void)
{
    if ((g_discVoicePlaybackFlags & 1) && !(g_discRequestFlags & DISC_SEEKING))
        return 1;
    return 0;
}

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
