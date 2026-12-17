#ifndef MML2_MESSAGE_FLAGS_WORD_H
#define MML2_MESSAGE_FLAGS_WORD_H

#include "ps1_libc.h"
#include "game_globals.h"

static inline uint16_t ReadMessageFlagsUpper(void)
{
    uint16_t upper;
    memcpy(&upper, (uint8_t *)&g_messageGlobalFlags + sizeof(upper), sizeof(upper));
    return upper;
}

#define g_messageGlobalFlagsUpper16 ReadMessageFlagsUpper()

#endif
