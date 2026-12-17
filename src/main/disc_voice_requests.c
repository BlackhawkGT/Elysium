#include "main_disc.h"
#include "main_tables.h"
#include "game_globals.h"
#include "main_disc_segment.h"

/* 0x8001B86C */
void QueueDiscVoiceClip(int clipAndVolume)
{
    const MainDiscSegment *segment;
    DiscFileRecord *file;
    uint32_t sector;

    g_discRequestWrite->state = 4;
    g_discRequestWrite->step = 0;
    segment = GetDiscSegment(clipAndVolume & 0xFFFF);
    if (segment != 0) {
        g_discRequestWrite->fileIndex = g_voiceBankFiles[segment->fileBankIndex];
        file = GetDiscFileRecord(g_discFileTableIndex, g_discRequestWrite->fileIndex);
        sector = file->sector;
        g_discRequestWrite->sector = sector + ((uint32_t)segment->sectorOffsetHigh << 16 | segment->sectorOffsetLow);
        g_discRequestWrite->args.voice.endSector = sector + ((uint32_t)segment->stream.bytes.sectorEndOffsetHigh << 16 |
                                                             segment->stream.bytes.sectorEndOffsetLow);
        g_discRequestWrite->args.voice.channel = segment->stream.bytes.flags & 0x1F;
        g_discRequestWrite->args.voice.unusedHighFlag = segment->stream.bytes.flags & 0x80;
        g_discRequestWrite->args.voice.volume = (clipAndVolume >> 16) + 100;
        g_discRequestWrite->args.voice.waitForSeek = 1;
        g_discReadStatus = 0;
        g_discRequestWrite++;
        g_discRequestFlags |= DISC_REQUESTS_QUEUED;
    }
}

/* 0x8001B71C */
void QueueVoiceClipSeek(uint32_t clip)
{
    const MainDiscSegment *segment;
    uint32_t sector;

    segment = GetDiscSegment(clip);
    if (segment != 0) {
        g_discRequestWrite->state = 3;
        g_discRequestWrite->step = 0;
        g_discRequestWrite->fileIndex = g_voiceBankFiles[segment->fileBankIndex];
        sector = GetDiscFileRecord(g_discFileTableIndex, g_discRequestWrite->fileIndex)->sector +
                 ((segment->sectorOffsetHigh << 16) | segment->sectorOffsetLow);
        g_discReadStatus = 0;
        g_discRequestWrite->sector = sector;
        g_discRequestWrite->args.seek.readMode = 0xc8;
        g_discRequestWrite++;
        g_discRequestFlags |= DISC_REQUESTS_QUEUED;
    }
}
