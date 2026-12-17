#ifndef MML2_AUDIO_LEVELS_H
#define MML2_AUDIO_LEVELS_H

#include "audio_voice_commands.h"
#include "audio_voice_parameters.h"

#define AUDIO_PAN_CENTER_GAIN 10812
#define AUDIO_PAN_SIDE_GAIN 5571
#define AUDIO_PAN_RANGE 64

/* The fixed-point products keep the low 32 bits. */
static inline int32_t AudioLevelProduct(int32_t left, int32_t right)
{
    return (uint32_t)left * (uint32_t)right;
}

#endif
