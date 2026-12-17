#include "main_state_words.h"

/* 0x8001B654 */
void SetPendingDiscFileSeek(int fileIndex)
{
    if (fileIndex >= 0) {
        g_discReadState.files.ids.pendingSeekFile = fileIndex;
        g_discReadState.pendingSeekOffset = 0;
        return;
    }
    g_discReadState.files.ids.pendingSeekFile = 0xFFFF;
}
