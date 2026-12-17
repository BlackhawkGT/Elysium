#include "ps1_libapi.h"
#include "main_memory_card.h"

/* 0x800475B0 */
void MemoryCardSoftwareCompleteCallback(void)
{
    g_memoryCardState.flags |= MEMORY_CARD_SOFTWARE_DONE;
}

/* 0x800475CC */
void MemoryCardSoftwareErrorCallback(void)
{
    g_memoryCardState.flags |= MEMORY_CARD_SOFTWARE_ERROR;
}

/* 0x800475E8 */
void MemoryCardSoftwareTimeoutCallback(void)
{
    g_memoryCardState.flags |= MEMORY_CARD_SOFTWARE_TIMEOUT;
}

/* 0x80047604 */
void MemoryCardNewCardCallback(void)
{
    g_memoryCardState.flags |= 0x80;
}

/* 0x80047658 */
void MemoryCardHardwareTimeoutCallback(void)
{
    g_memoryCardState.flags |= 0x80;
}

/* 0x80047620 */
void MemoryCardHardwareCompleteCallback(void)
{
    g_memoryCardState.flags |= MEMORY_CARD_HARDWARE_DONE;
}

/* 0x8004763C */
void MemoryCardHardwareErrorCallback(void)
{
    g_memoryCardState.flags |= MEMORY_CARD_HARDWARE_ERROR;
}

/* 0x80047FA8 */
int GetMemoryCardHardwareStatus(void)
{
    uint32_t flags = g_memoryCardState.flags;

    if (flags & MEMORY_CARD_HARDWARE_DONE) {
        return 1;
    }
    if (flags & MEMORY_CARD_HARDWARE_ERROR) {
        return 2;
    }
    return (flags >> 5) & 4;
}

/* 0x80047E24 */
int FormatMemoryCard(const MainMemoryCardState *state)
{
    return _card_format(state->slot << 4);
}
