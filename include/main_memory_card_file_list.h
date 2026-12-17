#ifndef MML2_MAIN_MEMORY_CARD_FILE_LIST_H
#define MML2_MAIN_MEMORY_CARD_FILE_LIST_H

#include "main_memory_card_directory.h"

int ScanMemoryCardSaveFiles(MainMemoryCardState *state, struct DIRENTRY *entries);
int RegisterMemoryCardFile(MainMemoryCardState *state, struct DIRENTRY *entry);

#endif
