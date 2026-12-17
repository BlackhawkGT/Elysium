#include "main_tables.h"

/* 0x8001AF9C */
int IsCurrentStreamPlaying(void)
{
    if ((g_discVoicePlaybackFlags & 1) && !(g_discRequestFlags & DISC_SEEKING))
        return 1;
    return 0;
}
