#include "main_disc_music_sectors.h"
#include "main_disc_sector_destinations.h"
#include "main_disc_sector_copy.h"


/* 0x800199B0 */
void ProcessDiscMusicSector(DiscReadState *state, const uint8_t *source)
{
    uint32_t index;
    uint32_t slot;

    if (state->skipSector != 0) {
        state->remainingBytes--;
        if (state->remainingBytes == 0) {
            state->control.bytes.sectorActive = 0;
        }
    } else {
        if (state->remainingBytes > MAIN_DISC_SECTOR_BYTES) {
            Copy16ByteUnits(source, state->destination, MAIN_DISC_SECTOR_BYTES / 16);
            state->remainingBytes -= MAIN_DISC_SECTOR_BYTES;
            state->destination += MAIN_DISC_SECTOR_BYTES;
            return;
        }
        for (index = 0; index < state->remainingBytes; index++) {
            *state->destination++ = *source++;
        }
        slot = state->region.resource.index;
        g_loadedMusic[slot].musicId = state->region.resource.musicId;
        g_loadedMusic[slot].trackCount = state->region.resource.trackCount;
        g_loadedMusic[slot].address = state->header.memory.destination;
        state->control.bytes.sectorActive = 0;
    }
}
