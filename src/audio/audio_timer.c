#include "audio_data.h"
#include "audio_sequence_timer.h"
#include "audio_timer.h"
#include "ps1_libapi.h"

/* 0x8001D714 */
void InitializeAudioTimer(void)
{
    StopRCnt(ROOT_COUNTER_2);
    EnterCriticalSection();
    g_audioState.timerEventHandle =
        OpenEvent(ROOT_COUNTER_2, AUDIO_TIMER_EVENT, AUDIO_TIMER_INTERRUPT, UpdateSequencePlayback);
    ExitCriticalSection();
    SetRCnt(ROOT_COUNTER_2, AUDIO_TIMER_PERIOD, AUDIO_TIMER_INTERRUPT);
    EnableEvent(g_audioState.timerEventHandle);
    StartRCnt(ROOT_COUNTER_2);
}

/* 0x8001D798 */
void StopAudioTimer(void)
{
    StopRCnt(ROOT_COUNTER_2);
    DisableEvent(g_audioTimerEvent);
}
