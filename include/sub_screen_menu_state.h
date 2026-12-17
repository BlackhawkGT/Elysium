#ifndef MML2_SUB_SCREEN_MENU_STATE_H
#define MML2_SUB_SCREEN_MENU_STATE_H

#include "menus.h"

extern SubScreenMenu g_subScreen;

void StartSubScreen(SubScreenMenu *subScreen);
void DrawSubScreenMenu(SubScreenMenu *menu);
void RunSubScreenMenu(SubScreenMenu *menu);
void CloseSubScreen(SubScreenMenu *subScreen);

typedef void (*SubScreenState)(SubScreenMenu *menu);
extern SubScreenState g_subScreenStates[];
void AnimateMenuBoxesInTurn(SubScreenMenu *menu);

#endif
