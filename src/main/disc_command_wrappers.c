#include "ps1_libds.h"
#include "main_disc_callbacks.h"
#include "main_disc_queue.h"
#include "main_state_words.h"
#include "main_disc_volume.h"
#include "main_tables.h"

/* 0x8001AE58 */
int PauseDisc(void)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */

    if (DsCommand(DslPause, 0, DiscPauseCallback, -1) == 0) {
        return -1;
    }
    if (g_discVoicePlaybackFlags != 0) {
        FadeDiscVolumeToZero(g_discReadState.volume);
        g_discVoicePlaybackFlags = 0;
    }
    return 0;
}

/* 0x8001AF1C */
int StopDisc(void)
{
    uint8_t unused[8]; /* Dead code - this stack space is never used. */

    if (DsCommand(DslStop, 0, DiscStopCallback, -1) == 0) {
        return -1;
    }
    if (g_discVoicePlaybackFlags != 0) {
        FadeDiscVolumeToZero(g_discReadState.volume);
        g_discVoicePlaybackFlags = 0;
    }
    if (g_discReadState.readStatus == 2) {
        DsEndReadySystem();
    }
    return 0;
}
