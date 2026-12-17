#include "save_game_menu_status.h"
#include "game_functions.h"
#include "game_macros.h"
#include "main_memory_card_io.h"
#include "message_ids.h"
#include "main_memory_card_file_list.h"
#include "message_data.h"
#include "save_data_functions.h"
#include "load_game_card_scan.h"
#include "clear_time_screen.h"
#include "game_flag_load.h"
#include "card_menu_status.h"
#include "message_flags.h"

/* 0x800E842C */
void ScanSaveGameCard(SaveGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    SaveSlotSummary *summary;
    int result;
    uint32_t choice;

    switch (menu->progress.bytes.phase) {
        case 0:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(3, 0);
                    ResetMessageBox(4, 0);
                    menu->flagData.flagsLow &= ~1;
                    SKIP_SAVE_CARD_QUESTION(menu, card); break; /* save list */
                    menu->progress.bytes.subPhase++;
                case 1:
                    result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SELECT_SLOT);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(2, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_CHOICE);
                    if (result != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 3:
                    if (GetMessageBoxStatus(2) == 0) {
                        choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8;
                        switch (choice) {
                            case 0:
                                menu->selection.cardAndSave.cardSlot = 0;
                                menu->progress.bytes.subPhase = 0;
                                menu->progress.bytes.phase++;
                                break;
                            case 1:
                                menu->selection.cardAndSave.cardSlot = 1;
                                menu->progress.bytes.subPhase = 0;
                                menu->progress.bytes.phase++;
                                break;
                            /* Cancel. Any number other than 0 and 1 compiles the same here. */
                            case 2:
                            default:
                                menu->progress.steps = 1;
                                break;
                        }
                        ResetMessageBox(4, 0);
                    }
                    break;
            }
            break;
        case 1:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ResetMessageBox(2, 0);
                    ResetMessageBox(3, 0);
                    ResetMessageBox(4, 0);
                    menu->flagData.flagsLow &= ~1;
                    menu->progress.bytes.subPhase++;
                case 1:
                    if (menu->selection.cardAndSave.cardSlot != 0)
                        result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_2);
                    else
                        result = OpenMessageBox(4, g_stage54Event76Messages, MESSAGE_SAVE_GAME_SLOT_1);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(3, g_systemMessages, MESSAGE_SYSTEM_CHECKING_MEMORY_CARD);
                    if (result == -1)
                        break;
                    menu->progress.bytes.subPhase++;
                case 3:
                    card->checkState = 0;
                    card->slot = menu->selection.cardAndSave.cardSlot;
                    menu->readRetry = 6;
                    if (g_ticksPerFrame == 1)
                        menu->retryTimer = 120;
                    else
                        menu->retryTimer = 60;
                    menu->progress.bytes.subPhase++;
                case 4:
                    if (--menu->retryTimer != 0) {
                        result = PollLoadGameCard(menu, card);
                        if (result == 0)
                            break;
                        if (result < 0) {
                            menu->readRetry--;
                            break;
                        }
                    } else if (g_memoryCardStatus == 0) {
                        g_memoryCardStatus = 0x20;
                    }
                    menu->progress.bytes.subPhase++;
                case 5:
                    result = ApplySaveGameMenuCardStatus(menu, card);
                    if (result == 0)
                        break;
                    if (result > 0) {
                        menu->progress.bytes.subPhase = 0;
                        menu->progress.bytes.phase++;
                    }
                    break;
            }
            break;
        case 2:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    ScanMemoryCardSaveFiles(card, g_saveDirectoryWorkspace);
                    menu->flagData.flagsLow |= 1;
                    card->checkState = 0;
                    menu->cardRetry = 4;
                    menu->selection.cardAndSave.slot = -1;
                    menu->progress.bytes.subPhase = 10; break; /* save list */
                    menu->progress.bytes.subPhase++;
                case 1:
                    if (g_memoryCardStatus != 0) {
                        menu->flagData.flagsLow |= 4;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (++menu->selection.cardAndSave.slot >= 5) {
                        menu->progress.bytes.subPhase = 10;
                        break;
                    }
                    if (((card->fileSlots >> menu->selection.cardAndSave.slot) & 1) == 0) {
                        menu->progress.bytes.subPhase = 8;
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 3:
                    result = BeginSaveFileRead(card, menu->selection.cardAndSave.slot, save, 384);
                    if (result != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 4:
                    if (FinishMemoryCardTransfer(card) == 0)
                        break;
                    if (VerifySaveChecksum(save, 1) != 0) {
                        menu->progress.bytes.subPhase = 9;
                        break;
                    }
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.fields.stage = save->stage;
                    summary->info.fields.area = save->area;
                    summary->info.fields.difficulty = save->difficulty;
                    summary->info.fields.location = save->location;
                    summary->playTime = save->playTime;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 8:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1A;
                    summary->playTime = -1;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 9:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1B;
                    summary->playTime = -1;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 10:
                    ResetMessageBox(3, 0);
                    menu->progress.steps = 5;
                    menu->flagData.flagsLow &= ~4;
                    break;
            }
            break;
    }
    UpdateCardMenuStatus(menu, card);
}
