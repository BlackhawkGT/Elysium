#include "main_debug_dump.h"

/* 0x80012414 */
void PrintDebugMemoryDump(void *address, uint32_t width)
{
    uint32_t i;

    g_debugTextPage = 0;
    switch (width) {
        case 0: {
            int32_t *words = address;
            for (i = 0; i < 16; i++) {
                PrintDebugText(((i + 5) << 12) | 0x10, g_debugDumpWordFormat, &words[i * 2], words[i * 2],
                               words[i * 2 + 1]);
            }
            break;
        }
        case 1: {
            uint16_t *halfwords = address;
            for (i = 0; i < 16; i++) {
                PrintDebugText(((i + 5) << 12) | 0x10, g_debugDumpHalfwordFormat, &halfwords[i * 4], halfwords[i * 4],
                               halfwords[i * 4 + 1], halfwords[i * 4 + 2], halfwords[i * 4 + 3]);
            }
            break;
        }
        case 2: {
            uint8_t *bytes = address;
            for (i = 0; i < 16; i++) {
                PrintDebugText(((i + 5) << 12) | 0x10, g_debugDumpByteFormat, &bytes[i * 8], bytes[i * 8],
                               bytes[i * 8 + 1], bytes[i * 8 + 2], bytes[i * 8 + 3], bytes[i * 8 + 4], bytes[i * 8 + 5],
                               bytes[i * 8 + 6], bytes[i * 8 + 7]);
            }
            break;
        }
    }
}
