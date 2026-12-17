#ifndef MML2_MAIN_DEBUG_MEMORY_H
#define MML2_MAIN_DEBUG_MEMORY_H

#include "controller.h"

#define MAIN_RAM_LAST_VIEW_ADDRESS FILE_MEMORY(0x801FFF80u)
#define MAIN_FAST_MEMORY_VIEW_OFFSET 0xE0800000u
#define MAIN_FAST_MEMORY_VIEW_SIZE 897u

void ScrollDebugMemoryAddress(uint32_t *address);

#endif
