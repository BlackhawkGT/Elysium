#ifndef MML2_AUDIO_TAGGED_MUSIC_H
#define MML2_AUDIO_TAGGED_MUSIC_H

#include "main_resource_records.h"
#include "audio_state.h"

int StartTaggedMusic(AudioState *context, const SoundDescription *command, int volume);

#endif
