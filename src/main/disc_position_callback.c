#include "ps1_libcd.h"
#include "main_disc_position_callback.h"

/* 0x80017CC0 */
void DiscPositionCallback(uint8_t interrupt, uint8_t *result)
{
    switch (interrupt) {
        case DslComplete:
            g_discReadState.reportedSector = CdPosToInt((CdlLOC *)(result + 5));
            return;
        case DslDiskError:
            g_discRequestFlags &= ~(DISC_SEEKING | DISC_DRIVE_BUSY);
            if (g_discVoicePlaybackFlags != 0) {
                g_discVoicePlaybackFlags = 0;
            }
            return;
    }
}
