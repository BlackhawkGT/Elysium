#include "main_disc.h"
#include "main_audio_stream.h"
#include "game_functions.h"

/* 0x8001BAD0 */
void QueueAudioStream(int index)
{
    const AudioStreamFile *stream;
    DiscFileRecord *file;
    AudioStreamRequest *request;
    g_discRequestWrite->state = 9;
    g_discRequestWrite->step = 0;
    stream = &g_audioStreamFiles[index];
    g_discRequestWrite->fileIndex = stream->fileIndex;
    file = GetDiscFileRecord(g_discFileTableIndex, stream->fileIndex);
    request = (AudioStreamRequest *)g_discRequestWrite;
    request->sector = file->sector;
    request->pitch = stream->pitch;
    request->adsr1 = stream->adsr1;
    request->adsr2 = stream->adsr2;
    g_discRequestWrite = (MainDiscRequest *)(request + 1);
    ZeroWordRange(&g_audioStreamState, &g_audioStreamState.transferChannels);
    g_discReadStatus = 0;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}
