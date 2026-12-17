#include "card_menu_status.h"
#include "main_memory_card_io.h"
#include "main_memory_card_operation.h"

int ApplySaveGameMenuCardStatus(CardMenuState *menu, MainMemoryCardState *card);
int CheckLoadGameCardStatus(CardMenuState *menu, MainMemoryCardState *card);


/* 0x800E973C */
int UpdateCardMenuStatus(CardMenuState *menu, MainMemoryCardState *card)
{
    if (!(menu->flagData.flagsLow & 1)) {
        return 0;
    }
    if (!(menu->flagData.flagsLow & 0xE)) {
        if (!CheckMemoryCard(card)) {
            return 0;
        }
        if (g_memoryCardStatus == 4) {
            if (menu->cardRetry) {
                card->checkState = 0;
                menu->cardRetry--;
                return -3;
            }
        }
        card->checkState = 0;
        menu->cardRetry = 4;
    } else if (!g_memoryCardStatus) {
        return 0;
    }
    return ApplySaveGameMenuCardStatus(menu, card);
}

int UpdateCardMenuStatus_Demo(CardMenuState *menu, MainMemoryCardState *card)
{
    if (!(menu->flagData.flagsLow & 1)) {
        return 0;
    }
    if (!(menu->flagData.flagsLow & 0xE)) {
        if (!CheckMemoryCard(card)) {
            return 0;
        }
        if (g_memoryCardStatus == 4) {
            if (menu->cardRetry) {
                card->checkState = 0;
                menu->cardRetry--;
                return -3;
            }
        }
        card->checkState = 0;
        menu->cardRetry = 4;
    } else if (!g_memoryCardStatus) {
        return 0;
    }
    return CheckLoadGameCardStatus(menu, card);
}
