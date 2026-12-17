#include "game_globals.h"
#include "main_resource_flag_range.h"
#include "main_resource_state.h"

/* 0x800208A4 */
void StopSoundVoiceRange(unsigned sound)
{
    unsigned index;
    unsigned first;
    uint32_t mask;
    unsigned extraCount;
    if (sound == 0)
        return;
    first = (sound & 0x3F) - 1;
    extraCount = (sound & 0xC0) >> 6;
    for (index = first; index <= first + extraCount; ++index) {
        if ((int32_t)(g_playingLoopingSounds << index) < 0) {
            mask = 0x80000000u >> index;
            g_playingLoopingSounds ^= mask;
            g_claimedLoopingSounds ^= mask;
        }
    }
}
