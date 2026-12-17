#ifndef MML2_AUDIO_CHANNEL_FADE_UPDATES_H
#define MML2_AUDIO_CHANNEL_FADE_UPDATES_H

#include "audio_state.h"
#include "main_resource_state.h"

void UpdateAudioFadeOut(AudioState *context, struct ChannelFade *fade);
void UpdateAudioFadeToLevel(AudioState *context, struct ChannelFade *fade);

#endif
