#include "main_resource_record_lookup.h"

/* 0x8001EF34 */
int GetSoundFadeChannel(int sound)
{
    const SoundDescription *record = LookupSound(sound);
    int selected;
    int result;

    switch (record->flags >> 4) {
        case 0:
            return 5;
        case 1:
            return FindSoundBankByTag(record->bank) >= 0 ? 5 : 0;
        case 2:
            selected = FindLoadedSingleTrackMusic(record->source);
            break;
        case 3:
            selected = FindLoadedMultiTrackMusic(record->source);
            break;
        default:
            return 0;
    }
    if (selected >= 0) {
        result = (record->channelAndPriority >> 4) + 1;
    } else {
        result = 0;
    }
    return result;
}
