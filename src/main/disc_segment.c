#include "main_disc_segment.h"
#include "game_globals.h"

/* 0x8001B9D8 */
const MainDiscSegment *GetDiscSegment(uint32_t clip)
{
    uint32_t index = clip & 0x7FFF;
    const MainDiscSegment *segment = 0;
    const MainDiscSegment *table;

    if ((clip & 0x8000) == 0) {
        if (index < 0x7F00) {
            table = g_stageVoiceClips;
            if (table != 0)
                segment = table + index;
        } else {
            segment = &g_commonDiscSegments[index - 0x7F00];
        }
    } else if (index < 0x7F00) {
        table = g_stageVoiceClipsHigh;
        if (table != 0)
            segment = table + index;
    } else {
        segment = &g_commonDiscSegments[index - 0x7EFF];
    }
    return segment;
}
