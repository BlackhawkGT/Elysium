#ifndef MML2_MAIN_RESOURCE_RELEASE_H
#define MML2_MAIN_RESOURCE_RELEASE_H

#include "main_tables.h"

extern struct ChannelFade g_audioChannelFades[6];

void CancelAudioChannelFade(uint32_t index);

#endif
