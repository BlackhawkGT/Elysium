#include "main_commands.h"

/* 0x8002094C */
int QueueSoundByAddress(uintptr_t address)
{
    AudioCommand *record = AllocateAudioCommand(2);
    int result;

    if (record != 0) {
        record->pair8.whole = address;
        result = 0;
    } else {
        result = -1;
    }
    return result;
}
