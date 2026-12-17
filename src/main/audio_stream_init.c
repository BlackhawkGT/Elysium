#include "ps1_libspu.h"
#include "audio_state.h"
#include "main_audio_stream.h"
#include "main_state_words.h"
#include "audio_reverb.h"
#include "audio_data.h"
#include "audio_voice_settings.h"
#include "audio_voice_parameters.h"
#include "gameplay_state.h"
#include "main_resource_tables.h"
#include "main_disc_queue_dispatch.h"
#include "main_disc_stream_buffers.h"

/* 0x8001C18C */
void InitAudioStream(DiscReadState *context, AudioStreamState *state)
{
    AudioVoiceSettings settings;
    SpuStEnv *environment;
    SpuStVoiceAttr *firstVoice;
    SpuStVoiceAttr *secondVoice;
    AudioStreamChannel *firstChannel;
    AudioStreamChannel *secondChannel;
    unsigned int index;

    SpuSetReverbVoice(0, 3);
    SpuSetReverbModeDepth(0, 0);
    SpuSetReverb(0);
    g_soundBanks[1].tag = 0xff;
    g_soundBanks[2].tag = 0xff;
    g_soundBanks[3].tag = 0xff;
    g_soundBanks[4].tag = 0xff;
    index = 3;
    do {
        g_loadedMusic[index].musicId = 0xffff;
    } while (index-- > 0);
    settings.mask =
        AUDIO_VOICE_VOLUME | AUDIO_VOICE_PITCH | AUDIO_VOICE_ADDRESS | AUDIO_VOICE_ADSR1 | AUDIO_VOICE_ADSR2;
    index = 23;
    settings.pitch = 0;
    settings.addr = 0;
    settings.adsr1 = 0;
    settings.adsr2 = 0;
    settings.volume.left = 0;
    settings.volume.right = 0;
    do {
        SpuNSetVoiceAttr(index, &settings);
    } while (index-- > 0);
    environment = SpuStInit(0);
    firstVoice = &environment->voice[0];
    secondVoice = &environment->voice[1];
    firstChannel = &state->channels[0];
    secondChannel = &state->channels[1];
    state->environment = environment;
    environment->size = 0x8000;
    environment->low_priority = 0;
    firstVoice->buf_addr = 0x27010;
    secondVoice->buf_addr = 0x2f010;
    firstVoice->data_addr = MAIN_DISC_STREAM_BUFFER_ADDRESS;
    secondVoice->data_addr = MAIN_DISC_STREAM_BUFFER_ADDRESS + (1 << MAIN_DISC_STREAM_BUFFER_SHIFT);
    if (g_gameplayState.monoSound == 0) {
        firstChannel->volumeLeft = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                   (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
        firstChannel->volumeRight = 0;
        secondChannel->volumeLeft = 0;
        secondChannel->volumeRight = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                     (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME);
    } else {
        firstChannel->volumeLeft = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                       (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME) >>
                                   1;
        firstChannel->volumeRight = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                        (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME) >>
                                    1;
        secondChannel->volumeLeft = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                        (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME) >>
                                    1;
        secondChannel->volumeRight = g_audioState.streamVolume * AUDIO_FULL_VOLUME * g_audioState.streamVolume /
                                         (AUDIO_MAX_VOLUME * AUDIO_MAX_VOLUME) >>
                                     1;
    }
    settings.pitch = g_currentDiscRequest->args.stream.pitchAndAdsr1;
    settings.addr = firstVoice->buf_addr;
    settings.adsr1 = g_currentDiscRequest->args.stream.pitchAndAdsr1 >> 16;
    settings.adsr2 = g_currentDiscRequest->args.stream.adsr2;
    settings.volume.left = firstChannel->volumeLeft;
    settings.volume.right = firstChannel->volumeRight;
    SpuNSetVoiceAttr(0, &settings);
    settings.voice = 2;
    settings.addr = secondVoice->buf_addr;
    settings.volume.left = secondChannel->volumeLeft;
    settings.volume.right = secondChannel->volumeRight;
    SpuNSetVoiceAttr(1, &settings);
    context->files.ids.fileIndex = g_currentDiscRequest->fileIndex;
    state->nextSector = g_currentDiscRequest->sector;
    state->nextSizeBytes = 4096;
    SpuStSetPreparationFinishedCallback((SpuStCallbackProc)AudioStreamPrepareFinished);
    SpuStSetTransferFinishedCallback((SpuStCallbackProc)AudioStreamTransferFinished);
    SpuStSetStreamFinishedCallback((SpuStCallbackProc)AudioStreamFinished);
    state->control.word = 1;
}
