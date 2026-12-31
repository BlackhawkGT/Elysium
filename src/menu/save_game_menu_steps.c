#include "card_menu_status.h"
#include "flag_names.h"
#include "game_functions.h"
#include "message_data.h"
#include "message_ids.h"
#include "save_game_menu_status.h"

/* 0x800E8758 */
void RunSaveGameCardPrompt(SaveGameMenu *menu, MainMemoryCardState *card)
{
    int result = UpdateCardMenuStatus(menu, card);
    int messageResult;

    if (result == -1)
        return;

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
                    menu->progress.bytes.subPhase = 1;
                case 1:
                    messageResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NO_MEMORY_CARD);
                    if (messageResult != -1) {
                        menu->flagData.flagsLow = 1;
                        menu->progress.bytes.subPhase++;
                    }
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0)
                        menu->progress.steps = 4;
                    if (result > 0) {
                        ResetMessageBox(2, 0);
                        menu->progress.bytes.step = 4;
                        menu->progress.bytes.phase = 1;
                        menu->progress.bytes.subPhase = 0;
                    }
                    break;
            }
            break;
        case 2:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase = 1;
                case 1:
                    messageResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_NOT_ENOUGH_BLOCKS);
                    if (messageResult != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0)
                        menu->progress.steps = 4;
                    break;
            }
            break;
        default:
            switch (menu->progress.bytes.subPhase) {
                case 0:
                    menu->progress.bytes.subPhase = 1;
                case 1:
                    messageResult = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_SAVE_DATA_DAMAGED);
                    if (messageResult != -1)
                        menu->progress.bytes.subPhase++;
                    break;
                case 2:
                    if (GetMessageBoxStatus(2) == 0)
                        menu->progress.steps = 4;
                    break;
            }
            break;
    }
}

/* 0x800E86C4 */
void SaveGameMenu_Close(LoadGameMenu *menu)
{
    switch (menu->progress.bytes.step) {
        case 0:
            SetGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
            menu->progress.steps = 4;
            break;
        case 1:
            ResetMessageBox(1, 0);
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            ResetMessageBox(4, 0);
            menu->progress.steps = 0;
            ClearGameFlag(FLAG_SAVE_MENU_REQUESTED);
            ClearGameFlag(FLAG_PAUSE_AND_RESET_DISABLED);
            break;
    }
}
