#include "area_signal.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"

/* 0x80046E44 */
int FindAreaSignal(uint32_t kind, uint32_t type, int instance)
{
    AreaSignal *record = g_areaSignals;
    int index = 0;
    uint32_t key;

    if (record == 0) {
        return -1;
    }
    key = ((uint32_t)instance << 24) | (type << 16) | kind;
    while ((int16_t)record->key >= 0) {
        if (record->key == key) {
            return index;
        }
        record++;
        index++;
    }
    return -1;
}

/* 0x80046EE4 */
uint32_t ReadAreaSignal(int index, int which)
{
    AreaSignal *areaSignal = g_areaSignals;
    if (areaSignal == 0) {
        return 0xffffffff;
    }
    areaSignal = AreaSignalToRead(areaSignal, index); /* PS1 wrap */
    switch (which) {
        case SIGNAL_EITHER_FRAME:
            return areaSignal->lastFrame | areaSignal->thisFrame;
        case SIGNAL_THIS_FRAME:
            return areaSignal->thisFrame;
        case SIGNAL_LAST_FRAME:
            return areaSignal->lastFrame;
        default:
            return 0xffffffff;
    }
}
