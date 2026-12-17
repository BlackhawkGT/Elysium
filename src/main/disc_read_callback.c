#include "ps1_libds.h"
#include "main_disc_read_callback.h"
#include "main_disc_sector_destinations.h"
#include "main_disc_sector_ring.h"

/* 0x800181AC */
void StartDiscSectorRing(uint8_t interrupt, uint8_t *result)
{
    unsigned int status = interrupt;

    switch (status) {
        case DslComplete:
            DsStartReadySystem(ReceiveDiscSector, -1);
            g_discReadState.readStatus = status;
            return;
        case DslDiskError:
            g_discReadState.control.word = 0;
            g_discReadStatus |= 2;
            g_discRequestFlags |= DISC_ERROR;
            return;
    }
}

/* 0x8001A460 */
void StartDiscSectorDirect(uint8_t interrupt, uint8_t *result)
{
    unsigned int status = interrupt;

    switch (status) {
        case DslComplete:
            DsStartReadySystem(ReceiveDiscSectorDirect, -1);
            g_discReadState.readStatus = status;
            return;
        case DslDiskError: {
            uint16_t flags;
            uint16_t requests;

            g_discReadState.control.word = 0;
            flags = g_discReadStatus;
            requests = g_discRequestFlags;
            g_discReadStatus = flags | 2;
            g_discRequestFlags = requests | DISC_ERROR;
            return;
        }
    }
}

/* 0x8001A4E4 */
void ReceiveDiscSectorDirect(uint8_t interrupt, uint8_t *result, unsigned long *sector)
{
    DiscReadState *state = &g_discReadState;

    if (interrupt == DslDataReady) {
        const uint32_t *header = (const uint32_t *)state->destination;

        state->waitFrames = 0;
        state->currentSector++;
        if (state->remainingBytes > MAIN_DISC_SECTOR_BYTES) {
            DsGetSector((void *)header, MAIN_DISC_SECTOR_BYTES / 4);
            state->destination += MAIN_DISC_SECTOR_BYTES;
            state->remainingBytes -= MAIN_DISC_SECTOR_BYTES;
        } else {
            uint8_t *source;
            uint32_t copied;

            DsGetSector(g_discSectorRing, MAIN_DISC_SECTOR_BYTES / 4);
            source = g_discSectorRing;
            DsEndReadySystem();
            copied = 0;
            if (state->remainingBytes != 0) {
                do {
                    *state->destination++ = *source++;
                    copied++;
                } while (copied < state->remainingBytes);
            }
            state->readStatus = 3;
        }
        if (state->sectorValidated == 0) {
            state->sectorValidated = 1;
            if (*header != GetDiscFileRecord(g_discFileTableIndex, g_currentDiscRequest->fileIndex)->firstWord) {
                state->readStatus = 0x7F;
                g_discReadStatus |= 0x10;
            }
        }
    }
}
