#include "main_disc.h"
#include "main_state_words.h"
#include "main_disc_segment.h"

/* 0x8001B7F0 */
void SetPendingVoiceClipSeek(int clip)
{
    const MainDiscSegment *segment = GetDiscSegment(clip);

    if (segment != 0) {
        if (clip >= 0) {
            g_discReadState.files.ids.pendingSeekFile = g_voiceBankFiles[segment->fileBankIndex];
            g_discReadState.pendingSeekOffset = segment->sectorOffsetLow | ((uint32_t)segment->sectorOffsetHigh << 16);
        } else {
            g_discReadState.files.ids.pendingSeekFile = 0xFFFF;
        }
    }
}
