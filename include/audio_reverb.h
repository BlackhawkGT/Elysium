#ifndef MML2_AUDIO_REVERB_H
#define MML2_AUDIO_REVERB_H

#include "ps1_libspu.h"
#include "scalar_types.h"

typedef SpuReverbAttr AudioReverbSettings;

extern AudioReverbSettings g_reverbPresets[3];

void ApplyReverbPreset(int preset);
int SetReverbPreset(int preset);

#endif
