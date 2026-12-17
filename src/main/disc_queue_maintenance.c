#include "main_disc_queue_maintenance.h"
#include "main_disc_file_requests.h"
#include "game_bin_flags.h"

/* 0x8001BF6C */
void QueueMissingDiscFileRequest(void)
{
    DiscReadState *state = &g_discReadState;
    uint32_t fileIndex = state->files.ids.pendingSeekFile;
    MainDiscRequest *request;
    uint32_t index;

    if (g_sceneCommandFlags == 0 && fileIndex != 0xFFFF) {
        request = g_discRequestQueue;
        index = 15;
        do {
            if (request->state == 3 && request->fileIndex == fileIndex) {
                return;
            }
            request++;
        } while (index-- > 0);
        if (state->files.ids.fileIndex != fileIndex) {
            QueueDiscSeekFromSector(fileIndex, state->pendingSeekOffset);
        }
    }
}
