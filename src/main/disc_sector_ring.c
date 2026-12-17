#include "ps1_libspu.h"
#include "ps1_libds.h"
#include "ps1_libcd.h"
#include "libcd.h"
#include "libds.h"
#include "main_disc.h"
#include "main_disc_sector_ring.h"
#include "main_disc_sector_destinations.h"
#include "main_disc_state_dispatch.h"
#include "main_disc_stream_state.h"
#include "audio_shutdown.h"
#include "main_disc_queue_maintenance.h"

/* 0x80017DE8 */
void ReadDiscFileSectors(DiscReadState *record)
{
    CdlLOC position;
    uint32_t i;
    uint8_t *sector;

    switch (record->control.bytes.step) {
        case 0:
            DsFlush();
            PauseDisc(record);
            if (CheckDiscReadError(record) != 0)
                return;
            g_discRequestFlags |= DISC_DRIVE_BUSY;
            record->soundSampleOffset = 0;
            record->soundHeaderOffset = 0;
            record->bufferOffset = 0;
            *(uint32_t *)&record->control = 1;
            g_discAudioJobsReady.word = 0;
            for (i = 0; i < MAIN_DISC_READY_SECTOR_COUNT; i++) {
                g_discRingSectorReady[i] = 0;
            }
            record->files.ids.fileIndex = g_currentDiscRequest->fileIndex;
            g_discRingReadIndex = 0;
            g_discRingWriteIndex = 0;
            record->sectorsRemaining = g_currentDiscRequest->args.file.sizeBytes / MAIN_DISC_SECTOR_BYTES +
                                       (g_currentDiscRequest->args.file.sizeBytes % MAIN_DISC_SECTOR_BYTES != 0);
            record->currentSector = g_currentDiscRequest->sector;
            record->readMode = 0xa0;
            record->readStatus = 1;
            if ((g_currentDiscRequest->step & 1) == 0) {
                record->sectorValidated = 0;
            } else {
                record->sectorValidated = 1;
            }
            g_discRequestFlags |= DISC_READING_DATA;
        case 1:
            CdIntToPos(record->currentSector, &position);
            if (DsPacket(record->readMode, &position, DslReadN, StartDiscSectorRing, -1) == 0)
                break;
            record->control.bytes.step = 2;
            record->waitFrames = 0;
            g_discRequestFlags &= ~(DISC_SEEKING | DISC_PAUSED | DISC_STOPPED);
            break;
        case 2:
            if (record->readStatus != 2) {
                if (++record->waitFrames < 151)
                    return;
                g_discReadStatus |= 4;
                AbortDiscRead(record);
                return;
            }
            record->control.word = 3;
            record->waitFrames = 0;
        case 3:
            if (record->readStatus == 2) {
                if (++record->waitFrames >= 151) {
                    g_discReadStatus |= 4;
                    AbortDiscRead(record);
                    return;
                }
            }
            while (g_discRingSectorReady[g_discRingReadIndex] != 0) {
                sector = g_discSectorRing + g_discRingReadIndex * MAIN_DISC_SECTOR_BYTES;
                if (record->control.bytes.sectorActive == 0) {
                    record->control.bytes.sectorActive = 1;
                    record->control.bytes.entryType = sector[0] - 1;
                    record->control.bytes.headerCopied = 0;
                    if (*(uint32_t *)sector != 0) {
                        g_discEntryBeginHandlers[record->control.bytes.entryType](record, sector);
                    } else {
                        /* A part header of 0 ends the file. */
                        record->control.bytes.step = 4;
                        g_discRingSectorReady[g_discRingReadIndex] = 0;
                        SpuIsTransferCompleted(1);
                        return;
                    }
                } else {
                    g_discEntrySectorHandlers[record->control.bytes.entryType](record, sector);
                }
                g_discRingSectorReady[g_discRingReadIndex] = 0;
                g_discRingReadIndex++;
                if (g_discRingReadIndex == MAIN_DISC_READY_SECTOR_COUNT) {
                    g_discRingReadIndex = 0;
                }
            }
            break;
        case 4:
            ShiftDiscRequestQueue();
            PauseDisc(record);
            g_discRequestFlags &= ~(DISC_READING_DATA | DISC_DRIVE_BUSY);
            break;
    }
}

/* 0x8001A008 */
void ReceiveDiscSector(uint8_t interrupt, uint8_t *result, unsigned long *unused)
{
    DiscReadState *state = &g_discReadState;
    uint8_t *sector;

    if (interrupt == DslDataReady) {
        state->waitFrames = 0;
        if (g_discRingSectorReady[g_discRingWriteIndex] == 0) {
            sector = g_discSectorRing + g_discRingWriteIndex * MAIN_DISC_SECTOR_BYTES;
            state->currentSector++;
            DsGetSector(sector, MAIN_DISC_SECTOR_BYTES / 4);
            if (state->sectorValidated == 0) {
                state->sectorValidated = 1;
                if (*(uint32_t *)sector !=
                    GetDiscFileRecord(g_discFileTableIndex, g_currentDiscRequest->fileIndex)->firstWord) {
                    g_discReadStatus |= 0x10;
                    return;
                }
            }
            g_discRingSectorReady[g_discRingWriteIndex] = 1;
            g_discRingWriteIndex++;
            if (g_discRingWriteIndex == MAIN_DISC_READY_SECTOR_COUNT) {
                g_discRingWriteIndex = 0;
            }
            if (--state->sectorsRemaining == 0) {
                state->readStatus = 3;
                DsEndReadySystem();
                if (state->state == 9) {
                    PauseDisc(state);
                }
            }
        } else {
            g_discReadStatus |= 8;
            DsEndReadySystem();
        }
    }
}
