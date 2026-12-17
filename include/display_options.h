#ifndef MML2_DISPLAY_OPTIONS_H
#define MML2_DISPLAY_OPTIONS_H

#include "menus.h"

/* The screen position page of the options menu, with the position being chosen and the one to restore on cancel. */
extern signed char g_chosenScreenX;
extern signed char g_chosenScreenY;
extern uint8_t g_savedScreenX;
extern uint8_t g_savedScreenY;
extern uint8_t g_displayPositionMenuMessages[];
extern uint8_t g_displayPositionHelpMessages[];

void SetDisplayOptions(SubScreenMenu *menu);

#endif
