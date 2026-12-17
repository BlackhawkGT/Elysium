#include <stdint.h>
#include <string.h>

/* 0x80015930 (both versions). C for the original's hand-written assembly. Copies blockCount blocks of 16 bytes from
   source to destination, front to back, each block read in full before any of it is written. The count is tested after
   each block, so a count of 0 copies 2^32 blocks. On the PS1 both pointers must be 4-byte aligned. */
void Copy16ByteUnits(const void *source, void *destination, uint32_t blockCount)
{
    const uint8_t *from = source;
    uint8_t *to = destination;
    uint32_t block[4];

    do {
        memcpy(block, from, sizeof(block));
        memcpy(to, block, sizeof(block));
        from += sizeof(block);
        to += sizeof(block);
    } while (--blockCount != 0);
}

/* 0x80015968 (both versions). C for the original's hand-written assembly. Copies blockCount blocks of 32 bytes from
   source to destination, front to back, each block read in full before any of it is written. The count is tested after
   each block, so a count of 0 copies 2^32 blocks. On the PS1 both pointers must be 4-byte aligned. */
void Copy32ByteUnits(const void *source, void *destination, uint32_t blockCount)
{
    const uint8_t *from = source;
    uint8_t *to = destination;
    uint32_t block[8];

    do {
        memcpy(block, from, sizeof(block));
        memcpy(to, block, sizeof(block));
        from += sizeof(block);
        to += sizeof(block);
    } while (--blockCount != 0);
}

/* 0x80015A58 (both versions). C for the original's hand-written assembly. Zeroes the 32-bit words from first to last,
   both included, and stops only when it reaches last exactly, so last must be first plus a multiple of 4 bytes and not
   below first, or it runs on through memory. Callers often pass the address of the last field to clear, so a changed
   struct layout changes how much gets cleared. */
void ZeroWordRange(void *first, void *last)
{
    uint32_t *word = first;
    last = DataAreaEnd(last);

    do {
        *word = 0;
    } while (word++ != last);
}

/* 0x80015A6C (both versions). C for the original's hand-written assembly. Sets the 32-bit words from first to last,
   both included, to 0xFFFFFFFF. As with ZeroWordRange, last must be first plus a multiple of 4 bytes and not
   below first, or the loop never stops. */
void FillWordRangeWithFF(void *first, void *last)
{
    uint32_t *word = first;

    do {
        *word = 0xFFFFFFFF;
    } while (word++ != last);
}
