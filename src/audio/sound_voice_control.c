#include "audio_functions.h"
#include "audio_listener.h"
#include "audio_looping_sounds.h"
#include "game_globals.h"
#include "main_resource_flag_range.h"
#include "main_resource_state.h"

/* 0x8002073C */
int MoveLoopingSound(unsigned index, const EntityPosition *source, int value)
{
    unsigned count, channel;
    LoopingSound *record;

    if (index == 0)
        return 0;
    count = (index & 0xC0) >> 6;
    index = (index & 0x3F) - 1;
    if (count == 0) {
        if ((int32_t)(g_playingLoopingSounds << index) >= 0)
            return 0;
        record = &g_loopingSounds[index];
        record->active = 1;
        /* A null source still gets read, from address zero. */
        record->x = (source != 0 ? AUDIO_POSITION_UNIT(source, 1) : g_unplacedSoundPosition.x);
        record->y = (source != 0 ? AUDIO_POSITION_UNIT(source, 3) : g_unplacedSoundPosition.y);
        record->z = (source != 0 ? AUDIO_POSITION_UNIT(source, 5) : g_unplacedSoundPosition.z);
        record->pitch = (uint16_t)value;
    } else {
        record = &g_loopingSounds[index];
        for (channel = index; channel <= index + count; ++record, ++channel) {
            if ((int32_t)(g_playingLoopingSounds << channel) < 0) {
                record->active = 1;
                record->x = (source != 0 ? AUDIO_POSITION_UNIT(source, 1) : g_unplacedSoundPosition.x);
                record->y = (source != 0 ? AUDIO_POSITION_UNIT(source, 3) : g_unplacedSoundPosition.y);
                record->z = (source != 0 ? AUDIO_POSITION_UNIT(source, 5) : g_unplacedSoundPosition.z);
                record->pitch = (uint16_t)value;
            }
        }
    }
    return -1;
}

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
