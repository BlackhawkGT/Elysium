#ifndef MML2_AUDIO_STREAM_SHUTDOWN_H
#define MML2_AUDIO_STREAM_SHUTDOWN_H

#include "ps1_libspu.h"
#include "audio_reverb.h"
#include "main_audio_stream.h"
#include "main_disc_queue.h"
#include "main_resource_selection.h"

void StopAudioStream(struct DiscReadState *context, AudioStreamState *state);

#endif
