#ifndef MML2_TOWNSPERSON_SAVE_MENU_H
#define MML2_TOWNSPERSON_SAVE_MENU_H

#include "entity.h"
#include "townsperson.h"

#define TOWNSPERSON_TALKING 0x01

extern uint32_t g_townspersonCueMessages[];
void RunTownspersonSaveMenu(Actor *self, TownspersonTalkerData *data);
void RunTownspersonSaveMenu_FlutterA(Actor *self, TownspersonTalkerData *data);

#endif
