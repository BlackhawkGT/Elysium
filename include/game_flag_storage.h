#ifndef MML2_GAME_FLAG_STORAGE_H
#define MML2_GAME_FLAG_STORAGE_H

#include "scalar_types.h"

typedef union GameFlagStorage {
    uint8_t bytes[0x120];
    uint32_t words[0x48];
} GameFlagStorage;

#define g_gameFlagStorage (*(GameFlagStorage *)g_gameFlags)

#include "game_bin_flags.h"
#endif
