#include "save_game_menu_status.h"
#include "game_functions.h"
#include "gameplay_state.h"
#include "load_game_card_scan.h"
#include "main_memory_card_io.h"
#include "message_data.h"
#include "message_ids.h"
#include "save_data_functions.h"
#include "save_summary.h"
#include "game_flag_load.h"
#include "card_menu_status.h"
#include "clear_time_save.h"

/* 0x800E949C */
void WriteSaveGame(SaveGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    SaveSlotSummary *summary;
    int result;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase = 2; break; /* save list */
            menu->progress.bytes.phase++;
        case 1:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVING);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 2:
            FillSaveSlotSummary((uint8_t)menu->selection.cardAndSave.slot, save, g_playTime, 0);
            BuildSaveFileHeader(save, (uint32_t *)&g_saveSummaryText);
            PackSaveData(&g_saveBuffer);
            menu->progress.bytes.phase++;
        case 3:
            if (g_memoryCardStatus != 0) {
                menu->flagData.flagsLow |= 2;
                menu->progress.bytes.phase++;
            }
            break;
        case 4:
            result = BeginSaveFileWrite(card, menu->selection.cardAndSave.slot, save, 3072);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 5:
            if (FinishMemoryCardTransfer(card) == 0)
                break;
            ResetMessageBox(2, 0);
            summary = SaveListSummary(menu->selection.cardAndSave.slot); /* save list */
            summary->info.fields.stage = save->stage;
            summary->info.fields.area = save->area;
            summary->info.fields.difficulty = save->difficulty;
            summary->info.fields.location = save->location;
            summary->playTime = save->playTime;
            menu->progress.bytes.phase++;
        case 6:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DONE);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 7:
            if (GetMessageBoxStatus(2) == 0) {
                menu->progress.steps = 1;
                menu->flagData.flagsLow &= ~2;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}
