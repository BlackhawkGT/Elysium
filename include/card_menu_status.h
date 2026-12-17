#ifndef MML2_CARD_MENU_STATUS_H
#define MML2_CARD_MENU_STATUS_H

#include "card_menu_state.h"
#include "main_memory_card.h"

int UpdateCardMenuStatus(CardMenuState *menu, MainMemoryCardState *card);
int UpdateCardMenuStatus_Demo(CardMenuState *menu, MainMemoryCardState *card);
/* Each menu points to its own status function. */
int ApplyCardMenuStatus(CardMenuState *menu, MainMemoryCardState *card);

#endif
