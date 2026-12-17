#include "ps1_libetc.h"
#include "ps1_libapi.h"
#include "libapi.h"
#include "libetc.h"
#include "main_memory_card_io.h"
#include "main_memory_card_status.h"

/* 0x800479D0 */
long ReadMemoryCardFile(char *name, void *buffer, long size)
{
    int tries = 90;
    long descriptor;
    long result;

    for (;;) {
        descriptor = Ps1Open(name, FREAD);
        tries--;
        if (descriptor != -1) {
            break;
        }
        if (tries == 0) {
            return 0;
        }
        VSync(1);
    }
    tries = 90;
    for (;;) {
        result = Ps1Read(descriptor, buffer, size);
        tries--;
        if (result != -1) {
            break;
        }
        result = 0;
        if (tries == 0) {
            break;
        }
        VSync(1);
    }
    Ps1Close(descriptor);
    return result;
}

/* 0x80047E48 */
uint32_t FinishMemoryCardTransfer(const MainMemoryCardState *state)
{
    uint32_t status = GetMemoryCardSoftwareStatus();

    switch (status) {
        case 1:
        case 2:
        case 4:
        case 8:
            g_memoryCardStatus = status;
            Ps1Close(state->descriptor);
            break;
        default:
            g_memoryCardStatus = 0;
            break;
    }
    return g_memoryCardStatus;
}
