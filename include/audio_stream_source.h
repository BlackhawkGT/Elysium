#ifndef MML2_AUDIO_STREAM_SOURCE_H
#define MML2_AUDIO_STREAM_SOURCE_H

#include "scalar_types.h"

typedef struct StreamSourceHeader {
    uint32_t size;
    uint32_t tempo; /* microseconds per beat */
    uint16_t ticksPerBeat;
    uint8_t _0A[2];
} StreamSourceHeader;

#endif
