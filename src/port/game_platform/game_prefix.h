/* Read before every file of the game code. It takes the place of the decomp's scalar_types.h with the standard integer
   types, and declares the functions the game code calls that the decomp doesn't hold. */
#ifndef MML2_GAME_PREFIX_H
#define MML2_GAME_PREFIX_H

#include <stddef.h>
#include <stdint.h>

#define MML2_SCALAR_TYPES_H
/* On a 64-bit system a pointer takes 8 bytes, and the game's structs that hold pointers grow */
#define POINTERS_ARE_8_BYTES (UINTPTR_MAX > 0xFFFFFFFFu)
/* A member's last 4 bytes, so that a word clear that ends at a pointer takes all of it */
#define LAST_WORD(member) ((uint8_t *)(&(member) + 1) - 4)
/* A timeline step's first word, its part, cue and frames as EventStep lays them out, for the scene scripts that read
   on into their timeline */
#define TIMELINE_STEP_WORD(part, cue, frames) \
    (((uint32_t)(part) & 0xFF) | ((uint32_t)(cue) & 0xFF) << 8 | ((uint32_t)(frames) & 0xFFFF) << 16)

/* Drawing packets and ordering tables link by their places in the memory that holds them, counted in 4-byte words,
   where the PS1 links by the low 24 bits of an address. 0xFFFFFF ends a list. */
#ifdef __cplusplus
extern "C" {
#endif
uint32_t PacketPlace(const void *packet);
void *PacketAt(uint32_t place);
#ifdef __cplusplus
}
#endif
#define PACKET_LIST_END 0xffffff

/* The CPU's 1 KB of fast memory at 0x1F800000 (psx-spx's memory map), kept in g_fastMemory. A pointer there is wider
   than the PS1's 4 bytes, so each place that holds one has its own pointer in g_fastMemoryPointers. */
#define FAST_MEMORY_START 0x1F800000
#define FAST_MEMORY_SIZE 0x400
#ifdef __cplusplus
extern "C" {
#endif
extern uint8_t g_fastMemory[FAST_MEMORY_SIZE];
extern void *g_fastMemoryPointers[FAST_MEMORY_SIZE / 4];
#ifdef __cplusplus
}
#endif
#define FAST_MEMORY(address) ((uintptr_t)g_fastMemory + ((address) - FAST_MEMORY_START))
#define FAST_MEMORY_POINTER(address) ((uintptr_t)&g_fastMemoryPointers[((address) - FAST_MEMORY_START) >> 2])

/* The game's buffers at fixed places in the PS1's main memory from 0x8010C000 to its end, kept in g_fileMemory. */
#define FILE_MEMORY_START 0x8010C000
#define FILE_MEMORY_SIZE (0x80200000 - FILE_MEMORY_START)
#ifdef __cplusplus
extern "C" {
#endif
extern uint8_t g_fileMemory[FILE_MEMORY_SIZE];
#ifdef __cplusplus
}
#endif
#define FILE_MEMORY(address) ((uintptr_t)g_fileMemory + ((address) - FILE_MEMORY_START))

/* The tables of the game's files that the C source holds, which a load of the file puts back as the PS1 reads it fresh
   from the disc, with the calls that save them at start and put back one file's */
typedef struct FileTable {
    const char *file;
    void *table;
    uint32_t size;
} FileTable;
#ifdef __cplusplus
extern "C" {
#endif
void KeepFileTables(void);
void PutBackFileTables(const char *file);
#ifdef __cplusplus
}
#endif

/* A hit sphere keeps its hit record in 19 bits on the PS1. Here they hold the sphere's own number, which finds it. */
#ifdef __cplusplus
extern "C" {
#endif
uint32_t HitRecordNumber(const void *hit);
void *HitRecordAt(uint32_t number);
#ifdef __cplusplus
}
#endif

/* The words that mark models and units 0-31 and 32-63 for release. The game reaches each pair as one array, as the PS1
   keeps them in a row. */
#ifdef __cplusplus
extern "C" {
#endif
extern uint32_t *const g_modelReleaseMasks[2];
extern uint32_t *const g_unitReleaseMasks[2];
#ifdef __cplusplus
}
#endif

/* Windows has a PlaySound (in the sound library SDL links) and an EnterCriticalSection like the PS1 library's, which
   would clash in 64-bit, where names aren't decorated. */
#ifndef __cplusplus
#define PlaySound PlayGameSound
#define EnterCriticalSection EnterGameCriticalSection
#else
extern "C" int PlayGameSound(int sound);
#endif

#include "prefix/game_library.h"
#include "ps1_library/geometry_math.h"
#include "prefix/original_stack.h"
#include "prefix/stale_values.h"
#include "trace/trace.h"
#include "prefix/widescreen.h"
#include "prefix/map_view.h"
#include "prefix/ui.h"
#include "prefix/drawing_hooks.h"
#include "prefix/save_list.h"
#include "prefix/spare_voices.h"
#include "prefix/sound_range.h"
#include "prefix/languages.h"
#include "prefix/text_hooks.h"
#include "prefix/data_views.h"
#include "prefix/declarations.h"

#include "../psp/psp_options.h"
#include "drawing/map_tile.h"

#endif
