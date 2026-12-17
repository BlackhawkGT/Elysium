#include "save_game_menu_status.h"
#include "main_memory_card_io.h"

/* 0x800E9800 */
int ApplySaveGameMenuCardStatus(SaveGameMenu *menu, MainMemoryCardState *card)
{
    int result;

    if (g_memoryCardStatus == 0)
        return 0;

    switch (g_memoryCardStatus & 0x7FFFFFFF) {
        case 0x10:
            if (menu->progress.bytes.step != 3)
                menu->progress.steps = 3;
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
                if (menu->cardStatus == g_memoryCardStatus)
                    menu->flagData.flagBytes.cardStatusFrames++;
                else
                    menu->flagData.flagBytes.cardStatusFrames = 0;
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
