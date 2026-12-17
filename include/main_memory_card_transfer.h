#ifndef MML2_MAIN_MEMORY_CARD_TRANSFER_H
#define MML2_MAIN_MEMORY_CARD_TRANSFER_H

#include "main_memory_card.h"

long BeginMemoryCardFileRead(MainMemoryCardState *state, char *name, void *buffer, long size);
long WriteMemoryCardFile(char *name, void *buffer, uint32_t size, uint32_t exists);
long BeginMemoryCardFileWrite(MainMemoryCardState *state, char *name, void *buffer, uint32_t size, uint32_t exists);

#endif
