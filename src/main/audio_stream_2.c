#include "ps1_libspu.h"
#include "ps1_libds.h"
#include "main_audio_stream.h"
#include "main_disc_sector_ring.h"
#include "main_disc_sector_destinations.h"
#include "main_disc_state_dispatch.h"
#include "main_disc_stream_state.h"
#include "audio_voice_parameters.h"
#include "audio_data.h"

/* 0x8001C760 */
void ReadAudioStreamSectors(DiscReadState *record, AudioStreamState *state)
{
    DslLOC position;
    uint32_t i;
    uint32_t channel;
    int left;
    int right;
    int volume;
    AudioStreamChannel *stream;
    const AudioStreamSector *sector;

    switch (record->control.bytes.step) {
        case 0:
            if (!state->transferPending)
                break;
            *(uint32_t *)&record->control = 1;
        case 1:
            DsFlush();
            if (CheckDiscReadError(record))
                return;
            g_discRequestFlags |= DISC_DRIVE_BUSY;
            *(uint32_t *)&record->control = 2;
            record->sectorValidated = 1;
            i = MAIN_DISC_READY_SECTOR_COUNT - 1;
            do {
                g_discRingSectorReady[i] = 0;
            } while (i-- > 0);
            record->currentSector = state->nextSector;
            g_discRingReadIndex = 0;
            g_discRingWriteIndex = 0;
            record->sectorsRemaining = state->nextSizeBytes / MAIN_DISC_SECTOR_BYTES +
                                       (state->nextSizeBytes % MAIN_DISC_SECTOR_BYTES != 0) + 1;
            record->readMode = 0xa0;
            record->readStatus = 1;
            state->channels[0].enabled = 0;
            state->channels[1].enabled = 0;
            g_discRequestFlags |= DISC_READING_DATA;
        case 2:
            DsIntToPos(record->currentSector, &position);
            if (DsPacket(record->readMode, &position, DslReadN, StartDiscSectorRing, -1)) {
                *(uint32_t *)&record->control = 3;
                record->waitFrames = 0;
                g_discRequestFlags &= ~(DISC_PAUSED | DISC_STOPPED);
            }
            break;
        case 3:
            if (record->readStatus == 2) {
                if (++record->waitFrames >= 151) {
                    g_discReadStatus |= 4;
                    AbortDiscRead(record);
                    break;
                }
            }
            while (g_discRingSectorReady[g_discRingReadIndex]) {
                sector = (const AudioStreamSector *)(g_discSectorRing + g_discRingReadIndex * MAIN_DISC_SECTOR_BYTES);
                if (!record->control.bytes.sectorActive) {
                    record->control.bytes.sectorActive = 1;
                    record->control.bytes.entryType = sector->kind.bytes.kind - 1;
                    record->control.bytes.headerCopied = 0;
                    if (sector->kind.word) {
                        g_discEntryBeginHandlers[record->control.bytes.entryType](record, sector);
                    } else {
                        state->nextSector = g_currentDiscRequest->sector + sector->nextSectorOffset;
                        state->nextSizeBytes = sector->nextSizeBytes;
                        state->endOfStream = sector->flags;
                        g_discRingSectorReady[g_discRingReadIndex] = 0;
                        g_discRequestFlags &= ~(DISC_READING_DATA | DISC_DRIVE_BUSY);
                        state->transferPending = 0;
                        *(uint32_t *)&record->control = 0;
                        return;
                    }
                } else {
                    g_discEntrySectorHandlers[record->control.bytes.entryType](record, sector);
                }
                g_discRingSectorReady[g_discRingReadIndex] = 0;
                if (++g_discRingReadIndex == MAIN_DISC_READY_SECTOR_COUNT)
                    g_discRingReadIndex = 0;
            }
            break;
    }
    if (g_audioChannelFades[4].active) {
        channel = 1;
        do {
            stream = &state->channels[channel];
            if (!stream->muted) {
                left = stream->volumeLeft;
                right = stream->volumeRight;
                volume = g_audioState.channelLevels[4];
                left = left * volume >> 14;
                right = right * volume >> 14;
                volume = g_musicVolume;
                left = left * volume / AUDIO_MAX_VOLUME;
                right = right * volume / AUDIO_MAX_VOLUME;
                SpuSetVoiceVolume(channel, left, right);
            }
        } while (channel-- > 0);
    }
}
