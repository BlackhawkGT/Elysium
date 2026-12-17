#pragma once
/* With the Sound detail setting on Detailed, each object's sound effects play on mixer voices of their own, past
   the chip's 24 (spare_voices.c) */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* A sound belongs to the character whose update asks for it or who made the object that asks; UpdateGameplayFrame
   names it where no object of the game's lists runs */
enum { SOUND_OWNER_SCENE = 1, SOUND_OWNER_MEGAMAN = 2 };
void BeginSoundOwner(int owner);
void EndSoundOwner(void);
#define SOUND_OWNER(owner, call) (BeginSoundOwner(owner), call, EndSoundOwner())
/* Called for each object the game makes in its lists */
void SoundObjectCreated(const void *object);
/* AllocateAudioCommand calls the first with its request, ShiftAudioCommandQueue the second */
void HookSoundOwner(const void *command);
void ShiftSoundOwners(void);
/* StartSoundVoice calls it for each sound, with how far away it is */
void MuffleStartingSound(int channel, int distance);
/* UpdateAudioSequenceEngine calls them as it starts and ends */
void BeginSpareSoundUpdate(void);
void EndSpareSoundUpdate(void);
/* ProcessSequenceCommand calls it before it looks for channels; 1 means the game's channels don't take the sound */
int PlayOnSpareVoices(void *context, uint8_t *sound, int bank, int distance);
/* The game's channels that were keyed off */
void ReleaseSpareVoices(uint32_t channels);

/* The mixer's side (sound_library.cpp), by the mixer's voice numbers */
int MixerVoiceSounding(int voice);
/* The voice's envelope times its volume; 0 when silent */
int MixerVoiceLevel(int voice);
int MixerSampleRepeats(uint32_t address);
void MixerStartSpareVoice(int voice, int reverb);
/* Raises or lowers the voice's pitch by so many 1000ths */
void MixerTuneSpareVoice(int voice, int thousandths);
void MixerReleaseSpareVoice(int voice);
void MixerStopSpareVoice(int voice);
/* Adds to the trace's sound notes, in printf's form */
void MixerNote(const char *format, ...);
#ifdef __cplusplus
}
#endif
