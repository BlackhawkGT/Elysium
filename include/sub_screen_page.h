#ifndef MML2_SUB_SCREEN_PAGE_H
#define MML2_SUB_SCREEN_PAGE_H

#include "menus.h"

extern uint8_t g_subScreenPages[];

void LoadPageData(SubScreenMenu *menu, signed char page);
unsigned int WaitForPageData(SubScreenMenu *menu);
void RedrawLastFrame();

#endif
