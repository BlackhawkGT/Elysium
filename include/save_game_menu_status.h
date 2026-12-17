#ifndef MML2_SAVE_GAME_MENU_STATUS_H
#define MML2_SAVE_GAME_MENU_STATUS_H

#include "main_memory_card.h"
#include "card_menu_state.h"

typedef CardMenuState SaveGameMenu;

int ApplySaveGameMenuCardStatus(SaveGameMenu *menu, MainMemoryCardState *card);

#endif
