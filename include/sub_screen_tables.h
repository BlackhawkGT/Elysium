#ifndef MML2_SUB_SCREEN_TABLES_H
#define MML2_SUB_SCREEN_TABLES_H

#include "menu_data.h"
#include "menus.h"

#define MENU_NODE_CHILDREN 0x01
#define MENU_NODE_RANGE 0x02 /* without MENU_NODE_CHILDREN the cursor stops at the ends instead of wrapping */

extern MenuChoice g_specialWeaponStatusChoices[3];
extern MenuChoice g_bodyPartsChoices[4];
extern void (*g_specialWeaponStatusSteps[5])(SubScreenMenu *menu);
extern void (*g_bodyPartsSteps[6])(SubScreenMenu *menu);

void RunSpecialWeaponStatusMenu(SubScreenMenu *menu);
void SwitchHandAndSpecialWeapon(SubScreenMenu *menu);
void ViewSpecialWeaponStatus(SubScreenMenu *menu);

#endif
