#ifndef MML2_MAIN_FLOW_SAVE_SCAN_H
#define MML2_MAIN_FLOW_SAVE_SCAN_H

#include "main_flow.h"
#include "main_memory_card.h"

long ReadSaveFileBytes(const MainMemoryCardState *state, int slot, void *buffer, long size);

#endif
