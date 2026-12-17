#ifndef MML2_MEMORY_ROUTINE_ADDRESSES_H
#define MML2_MEMORY_ROUTINE_ADDRESSES_H

/* Fixed addresses that src/system/memory_routines.s loads as plain numbers. The last two are
   g_vramStagingDirtyRows and g_vramStagingRows. */
#if MML2_REGION_JP
#define SAVED_STACK_POINTER_ADDRESS 0x80079264
#define VRAM_STAGING_DIRTY_ROWS_ADDRESS 0x80079038
#define VRAM_STAGING_ROWS_ADDRESS 0x80088358
#else
#define SAVED_STACK_POINTER_ADDRESS 0x80078FBC
#define VRAM_STAGING_DIRTY_ROWS_ADDRESS 0x80078D90
#define VRAM_STAGING_ROWS_ADDRESS 0x800880B0
#endif

#endif
