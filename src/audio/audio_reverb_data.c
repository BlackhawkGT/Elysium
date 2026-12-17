#include "audio_reverb.h"
#include "state_tables.h"

/* 0x800694B8 */
AudioReverbSettings g_reverbPresets[3] = {
    { 7, 256, { 32767, 32767 }, 0, 0 },
    { 1, 259, { 16512, 16512 }, 0, 0 },
    { 1, 259, { 30960, 30960 }, 0, 0 },
};
