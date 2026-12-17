#include "ps1_libetc.h"
#include "ps1_libapi.h"
#include "libapi.h"
#include "libetc.h"
#include "main_memory_card_transfer.h"

/* 0x80047AA0 */
long BeginMemoryCardFileRead(MainMemoryCardState *state, char *name, void *buffer, long size)
{
    int tries;
    long descriptor;
    long result;

    tries = 90;
    for (;;) {
        descriptor = Ps1Open(name, FASYNC | FREAD);
        tries--;
        if (descriptor != -1)
            break;
        if (tries == 0)
            return -1;
        VSync(1);
    }
    ClearMemoryCardEvents();
    tries = 90;
    for (;;) {
        result = Ps1Read(descriptor, buffer, size);
        tries--;
        if (result != -1)
            break;
        if (tries == 0) {
            Ps1Close(descriptor);
            return -1;
        }
        VSync(1);
    }
    state->descriptor = descriptor;
    return descriptor;
}

/* 0x80047B88 */
long WriteMemoryCardFile(char *name, void *buffer, uint32_t size, uint32_t exists)
{
    int tries;
    long descriptor;
    long result;

    if (exists == 0) {
        tries = 90;
        for (;;) {
            /* The upper half of the mode gives the size in 8 KB card blocks. */
            descriptor = Ps1Open(name, ((size & 0x1fff) != 0 ? (size >> 13) + 1 : size >> 13) << 16 | FCREAT);
            if (descriptor != -1)
                break;
            if (--tries == 0)
                return 0;
            VSync(1);
        }
        Ps1Close(descriptor);
    }
    tries = 90;
    for (;;) {
        descriptor = Ps1Open(name, FWRITE);
        if (descriptor != -1)
            break;
        if (--tries == 0)
            return 0;
        VSync(1);
    }
    tries = 90;
    for (;;) {
        result = Ps1Write(descriptor, buffer, size);
        if (result != -1)
            break;
        if (--tries == 0) {
            result = 0;
            break;
        }
        VSync(1);
    }
    Ps1Close(descriptor);
    return result;
}

/* 0x80047CC8 */
long BeginMemoryCardFileWrite(MainMemoryCardState *state, char *name, void *buffer, uint32_t size, uint32_t exists)
{
    int tries;
    long descriptor;
    long result;

    if (exists == 0) {
        tries = 90;
        for (;;) {
            /* The upper half of the mode gives the size in 8 KB card blocks. */
            descriptor = Ps1Open(name, ((size & 0x1fff) != 0 ? (size >> 13) + 1 : size >> 13) << 16 | FCREAT);
            if (descriptor != -1)
                break;
            if (--tries == 0)
                return -1;
            VSync(1);
        }
        Ps1Close(descriptor);
    }
    tries = 90;
    for (;;) {
        descriptor = Ps1Open(name, FASYNC | FWRITE);
        if (descriptor != -1)
            break;
        if (--tries == 0)
            return -1;
        VSync(1);
    }
    ClearMemoryCardEvents();
    tries = 90;
    for (;;) {
        result = Ps1Write(descriptor, buffer, size);
        if (result != -1)
            break;
        if (--tries == 0) {
            Ps1Close(descriptor);
            return -1;
        }
        VSync(1);
    }
    state->descriptor = descriptor;
    return descriptor;
}
