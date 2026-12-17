#ifndef MML2_GAME_FLAG_LOAD_H
#define MML2_GAME_FLAG_LOAD_H

#include "game_flag_storage.h"
#include "save_data.h"

/* This save buffer has the same fixed address on both discs. */
#define g_saveBuffer (*(SaveData *)FILE_MEMORY(0x801DE800))

#endif
