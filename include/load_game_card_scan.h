#ifndef MML2_LOAD_GAME_CARD_SCAN_H
#define MML2_LOAD_GAME_CARD_SCAN_H
#include "load_game_menu.h"
#include "main_memory_card_file_list.h"
#include "save_data.h"
typedef struct SaveSlotSummary {
    union {
        uint32_t word;
        struct {
            uint8_t stage;
            uint8_t area;
            uint8_t difficulty;
            uint8_t location;
        } fields;
    } info;
    uint32_t playTime;
} SaveSlotSummary;
extern SaveSlotSummary g_saveSlotSummaries[5];
/* The directory workspace follows the fixed save buffer on both discs. */
#define g_saveDirectoryWorkspace ((struct DIRENTRY *)FILE_MEMORY(0x801E0800))
#endif
