#ifndef MML2_MAIN_CALLS_H
#define MML2_MAIN_CALLS_H

#include "audio_state.h"
#include "entity.h"
#include "main_resource_records.h"
#include "scalar_types.h"

int StartLoadedMusic(AudioState *unused, const SoundDescription *request, int volume);
void StopSoundEffectVoices(uint32_t flags);

int StartLoadedMusicAtFullVolume(AudioState *unused, const SoundDescription *request);
int StartLoadedMusicMuted(AudioState *unused, const SoundDescription *request);
int StartTaggedMusicAtFullVolume(AudioState *unused, const SoundDescription *request);
int StartTaggedMusicMuted(AudioState *unused, const SoundDescription *request);
void StopSoundEffects(void);
void StopSoundEffectsForStageChange(void);
int GetPositionHeading(const ShortVector *position, const ShortVector *target);

#endif
