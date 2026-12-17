#include "debug_text.h"

/* 0x80017614 */
int FormatDebugNumber(uint32_t flags, int value, uint8_t *out, int width)
{
    uint8_t digits[32];
    short length;
    short i;
    uint32_t number = value;

    if ((flags & DEBUG_NUMBER_SIGNED) && value < 0) {
        number = ~number + 1;
    }
    length = 0;
    do {
        digits[length++] = g_debugNumberDigits[number % ((flags & 0xf) + 1)];
        number /= (flags & 0xf) + 1;
    } while (number != 0);
    if (flags & 0xff0) {
        digits[length++] = (flags & 0xff0) >> 4;
        flags |= DEBUG_NUMBER_PREFIX;
    }
    if (width - length > 0) {
        if (flags & DEBUG_NUMBER_LEFT) {
            i = length;
            while (length > 0) {
                *out++ = digits[--length];
            }
            while (length++ < width - i) {
                *out++ = ' ';
            }
        } else {
            i = width - length;
            if (flags & DEBUG_NUMBER_ZERO_PAD) {
                if (flags & DEBUG_NUMBER_PREFIX) {
                    *out++ = digits[--length];
                }
                while (i-- > 0) {
                    *out++ = '0';
                }
            } else {
                while (i-- > 0) {
                    *out++ = ' ';
                }
            }
            while (length > 0) {
                *out++ = digits[--length];
            }
        }
    } else {
        width = 0;
        while (length > 0) {
            *out++ = digits[--length];
            width++;
        }
    }
    return width;
}
