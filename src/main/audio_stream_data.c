#include "main_audio_stream.h"
#include "audio_stream_shutdown.h"
#include "state_tables.h"

/* 0x80069468 */
void (*g_audioStreamHandlers[])(DiscReadState *context, AudioStreamState *state) = {
    InitAudioStream, PrepareAudioStream, StartAudioStream, UpdateAudioStreamChannels, StopAudioStream,
};
