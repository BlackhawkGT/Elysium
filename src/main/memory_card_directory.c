#include "ps1_libapi.h"
#include "main_memory_card_directory.h"
#include "main_memory_card_io.h"
#include "main_memory_card_transfer.h"

#if MML2_REGION_US
char g_saveFilePath[25] = "bu00:BASLUS-01140-DASH2?";
#else
char g_saveFilePath[25] = "bu00:BISLPS-02711-DASH2?";
#endif
char g_memoryCardSearchPath[7] = "bu00:*";

/* 0x80047968 */
int ListMemoryCardSaveFiles(const MainMemoryCardState *state, struct DIRENTRY *entry)
{
    int count = 0;
    int channel = state->slot;
    struct DIRENTRY *result;

    g_saveFilePath[23] = '?';
    g_saveFilePath[2] = channel + '0';
    result = firstfile(g_saveFilePath, entry);
    goto checkEntry;
nextEntry:
    count++;
    result = nextfile(entry);
checkEntry:
    if (result) {
        entry = (struct DIRENTRY *)((uint32_t)entry + sizeof(*entry));
        goto nextEntry;
    }
    entry = (struct DIRENTRY *)((uint32_t)entry + sizeof(*entry));
    return count;
}

/* 0x8004789C */
int ListMemoryCardFiles(MainMemoryCardState *state, struct DIRENTRY *entry)
{
    uint16_t blocks;
    long size;

    g_memoryCardSearchPath[2] = state->slot + '0';
    state->fileCount = 0;
    state->totalSizeBytes = 0;
    state->blocksUsed = 0;
    if (firstfile(g_memoryCardSearchPath, entry) == 0) {
        return 0;
    }
    do {
        state->totalSizeBytes += entry->size;
        size = entry->size;
        blocks = state->blocksUsed;
        blocks += (size >> 13) + ((size & 0x1FFF) != 0);
        entry++;
        state->blocksUsed = blocks;
        state->fileCount++;
    } while (nextfile(entry) != 0);
    return state->fileCount;
}

/* 0x800481A8 */
int BeginSaveFileWrite(MainMemoryCardState *state, int slot, void *buffer, int size)
{
    int channel = state->slot;
    g_saveFilePath[23] = slot + '0';
    g_saveFilePath[2] = channel + '0';
    return BeginMemoryCardFileWrite(state, g_saveFilePath, buffer, size, state->fileSlots & (1u << slot));
}

/* 0x80048098 */
long ReadSaveFile(const MainMemoryCardState *state, int slot, void *buffer)
{
    int channel = state->slot;
    g_saveFilePath[23] = slot + '0';
    g_saveFilePath[2] = channel + '0';
    return ReadMemoryCardFile(g_saveFilePath, buffer, state->files[slot]->size);
}

/* 0x800480E4 */
long ReadSaveFileBytes(const MainMemoryCardState *state, int slot, void *buffer, long size)
{
    int channel = state->slot;
    g_saveFilePath[23] = slot + '0';
    g_saveFilePath[2] = channel + '0';
    return ReadMemoryCardFile(g_saveFilePath, buffer, size);
}

/* 0x80048120 */
long WriteSaveFileBlock(const MainMemoryCardState *state, int slot, void *buffer)
{
    uint32_t bit = 1u << slot;
    int channel = state->slot;
    g_saveFilePath[23] = slot + '0';
    g_saveFilePath[2] = channel + '0';
    return WriteMemoryCardFile(g_saveFilePath, buffer, 0x1000, state->fileSlots & bit);
}

/* 0x80048170 */
long BeginSaveFileRead(MainMemoryCardState *state, int slot, void *buffer, long size)
{
    int channel = state->slot;
    g_saveFilePath[23] = slot + '0';
    g_saveFilePath[2] = channel + '0';
    return BeginMemoryCardFileRead(state, g_saveFilePath, buffer, size);
}
