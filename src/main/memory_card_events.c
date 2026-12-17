#include "ps1_libapi.h"
#include "libcard.h"
#include "main_memory_card_setup.h"
#include "main_memory_card_flags.h"
#include "main_threads.h"
#include "main_memory_card.h"

uint32_t g_memoryCardSoftwareCompleteEvent;
uint32_t g_memoryCardSoftwareErrorEvent;
uint32_t g_memoryCardSoftwareTimeoutEvent;
uint32_t g_memoryCardNewCardEvent;
uint32_t g_memoryCardHardwareCompleteEvent;
uint32_t g_memoryCardHardwareErrorEvent;
uint32_t g_memoryCardHardwareTimeoutEvent;

/* 0x80047ED4 */
void ClearMemoryCardEvents(void)
{
    g_memoryCardState.flags = 0;
    TestEvent(g_memoryCardSoftwareCompleteEvent);
    TestEvent(g_memoryCardSoftwareErrorEvent);
    TestEvent(g_memoryCardSoftwareTimeoutEvent);
    TestEvent(g_memoryCardNewCardEvent);
}

/* 0x80047F20 */
void ClearMemoryCardHardwareEvents(void)
{
    g_memoryCardState.flags = 0;
    TestEvent(g_memoryCardHardwareCompleteEvent);
    TestEvent(g_memoryCardHardwareErrorEvent);
    TestEvent(g_memoryCardHardwareTimeoutEvent);
}

/* 0x8004743C */
void InitializeMemoryCardSystem(void)
{
    EnterCriticalSection();
    g_memoryCardSoftwareCompleteEvent =
        OpenEvent(SwCARD, EvSpIOE, EvMdINTR, (long (*)())MemoryCardSoftwareCompleteCallback);
    g_memoryCardSoftwareErrorEvent =
        OpenEvent(SwCARD, EvSpERROR, EvMdINTR, (long (*)())MemoryCardSoftwareErrorCallback);
    g_memoryCardSoftwareTimeoutEvent =
        OpenEvent(SwCARD, EvSpTIMOUT, EvMdINTR, (long (*)())MemoryCardSoftwareTimeoutCallback);
    g_memoryCardNewCardEvent = OpenEvent(SwCARD, EvSpNEW, EvMdINTR, (long (*)())MemoryCardNewCardCallback);
    g_memoryCardHardwareCompleteEvent =
        OpenEvent(HwCARD, EvSpIOE, EvMdINTR, (long (*)())MemoryCardHardwareCompleteCallback);
    g_memoryCardHardwareErrorEvent =
        OpenEvent(HwCARD, EvSpERROR, EvMdINTR, (long (*)())MemoryCardHardwareErrorCallback);
    g_memoryCardHardwareTimeoutEvent =
        OpenEvent(HwCARD, EvSpTIMOUT, EvMdINTR, (long (*)())MemoryCardHardwareTimeoutCallback);
    ExitCriticalSection();
    EnableEvent(g_memoryCardSoftwareCompleteEvent);
    EnableEvent(g_memoryCardSoftwareErrorEvent);
    EnableEvent(g_memoryCardSoftwareTimeoutEvent);
    EnableEvent(g_memoryCardNewCardEvent);
    EnableEvent(g_memoryCardHardwareCompleteEvent);
    EnableEvent(g_memoryCardHardwareErrorEvent);
    EnableEvent(g_memoryCardHardwareTimeoutEvent);
    InitCARD(0);
    StartCARD();
    _bu_init();
}
