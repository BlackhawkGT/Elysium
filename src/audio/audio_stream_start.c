#include "ps1_libapi.h"
#include "audio_data.h"
#include "audio_functions.h"
#include "audio_voice_parameters.h"
#include "main_threads.h"

/* 0x80020E40 */
struct StreamCommandVoice *StartStreamChannel(int channel, void *bank, int source, int mode)
{
    struct StreamCommandVoice *voice;
    const StreamSourceHeader *header;
    int i;
    int period;

    EnterCriticalSection();
    voice = &g_streamChannels[channel];
    header = bank;
    voice->commandStart = (const uint8_t *)(header + 1);
    voice->command = (const uint8_t *)(header + 1);
    voice->nextEventDelay = 1;
    voice->eventTimer = 0;
    voice->loopStart = 0;
    voice->trackIndex = 0;
    voice->lastEvent = 0;
    voice->loopCount = 0;
    voice->loopForever = 0;
    voice->parameterNumber = 0;
    voice->parameterNumberLow = 0;
    voice->loopPhase = 0;
    voice->mode = mode;
    voice->fadeTrackMask = 0;
    voice->fadeChannel = 0;
    voice->priority = (voice->priority & 0xf0) | source;
    for (i = 0; i < 16U - (g_audioState.playbackFlags >> 7); i++) {
        voice->tracks[i].pan = AUDIO_PAN_CENTER;
    }
    voice->eventCursor.whole = 0;
    voice->eventCount = 0;
    voice->ticksPerBeat = header->ticksPerBeat;
    period = header->tempo * 1000 / header->ticksPerBeat;
    voice->tickLength = period;
#if MML2_REGION_US
    if (period < 2400000) {
        voice->tickLength = 2400000;
    }
#endif
    voice->tickTimer = voice->tickLength;
    g_playingStreamChannels |= 1 << channel;
    ExitCriticalSection();
    return voice;
}

/* 0x80020FB8 */
struct StreamCommandVoice *StartStreamWithFadeIn(int channel, void *bank, int source, int mode, int fadeTrackMask,
                                                 int fadeChannel)
{
    struct StreamCommandVoice *voice;
    const StreamSourceHeader *header;
    int i;
    int period;

    EnterCriticalSection();
    voice = &g_streamChannels[channel];
    header = bank;
    voice->commandStart = (const uint8_t *)(header + 1);
    voice->command = (const uint8_t *)(header + 1);
    voice->nextEventDelay = 1;
    voice->eventTimer = 0;
    voice->loopStart = 0;
    voice->trackIndex = 0;
    voice->lastEvent = 0;
    voice->loopCount = 0;
    voice->loopForever = 0;
    voice->parameterNumber = 0;
    voice->parameterNumberLow = 0;
    voice->loopPhase = 0;
    voice->mode = mode;
    voice->priority = (voice->priority & 0xf0) | source;
    voice->fadeTrackMask = fadeTrackMask;
    voice->fadeChannel = fadeChannel;
    for (i = 0; i < 16U - (g_audioState.playbackFlags >> 7); i++) {
        voice->tracks[i].pan = AUDIO_PAN_CENTER;
    }
    voice->eventCursor.whole = 0;
    voice->eventCount = 0;
    voice->ticksPerBeat = header->ticksPerBeat;
    period = header->tempo * 1000 / header->ticksPerBeat;
#if MML2_REGION_JP
    g_playingStreamChannels |= 1 << channel;
#endif
    voice->tickLength = period;
#if MML2_REGION_US
    if (period < 2400000) {
        voice->tickLength = 2400000;
    }
#endif
    voice->tickTimer = voice->tickLength;
#if MML2_REGION_US
    g_playingStreamChannels |= 1 << channel;
#endif
    ExitCriticalSection();
    return voice;
}
