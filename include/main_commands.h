#ifndef MML2_MAIN_COMMANDS_H
#define MML2_MAIN_COMMANDS_H

#include "audio_functions.h"
#include "audio_state.h"

#define MAIN_COMMAND_COUNT 256 /* more sound requests */

extern AudioCommand g_audioCommandQueue[MAIN_COMMAND_COUNT]; /* 0x8009E310 */
extern uint32_t g_audioSequenceFlags;
extern uint32_t g_audioQueueDepth;

int QueueAudioCommand(int opcode, int argument, uint32_t first, uint32_t second);
int PlaySoundWithVolumeOffset(uint32_t sound, uint32_t volumeOffset);
int QueueSoundByAddress(uintptr_t address);

#endif
