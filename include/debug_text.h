#ifndef MML2_DEBUG_TEXT_H
#define MML2_DEBUG_TEXT_H

#include "scalar_types.h"

#define DEBUG_NUMBER_SIGNED 0x08000000u
#define DEBUG_NUMBER_PREFIX 0x04000000u
#define DEBUG_NUMBER_LEFT 0x80000000u
#define DEBUG_NUMBER_ZERO_PAD 0x40000000u
/* Read the argument as a long (%l). */
#define DEBUG_NUMBER_LONG 0x10000000u

extern const char g_debugNumberDigits[];
int FormatDebugNumber(uint32_t flags, int value, uint8_t *out, int width);

#endif
