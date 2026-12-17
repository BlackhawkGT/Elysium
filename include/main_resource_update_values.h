#ifndef MML2_MAIN_RESOURCE_UPDATE_VALUES_H
#define MML2_MAIN_RESOURCE_UPDATE_VALUES_H

#include "main_resource_updates.h"
#include "main_resource_record_lookup.h"

int FadeAudioChannelsToLevel(unsigned mask, int step, int level, int duration);
int FadeSoundToLevel(int sound, uint32_t step, uint32_t level, uint32_t duration);

#endif
