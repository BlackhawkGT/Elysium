#include "main_memory_card_file_list.h"
#include "main_memory_card.h"

/* 0x80047FE0 */
int ScanMemoryCardSaveFiles(MainMemoryCardState *state, struct DIRENTRY *entries)
{
    int count;
    int index;

    ListMemoryCardFiles(&g_memoryCardState, entries);
    count = ListMemoryCardSaveFiles(&g_memoryCardState, entries);
    state->fileSlots = 0;
    if (count != 0) {
        for (index = 0; index < count; index++) {
            RegisterMemoryCardFile(state, entries);
            entries++;
        }
    }
    return count;
}

/* 0x8004806C */
int RegisterMemoryCardFile(MainMemoryCardState *state, struct DIRENTRY *entry)
{
    /* Each save file's name ends with a digit, its number on the card. */
    int index = entry->name[18] - '0';

    state->fileSlots |= 1 << index;
    state->files[index] = entry;
    return index;
}
