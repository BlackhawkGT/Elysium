#ifndef MML2_AUDIO_FUNCTIONS_H
#define MML2_AUDIO_FUNCTIONS_H

#include "audio_state.h"
#include "audio_stream_source.h"

struct SoundDescription;
struct AudioCommand *AllocateAudioCommand(int opcode);
void StopAudioChannel(unsigned int channel);
struct StreamCommandVoice *StartStreamChannel(int channel, void *bank, int source, int mode);
struct StreamCommandVoice *StartStreamWithFadeIn(int channel, void *bank, int source, int mode, int fadeTrackMask,
                                                 int fadeChannel);
int PlaySoundPanned(int argument, int first, int value);
int StartMusic(const struct SoundDescription *command, int source, void *bank, int volume);
int AudioSequenceReturnZero(void);
void UpdateAudioFadeIn(AudioState *context, struct ChannelFade *fade);
void ClearAudioCommandQueue(void);
void FinishAudioResourceTransfers(void);
int StartLoopingSoundAtPlayer(unsigned control, int value);
int MoveLoopingSoundToPlayer(unsigned control, int value);
void StopSoundVoiceRange(unsigned sound);
int QueueAudioCommand5(void);
int QueueAudioCommand3(int argument, int first, int second);

#endif
