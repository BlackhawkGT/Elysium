#ifndef MML2_MAIN_MEMORY_CARD_H
#define MML2_MAIN_MEMORY_CARD_H

#include "ps1_libapi.h"
#include "scalar_types.h"
#include "libapi.h"

#define MAIN_MEMORY_CARD_FILE_COUNT 5

typedef struct MainMemoryCardState {
    uint32_t checkState; /* byte 1 is CheckMemoryCard's phase; clearing the word starts the check over */
    uint32_t flags;
    uint8_t slot;
    uint8_t fileCount;
    uint8_t _0A[2];
    uint32_t _0C;
    uint32_t totalSizeBytes;
    uint16_t blocksUsed;
    uint16_t fileSlots;
    long descriptor;
    struct DIRENTRY *files[MAIN_MEMORY_CARD_FILE_COUNT];
} MainMemoryCardState;

extern MainMemoryCardState g_memoryCardState;
/* g_memoryCardState.flags bits, set by the card event callbacks. 0x80 is set both for a new card and for a hardware
   timeout. */
#define MEMORY_CARD_SOFTWARE_DONE 0x01
#define MEMORY_CARD_SOFTWARE_ERROR 0x02
#define MEMORY_CARD_SOFTWARE_TIMEOUT 0x08
#define MEMORY_CARD_HARDWARE_DONE 0x10
#define MEMORY_CARD_HARDWARE_ERROR 0x20
extern uint32_t g_memoryCardSoftwareCompleteEvent;
extern uint32_t g_memoryCardSoftwareErrorEvent;
extern uint32_t g_memoryCardSoftwareTimeoutEvent;
extern uint32_t g_memoryCardNewCardEvent;
extern uint32_t g_memoryCardHardwareCompleteEvent;
extern uint32_t g_memoryCardHardwareErrorEvent;
extern uint32_t g_memoryCardHardwareTimeoutEvent;

void MemoryCardSoftwareCompleteCallback(void);
void MemoryCardSoftwareErrorCallback(void);
void MemoryCardSoftwareTimeoutCallback(void);
void MemoryCardNewCardCallback(void);
void MemoryCardHardwareCompleteCallback(void);
void MemoryCardHardwareErrorCallback(void);
int GetMemoryCardHardwareStatus(void);
int FormatMemoryCard(const MainMemoryCardState *state);
void ClearMemoryCardEvents(void);
void ClearMemoryCardHardwareEvents(void);

#endif
