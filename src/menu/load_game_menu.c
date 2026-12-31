#include "card_menu_status.h"
#include "clear_time_save.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_flag_load.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "load_game_card_scan.h"
#include "load_game_menu.h"
#include "main_memory_card_io.h"
#include "main_memory_card_operation.h"
#include "main_video_task.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "save_data.h"
#include "save_data_functions.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800B027C */
void LoadGameMenu_ListSaves(LoadGameMenu *menu)
{
    menu->progress.steps = 4;
}

/* 0x800B0CB4 */
int PollLoadGameCard(LoadGameMenu *menu, MainMemoryCardState *card)
{
    if (CheckMemoryCard(card)) {
        if (g_memoryCardStatus == 4) {
            if (menu->readRetry) {
                card->checkState = 0;
                return -1;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800B0DE8 */
int CheckLoadGameCardStatus(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result;
    if (g_memoryCardStatus == 0) {
        return 0;
    }
    switch (g_memoryCardStatus & 0x7fffffff) {
        case 0x10:
            if (menu->progress.stepAndPhase != 0x402) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 4;
                menu->progress.bytes.subPhase = 0;
            }
            result = -2;
            break;
        case 4:
            if (menu->progress.stepAndPhase != 0x102) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 1;
                menu->progress.bytes.subPhase = 0;
            }
            result = -2;
            break;
        case 1:
            result = 1;
            break;
        case 2:
        case 8:
        case 0x20:
        default:
            if (menu->flagData.flagBytes.cardStatusFrames < 15) {
                if (menu->cardStatus == g_memoryCardStatus) {
                    menu->flagData.flagBytes.cardStatusFrames++;
                } else {
                    menu->flagData.flagBytes.cardStatusFrames = 0;
                }
                return 0;
            }
            if (menu->progress.stepAndPhase != 2) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 0;
                menu->progress.bytes.subPhase = 0;
            }
            result = -2;
            break;
    }
    if (result > 0 && (int32_t)g_memoryCardStatus < 0) {
        if (menu->progress.stepAndPhase != 0x104) {
            menu->progress.bytes.step = 4;
            menu->progress.bytes.phase = 1;
            menu->progress.bytes.subPhase = 0;
        } else {
            menu->progress.bytes.subPhase = 3;
        }
        result = -1;
    }
    return result;
}

/* 0x800AFE50 */
void LoadGameMenu_Open(LoadGameMenu *menu)
{
    switch (menu->progress.bytes.step) {
        case 0:
            switch (menu->progress.bytes.phase) {
                case 0:
                    ResetAllMessageBoxes(1);
                    StartScreenFade(FADE_IN_FROM_BLACK, 0);
                    menu->progress.bytes.phase++;
                case 1:
                    if (OpenMessageBox(1, g_loadGameMessages, MESSAGE_LOAD_GAME_TITLE) != -1) {
                        menu->progress.steps = 4;
                    }
            }
            break;
        case 1:
            switch (menu->progress.bytes.phase) {
                case 0:
                    if (g_screenFadeDirection != 0) {
                        break;
                    }
                    menu->progress.bytes.phase++;
                case 1:
                    if (g_drawBufferIndex == 0) {
                        if (menu->flagData.flagsLow & LOAD_GAME_MENU_CANCELED) {
                            StartScreenFade(FADE_OUT_TO_BLACK, 0);
                        } else {
                            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
                            menu->progress.bytes.phase++;
                        }
                        menu->progress.bytes.phase++;
                    }
                    break;
                case 2:
                    if (g_screenFadeDirection != 0) {
                        break;
                    }
                    menu->progress.bytes.phase++;
                case 3:
                    menu->flagData.flagsLow |= LOAD_GAME_MENU_DONE;
                    break;
            }
            break;
    }
}

/* 0x800B0288 */
void LoadGameMenu_ChooseCard(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result;
    SaveSlotSummary *summary;
    SaveData *save = &g_saveBuffer;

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
                    result = OpenMessageBox(4, g_loadGameMessages, MESSAGE_LOAD_GAME_SELECT_SLOT);
                    if (result == -1) {
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(2, g_loadGameMessages, MESSAGE_LOAD_GAME_SLOT_CHOICE);
                    if (result != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 3:
                    if (GetMessageBoxStatus(2) == 0) {
                        switch ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8) {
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
                            /* Any number above 1 compiles the same here. */
                            case 2:
                            default:
                                menu->progress.steps = 1;
                                menu->flagData.flagsLow |= LOAD_GAME_MENU_CANCELED;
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
                    if (menu->selection.cardAndSave.cardSlot != 0) {
                        result = OpenMessageBox(4, g_loadGameMessages, MESSAGE_LOAD_GAME_SLOT_2);
                    } else {
                        result = OpenMessageBox(4, g_loadGameMessages, MESSAGE_LOAD_GAME_SLOT_1);
                    }
                    if (result == -1) {
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 2:
                    result = OpenMessageBox(3, g_systemMessages, MESSAGE_SYSTEM_CHECKING_MEMORY_CARD);
                    if (result == -1) {
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 3:
                    card->checkState = 0;
                    card->slot = menu->selection.slotByte;
                    menu->readRetry = 6;
                    if (g_ticksPerFrame == 1) {
                        menu->retryTimer = 150;
                    } else {
                        menu->retryTimer = 75;
                    }
                    menu->progress.bytes.subPhase++;
                case 4:
                    if (--menu->retryTimer != 0) {
                        result = PollLoadGameCard(menu, card);
                        if (result == 0) {
                            break;
                        }
                        if (result < 0) {
                            menu->readRetry--;
                            break;
                        }
                    } else {
                        if (g_memoryCardStatus == 0) {
                            g_memoryCardStatus = 0x20;
                        }
                    }
                    menu->progress.bytes.subPhase++;
                case 5:
                    result = CheckLoadGameCardStatus(menu, card);
                    if (result != 0) {
                        if (result > 0) {
                            menu->progress.bytes.subPhase = 0;
                            menu->progress.bytes.phase++;
                        }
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
                    menu->selection.cardAndSave.slot++;
                    if (menu->selection.cardAndSave.slot >= 5) {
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
                    if (result != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 4:
                    if (FinishMemoryCardTransfer(card) != 0) {
                        if (VerifySaveChecksum(save, 1) != 0) {
                            menu->progress.bytes.subPhase = 9;
                        } else {
                            summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                            summary->info.fields.stage = save->stage;
                            summary->info.fields.area = save->area;
                            summary->info.fields.difficulty = save->difficulty;
                            summary->info.fields.location = save->location;
                            summary->playTime = save->playTime;
                            menu->progress.bytes.subPhase = 2;
                        }
                    }
                    break;
                case 8:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1a;
                    summary->playTime = -1;
                    menu->progress.bytes.subPhase = 2;
                    break;
                case 9:
                    summary = &g_saveSlotSummaries[menu->selection.cardAndSave.slot];
                    summary->info.word = 0;
                    summary->info.fields.location = 0x1b;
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
    UpdateCardMenuStatus_Demo(menu, card);
}

/* 0x800B085C */
void LoadGameMenu_ChooseSave(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result;
    MessageWindow *window;
    int choice;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            OpenSaveList(); /* save list */
            menu->progress.bytes.phase++;
        case 1:
            g_shownSaveSlot = 0;
            result = OpenMessageBox(3, g_loadGameMessages, MESSAGE_LOAD_GAME_FILE_ROW);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 2:
            menu->selection.cardAndSave.slot = -1;
            result = OpenMessageBox(2, g_loadGameMessages, MESSAGE_LOAD_GAME_FILE_LIST);
            if (result == -1)
                break;
            ShowSaveList(); /* save list */
            menu->progress.bytes.phase++;
        case 3:
            window = &g_messageBoxes[2];
            choice = (window->flags & MESSAGE_CHOICE_MASK(2)) >> 8;
            g_shownSaveSlot = choice;
            if (GetMessageBoxStatus(2) != 0)
                break;
            g_shownSaveSlot = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8;
            if (g_shownSaveSlot >= 0) {
                if (g_shownSaveSlot < 5) {
                    menu->selection.cardAndSave.slot = g_shownSaveSlot;
                    menu->selection.cardAndSave.slot = SaveListSlot(g_shownSaveSlot); /* save list */
                    menu->progress.bytes.phase++;
                    break;
                }
            }
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            menu->progress.steps = 1; /* save list */
            menu->flagData.flagsLow |= LOAD_GAME_MENU_CANCELED; /* save list */
            break;
        case 4:
            if (SaveSlotUsed(menu->selection.cardAndSave.slot)) { /* save list */
                menu->progress.bytes.phase++;
            } else {
                menu->progress.bytes.phase = 10;
            }
            break;
        case 5:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_LOAD_ASK);
            if (result != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 6:
            if (GetMessageBoxStatus(2) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) == 0) {
                    menu->progress.steps = 6;
                } else {
                    menu->progress.bytes.phase = 2;
                }
            }
            break;
        case 10:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_SAVE_DATA);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 11:
            if (GetMessageBoxStatus(2) == 0) {
                menu->progress.bytes.phase = 0;
            }
            break;
    }
    UpdateCardMenuStatus_Demo(menu, card);
}

/* 0x800AFFEC */
void LoadGameMenu_HandleCardErrors(LoadGameMenu *menu, MainMemoryCardState *card)
{
    int result = UpdateCardMenuStatus_Demo(menu, card);
    uint32_t openResult;
    if (result == -1) {
        return;
    }
    if (menu->progress.bytes.subPhase == 0) {
        ResetMessageBox(2, 0);
        ResetMessageBox(3, 0);
        menu->flagData.flagsLow |= 0x11;
        card->checkState = 0;
        menu->cardRetry = 4;
        menu->flagData.flagBytes.cardStatusFrames = 0;
    }
    switch (menu->progress.bytes.phase) {
        case 1:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_MEMORY_CARD);
                    if (openResult != -1) {
                        menu->flagData.flagsLow = 1;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    if (result > 0) {
                        ResetMessageBox(2, 0);
                        menu->progress.bytes.step = 4;
                        menu->progress.bytes.phase = 1;
                        menu->progress.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 4:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_SAVE_DATA);
                    if (openResult == -1) {
                        break;
                    }
                    menu->progress.bytes.subPhase++;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
        case 3:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
        default:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase++;
                case 1:
                    openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (openResult != -1) {
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0) {
                        menu->progress.steps = 4;
                    }
                    break;
            }
            break;
    }
}

/* The card is read asynchronously before the save data is checked. */
/* 0x800B0AE8 */
void LoadGameMenu_LoadSave(LoadGameMenu *menu, MainMemoryCardState *card)
{
    SaveData *save = &g_saveBuffer;
    uint32_t openResult;
    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase = 2; break; /* save list */
            menu->progress.bytes.phase++;
        case 1:
            openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_LOADING);
            if (openResult == -1) {
                break;
            }
            menu->progress.bytes.phase++;
        case 2:
            if (g_memoryCardStatus) {
                menu->flagData.flagsLow |= 4;
                menu->progress.bytes.phase++;
            }
            break;
        case 3:
            if (BeginSaveFileRead(card, menu->selection.cardAndSave.slot, save, 3072) != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 4:
            if (!FinishMemoryCardTransfer(card)) {
                break;
            }
            ResetMessageBox(2, 0);
            menu->progress.bytes.phase++;
        case 5:
            if (VerifySaveChecksum(save, 0) != 0) {
                menu->progress.bytes.step = 2;
                menu->progress.bytes.phase = 3;
                menu->progress.bytes.subPhase = 0;
                menu->progress.bytes.unusedErrorByte = 0;
                break;
            }
            menu->progress.bytes.phase++;
            break;
        case 6:
            openResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_LOAD_DONE);
            if (openResult != -1) {
                menu->progress.bytes.phase++;
            }
            break;
        case 7:
            if ((GetMessageBoxStatus(2) & 4) != 0) {
                menu->flagData.flagsLow |= LOAD_GAME_MENU_LOADED;
                menu->progress.steps = 1;
            }
            break;
    }
    UpdateCardMenuStatus_Demo(menu, card);
}
