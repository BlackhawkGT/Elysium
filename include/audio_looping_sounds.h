#ifndef MML2_AUDIO_LOOPING_SOUNDS_H
#define MML2_AUDIO_LOOPING_SOUNDS_H

#include "audio_functions.h"
#include "audio_initialize_data.h"
#include "audio_queued_sound.h"
#include "audio_voice_commands.h"
#include "game_functions.h"

#define AUDIO_POSITION_UNIT(source, index) (*(const uint16_t *)((uintptr_t)(source) + (sizeof(uint16_t)) * (index)))

#endif
