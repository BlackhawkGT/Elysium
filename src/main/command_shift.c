#include "main_command_queue.h"

/* 0x8001FED0 */
void ShiftAudioCommandQueue(void)
{
    uint32_t index = 0;

    ShiftSoundOwners(); /* sound range */
    do {
        g_audioCommandQueue[index] = g_audioCommandQueue[index + 1];
        index++;
    } while (index < MAIN_COMMAND_COUNT - 1);
    g_audioCommandQueue[MAIN_COMMAND_COUNT - 1].opcode = 0;
    if (g_audioQueueDepth != 0) {
        g_audioQueueDepth--;
    }
    if (g_audioCommandQueue[0].opcode == 0) {
        g_audioSequenceFlags &= ~1u;
    }
}
