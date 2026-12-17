#include "main_disc.h"

/* 0x8001B2E0 */
void QueueDiscFile(uint32_t fileIndex)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 1;
    g_discRequestWrite->step = 0;
    g_discRequestWrite->fileIndex = fileIndex;
    g_discRequestWrite->sector = GetDiscFileRecord(g_discFileTableIndex, fileIndex)->sector;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->args.file.sizeBytes = file->sizeBytes;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001B398 */
void QueueDiscFileRange(uint32_t fileIndex, uint32_t sectorOffset, uint32_t sizeBytes)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 1;
    g_discRequestWrite->step = 1;
    g_discRequestWrite->fileIndex = fileIndex;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    request->sector = file->sector + sectorOffset;
    g_discReadStatus = 0;
    request->args.file.sizeBytes = sizeBytes;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001B440 */
void QueueDiscFileToMemory(uint32_t fileIndex, uint32_t destination)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 2;
    g_discRequestWrite->step = 0;
    g_discRequestWrite->fileIndex = fileIndex;
    g_discRequestWrite->sector = GetDiscFileRecord(g_discFileTableIndex, fileIndex)->sector;
    g_discRequestWrite->args.file.destination = destination;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->args.file.sizeBytes = file->sizeBytes;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001B504 */
void QueueDiscFileRangeToMemory(uint32_t fileIndex, uint32_t destination, uint32_t sectorOffset, uint32_t sizeBytes)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 2;
    g_discRequestWrite->step = 1;
    g_discRequestWrite->fileIndex = fileIndex;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    request->sector = file->sector + sectorOffset;
    g_discReadStatus = 0;
    request->args.file.destination = destination;
    request->args.file.sizeBytes = sizeBytes;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

#define MAIN_DISC_SEEK_MODE 0xA0

/* 0x8001B5C0 */
void QueueDiscSeek(uint32_t fileIndex)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 3;
    g_discRequestWrite->step = 0;
    g_discRequestWrite->fileIndex = fileIndex;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->sector = file->sector;
    request->args.seek.readMode = MAIN_DISC_SEEK_MODE;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}

/* 0x8001B67C */
void QueueDiscSeekFromSector(uint32_t fileIndex, uint32_t sectorOffset)
{
    const DiscFileRecord *file;
    MainDiscRequest *request;

    g_discRequestWrite->state = 3;
    g_discRequestWrite->step = 0;
    g_discRequestWrite->fileIndex = fileIndex;
    file = GetDiscFileRecord(g_discFileTableIndex, fileIndex);
    request = g_discRequestWrite;
    g_discReadStatus = 0;
    request->sector = file->sector + sectorOffset;
    request->args.seek.readMode = MAIN_DISC_SEEK_MODE;
    g_discRequestWrite = request + 1;
    g_discRequestFlags |= DISC_REQUESTS_QUEUED;
}
