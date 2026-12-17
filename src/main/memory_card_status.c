#include "main_memory_card_status.h"

/* 0x80047F60 */
int GetMemoryCardSoftwareStatus(void)
{
    uint32_t flags = g_memoryCardState.flags;

    if (flags & MEMORY_CARD_SOFTWARE_DONE) {
        return 1;
    }
    if (flags & MEMORY_CARD_SOFTWARE_ERROR) {
        return 2;
    }
    if (flags & MEMORY_CARD_SOFTWARE_TIMEOUT) {
        return 4;
    }
    return (flags >> 4) & 8;
}
