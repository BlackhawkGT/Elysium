#include "area_signal.h"
#include "game_functions.h"
#include "game_globals.h"

/* 0x80046EAC */
void RaiseAreaSignal(int index, uint32_t bits)
{
    AreaSignal *signal = g_areaSignals;

    if (signal != 0 && index >= 0) {
        signal += index;
        signal->thisFrame |= bits;
    }
}
