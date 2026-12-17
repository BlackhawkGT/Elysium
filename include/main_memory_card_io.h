#ifndef MML2_MAIN_MEMORY_CARD_IO_H
#define MML2_MAIN_MEMORY_CARD_IO_H

#include "main_memory_card.h"

extern uint32_t g_memoryCardStatus;

long ReadMemoryCardFile(char *name, void *buffer, long size);
uint32_t FinishMemoryCardTransfer(const MainMemoryCardState *state);

#endif
