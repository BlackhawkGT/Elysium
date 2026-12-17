#ifndef MML2_MAIN_RESOURCE_SOUND_DISPATCH_H
#define MML2_MAIN_RESOURCE_SOUND_DISPATCH_H

#include "main_resource_records.h"
#include "main_tables.h"

typedef int (*MainResourceSoundDispatch)(AudioState *state, const SoundDescription *request);

extern MainResourceSoundDispatch g_playSoundByKind[4];

int StartQueuedLoopingSound(AudioState *state);
int PlayBankSound(AudioState *state, const SoundDescription *request);
int PlayTaggedBankSound(AudioState *state, const SoundDescription *request);
int ProcessSequenceCommand(AudioState *context, uint8_t *command, int source);

#endif
