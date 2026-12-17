#ifndef MML2_DEMO_MENU_H
#define MML2_DEMO_MENU_H

#include "scalar_types.h"
#include "state_tables.h"

extern ActorFunc **g_savedActorTypes;
extern uint8_t g_menuSavedDrawClearBackground;
void ResetBackgroundScreenState(void);
int RunBackgroundScreen(void);

#endif
