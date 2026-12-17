#include "scalar_types.h"

/* 0x80015910 */
void CopyWords(const void *source, void *destination, unsigned count)
{
    const uint32_t *in = source;
    uint32_t *out = destination;
    do {
        uint32_t word = *in++;
        --count;
        *out++ = word;
    } while (count != 0);
}
