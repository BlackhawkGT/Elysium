#include "ps1_libspu.h"
#include "main_audio_stream.h"
#include "audio_reverb.h"
#include "main_resource_selection.h"
#include "main_state_words.h"
#include "audio_stream_shutdown.h"
#include "main_disc_stream_buffers.h"
#include "audio_data.h"
#include "audio_voice_parameters.h"
#include "main_disc_queue_maintenance.h"

/* 0x8001C130 */
void UpdateAudioStream(DiscReadState *context)
{
    g_audioStreamHandlers[g_audioStreamState.control.bytes.state](context, &g_audioStreamState);
    ReadAudioStreamSectors(context, &g_audioStreamState);
}

/* 0x8001C5FC */
void StartAudioStream(DiscReadState *context, AudioStreamState *state)
{
    switch (state->control.bytes.phase) {
        case 0:
            state->transferPending = 1;
            state->control.bytes.phase = 1;
        case 1:
            if (state->transferPending == 0 && SpuStTransfer(SPU_ST_PLAY, 3) == SPU_ST_ACCEPT) {
                state->transferChannels = 3;
                state->control.word = 3;
            }
            break;
    }
}

/* 0x8001CBD0 */
int AudioStreamPrepareFinished(uint32_t channels, int event)
{
    if (event == SPU_ST_PREPARE) {
        if (channels & 1)
            AdvanceAudioStreamChannel(&g_audioStreamState, 0);
        if (channels & 2)
            AdvanceAudioStreamChannel(&g_audioStreamState, 1);
    }
    return 0;
}

/* 0x8001CE14 */
int AudioStreamTransferFinished(uint32_t channels, int event)
{
    if (event == SPU_ST_PLAY) {
        if (channels & 1)
            AdvanceAudioStreamChannel(&g_audioStreamState, 0);
        if (channels & 2)
            AdvanceAudioStreamChannel(&g_audioStreamState, 1);
    }
    return 0;
}

/* 0x8001CE70 */
int AudioStreamFinished(uint32_t channels, int event)
{
    AudioStreamState *state = &g_audioStreamState;
    if (event == SPU_ST_FINAL) {
        if (channels & 1)
            state->finishedChannels |= 1;
        if (channels & 2)
            state->finishedChannels |= 2;
    }
    return 0;
}

/* 0x8001C534 */
void PrepareAudioStream(DiscReadState *context, AudioStreamState *state)
{
    switch (state->control.bytes.phase) {
        case 0:
            state->transferPending = 1;
            state->control.bytes.phase = 1;
        case 1:
        case 2:
            if (state->transferPending == 0) {
                state->transferPending = 1;
                state->control.bytes.phase++;
            }
            break;
        case 3:
            if (state->transferPending == 0 && SpuStTransfer(SPU_ST_PREPARE, 3) == SPU_ST_ACCEPT) {
                state->transferChannels = 3;
                state->control.bytes.phase = 4;
            }
            break;
        case 4:
            if (state->transferChannels == 0)
                state->control.word = 2;
            break;
    }
}

/* 0x8001C678 */
void UpdateAudioStreamChannels(DiscReadState *context, AudioStreamState *state)
{
    switch (state->control.bytes.phase) {
        case 0:
            if (state->endOfStream != 0) {
                goto setPhase2;
            } else if (state->transferChannels == 0) {
                state->transferChannels = 3;
                state->transferPending = 1;
                state->control.bytes.phase = 1;
            }
            break;

        case 1:
            if (state->transferPending == 0) {
                if (state->endOfStream & state->stopRequested) {
                    goto setPhase2;
                }
                state->control.bytes.phase = 0;
            }
            break;

        case 2:
            break;
    }

    goto checkFinished;

setPhase2:
    state->control.bytes.phase = 2;

checkFinished:
    if (state->finishedChannels == 3) {
        state->control.word = 4;
    }
}

/* 0x8001C718 */
void StopAudioStream(DiscReadState *context, AudioStreamState *state)
{
    ShiftDiscRequestQueue();
    PauseDisc(context);
    SpuSetKey(0, 3);
    SpuStQuit();
    ApplyReverbPreset(1);
}

/* 0x8001CC2C */
void AdvanceAudioStreamChannel(AudioStreamState *state, int channel)
{
    AudioStreamChannel *stream;
    SpuStVoiceAttr *voice;
    int buffer;
    int left;
    int right;
    int volume;

    stream = &state->channels[channel];
    voice = &state->environment->voice[channel];
    stream->bufferReady[stream->bufferIndex] = 0;
    buffer = stream->bufferIndex ^ 1;
    if (stream->bufferReady[buffer] != 0) {
        stream->bufferIndex = buffer;
        voice->data_addr =
            MAIN_DISC_STREAM_BUFFER_ADDRESS +
            (((stream->bufferIndex * MAIN_DISC_STREAM_BUFFER_COUNT) + channel) << MAIN_DISC_STREAM_BUFFER_SHIFT);
        if (stream->muted != 0) {
            stream->muted = 0;
        } else {
            left = stream->volumeLeft;
            right = stream->volumeRight;
            if (g_audioChannelFades[4].active != 0) {
                volume = g_audioState.channelLevels[4];
                left = left * volume >> 14;
                right = right * volume >> 14;
            }
            volume = g_musicVolume;
            left = left * volume / AUDIO_MAX_VOLUME;
            right = right * volume / AUDIO_MAX_VOLUME;
            SpuSetVoiceVolume(channel, left, right);
        }
    } else {
        SpuSetVoiceVolume(channel, 0, 0);
        stream->muted = 1;
    }
    state->transferChannels &= ~(1 << channel);
    stream->playingPart = stream->loadedPart;
    if (stream->endOfData[stream->bufferIndex] != 0 || state->stopRequested != 0) {
        voice->status = 2;
        voice->last_size = 0;
    }
}
