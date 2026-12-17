#ifndef MML2_LOAD_GAME_MENU_H
#define MML2_LOAD_GAME_MENU_H
#include "menus.h"
#include "main_memory_card.h"
#define LOAD_GAME_MENU_LOADED 0x40
extern uint32_t g_loadGameMessages[];
long BeginSaveFileRead(MainMemoryCardState *state, int slot, void *buffer, long size);
int PollLoadGameCard(LoadGameMenu *menu, MainMemoryCardState *card);
int CheckLoadGameCardStatus(LoadGameMenu *menu, MainMemoryCardState *card);
#endif
