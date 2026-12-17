#ifndef MML2_MAIN_RESOURCE_UPDATES_H
#define MML2_MAIN_RESOURCE_UPDATES_H

#include "main_resource_release.h"

#define MAIN_RESOURCE_UPDATE_COUNT 6

int FadeOutAudioChannels(unsigned mask, int step, int duration);
int RestoreAudioChannelLevels(unsigned mask, int step, int duration);

#endif
