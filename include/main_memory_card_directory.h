#ifndef MML2_MAIN_MEMORY_CARD_DIRECTORY_H
#define MML2_MAIN_MEMORY_CARD_DIRECTORY_H

#include "libapi.h"
#include "main_memory_card.h"

extern char g_saveFilePath[25];
extern char g_memoryCardSearchPath[7];

int ListMemoryCardSaveFiles(const MainMemoryCardState *state, struct DIRENTRY *entry);
int ListMemoryCardFiles(MainMemoryCardState *state, struct DIRENTRY *entry);

#endif
