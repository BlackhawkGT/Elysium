#include "save_game_menu_status.h"
#include "game_functions.h"
#include "main_memory_card_io.h"
#include "message_data.h"
#include "message_ids.h"
#include "card_menu_status.h"
#include "message_flags.h"

/* 0x800E8998 */
void RunSaveGameCardFormat(SaveGameMenu *menu, MainMemoryCardState *card)
{
    int result;
#if MML2_REGION_US
    unsigned int choice;
#endif

    switch (menu->progress.bytes.phase) {
        case 0:
            ResetMessageBox(2, 0);
            ResetMessageBox(3, 0);
            menu->flagData.flagsLow |= 1;
            menu->progress.bytes.phase++;
        case 1:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_FORMAT_ASK);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 2:
            if (GetMessageBoxStatus(2) == 0) {
#if MML2_REGION_US
                choice = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) >> 8;
                switch (choice) {
                    case 0:
                        menu->progress.steps = 4;
                        break;
                    case 1:
                        menu->progress.bytes.phase++;
                        break;
                    default:
                        menu->progress.steps = 4;
                        break;
                }
#else
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(2)) == 0)
                    menu->progress.bytes.phase++;
                else
                    menu->progress.steps = 4;
#endif
            }
            break;
        case 3:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_FORMATTING);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 4:
            if (g_memoryCardStatus != 0) {
                menu->flagData.flagsLow |= 8;
                menu->progress.bytes.phase++;
            }
            break;
        case 5:
            if (GetMessageBoxStatus(2) & 4)
                menu->progress.bytes.phase++;
            break;
        case 6:
            result = FormatMemoryCard(card);
            menu->flagData.flagsLow &= ~8;
            if (result == 0) {
                menu->flagData.flagBytes.cardStatusFrames = 8;
                menu->progress.bytes.phase = 10;
            } else {
                ResetMessageBox(2, 0);
                menu->progress.bytes.phase++;
            }
            break;
        case 7:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_FORMAT_DONE);
            if (result != -1)
                menu->progress.bytes.phase++;
            break;
        case 8:
            if (GetMessageBoxStatus(2) == 0) {
                menu->progress.steps = 4;
                menu->progress.bytes.phase = 1;
            }
            break;
        case 10:
            if (--menu->flagData.flagBytes.cardStatusFrames == -1) {
                ResetMessageBox(2, 0);
                menu->progress.bytes.phase++;
            }
            break;
        case 11:
            result = OpenMessageBox(2, g_systemMessages, MESSAGE_SYSTEM_FORMAT_FAILED);
            if (result == -1)
                break;
            menu->progress.bytes.phase++;
        case 12:
            if (GetMessageBoxStatus(2) == 0)
                menu->progress.steps = 4;
            break;
    }

    UpdateCardMenuStatus(menu, card);
}
