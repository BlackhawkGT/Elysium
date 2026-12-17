#ifndef MML2_AUDIO_LISTENER_FORMATS_H
#define MML2_AUDIO_LISTENER_FORMATS_H

#include "audio_spatial.h"

typedef union AudioListenerPosition {
    SequenceVector words;
    ShortVector shorts;
} AudioListenerPosition;

#endif
