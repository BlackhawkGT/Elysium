#include "main_resource_records.h"

/* 0x8001F008 */
const SoundDescription *LookupSound(int sound)
{
    if (sound < 0x80) {
        if (sound >= 0x53) {
            return g_soundsFrom80;
        }
        return &g_soundsBelow80[sound];
    }
    /* Sound 0x80 is the first one in this table. */
    return &g_soundsFrom80[sound - 0x80];
}
