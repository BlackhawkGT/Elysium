#ifndef MML2_CLEAR_TIME_SAVE_H
#define MML2_CLEAR_TIME_SAVE_H

#include "menus.h"
#include "main_memory_card.h"
#include "load_game_card_scan.h"
#include "message_data.h"
#include "save_data_functions.h"
#include "save_summary.h"

#define g_saveSlotsPresent (g_memoryCardState.fileSlots)
#define g_shownSaveSlot (g_messageBoxes[3].recordIndex)

int IsMemoryCardSaveSlotUnavailable(MainMemoryCardState *card, int slot);
int BeginSaveFileWrite(MainMemoryCardState *card, int slot, void *buffer, int size);
void BuildSaveFileHeader(SaveData *save, uint32_t *title);

#endif
