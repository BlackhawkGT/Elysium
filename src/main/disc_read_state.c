#include "ps1_libds.h"
#include "libds.h"
#include "main_disc.h"
#include "main_disc_read_callback.h"
#include "main_disc_state_dispatch.h"
#include "main_disc_stream_state.h"
#include "main_state_words.h"
#include "main_disc_queue_dispatch.h"
#include "audio_state.h"
#include "audio_voice_parameters.h"
#include "main_disc_fade_callback.h"
#include "main_disc_queue_maintenance.h"
#include "main_runtime_helpers.h"

/* 0x8001A214 */
void RunDiscReadState(DiscReadState *record)
{
    DslLOC position;

    switch (record->control.bytes.step) {
        case 0:
            DsFlush();
            PauseDisc(record);
            if (CheckDiscReadError(record) != 0)
                return;
            g_discRequestFlags |= DISC_DRIVE_BUSY;
            record->control.bytes.step = 1;
            record->control.bytes.sectorActive = 0;
            record->control.bytes.entryType = 0;
            record->control.bytes.headerCopied = 0;
            record->files.ids.fileIndex = g_currentDiscRequest->fileIndex;
            record->remainingBytes = g_currentDiscRequest->args.file.sizeBytes;
            record->currentSector = g_currentDiscRequest->sector;
            record->destination = (uint8_t *)g_currentDiscRequest->args.file.destination;
            record->readMode = 0xa0;
            record->readStatus = 1;
            if ((g_currentDiscRequest->step & 1) == 0) {
                record->sectorValidated = 0;
            } else {
                record->sectorValidated = 1;
            }
            g_discRequestFlags |= DISC_READING_DATA;
        case 1:
            DsIntToPos(record->currentSector, &position);
            if (DsPacket(record->readMode, &position, DslReadN, StartDiscSectorDirect, -1) == 0)
                break;
            record->control.bytes.step = 2;
            record->waitFrames = 0;
            g_discRequestFlags &= ~(DISC_SEEKING | DISC_PAUSED | DISC_STOPPED);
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
            if (record->readStatus == 3)
                record->control.bytes.step = 4;
            break;
        case 4:
            ShiftDiscRequestQueue();
            PauseDisc(record);
            g_discRequestFlags &= ~(DISC_READING_DATA | DISC_DRIVE_BUSY);
            break;
    }
}

/* 0x8001A624 */
void RunDiscSeekRequest(DiscReadState *record)
{
    DslLOC position;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];

    switch (record->control.bytes.step) {
        case 0:
            DsFlush();
            if (CheckDiscReadError(record) != 0)
                return;
            record->control.bytes.step = 1;
        case 1:
            if (PauseDisc(record) == 0)
                record->control.bytes.step = 2;
            break;
        case 2:
            g_discRequestFlags |= DISC_DRIVE_BUSY;
            record->control.bytes.step = 3;
            record->files.ids.fileIndex = g_currentDiscRequest->fileIndex;
            record->reportedSector = 0;
            record->startSector = record->currentSector = g_currentDiscRequest->sector;
            record->discStatus = 0;
            record->waitFrames = 0;
            record->readMode = g_currentDiscRequest->args.seek.readMode;
            g_discRequestFlags |= DISC_SEEKING;
        case 3:
            DsIntToPos(record->startSector, &position);
            if (DsPacket(record->readMode, &position, DslSeekL, 0, -1) == 0)
                break;
            record->control.bytes.step = 4;
        case 4:
            if (DsSync(0, record->syncResult) == DslComplete) {
                ShiftDiscRequestQueue();
                return;
            }
            if (++record->waitFrames < 151)
                return;
            g_discReadStatus |= 2;
            g_discRequestFlags |= DISC_ERROR;
            *(uint32_t *)&record->control = 0;
            break;
    }
}

/* 0x8001A7CC */
void RunDiscVoiceRequest(DiscReadState *record)
{
    DslLOC position;
    uint8_t filter[2];
    int status;

    switch (record->control.bytes.step) {
        case 0:
            if (g_currentDiscRequest->args.voice.waitForSeek != 0 && (g_discRequestFlags & DISC_SEEKING) != 0)
                break;
            DsFlush();
            if (CheckDiscReadError(record) != 0)
                break;
            g_discRequestFlags |= DISC_DRIVE_BUSY;
            record->control.bytes.step = 1;
            record->files.ids.fileIndex = g_currentDiscRequest->fileIndex;
            record->readMode = 0xC8;
            record->reportedSector = 0;
            record->startSector = record->currentSector = g_currentDiscRequest->sector;
            record->endSector = g_currentDiscRequest->args.voice.endSector;
            record->volume = g_currentDiscRequest->args.voice.volume;
            record->volume = record->volume * g_audioState.streamVolume / AUDIO_MAX_VOLUME;
            record->channel = g_currentDiscRequest->args.voice.channel;
            record->readStatus = 0;
            record->discStatus = 0;
            record->waitFrames = 0;
        case 1:
            filter[0] = 1;
            filter[1] = record->channel;
            if (DsCommand(DslSetfilter, filter, 0, -1) == 0)
                break;
            record->control.bytes.step = 2;
        case 2:
            DsIntToPos(record->currentSector, &position);
            if (DsPacket(record->readMode, &position, DslReadS, DiscVoiceReadCallback, -1) == 0)
                break;
            record->control.bytes.step = 3;
            g_discRequestFlags &= ~(DISC_PAUSED | DISC_STOPPED);
        case 3:
            if (record->readStatus == 3) {
                status = DsSystemStatus();
                if (status == 1) {
                    g_discVoicePlaybackFlags = status;
                    ShiftDiscRequestQueue();
                    return;
                }
            } else if (++record->waitFrames >= 151) {
                g_discReadStatus |= 4;
                g_discRequestFlags |= DISC_ERROR;
                *(uint32_t *)&record->control = 0;
            }
    }
}
