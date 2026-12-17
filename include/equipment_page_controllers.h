#ifndef MML2_EQUIPMENT_PAGE_CONTROLLERS_H
#define MML2_EQUIPMENT_PAGE_CONTROLLERS_H

#include "menus.h"

extern void (*g_equipmentPageSteps[6])(SubScreenMenu *menu);
extern void (*g_changeBusterPartSteps[6])(SubScreenMenu *menu);
extern void (*g_busterPartsSortSteps[8])(SubScreenMenu *menu);
extern void (*g_busterPartsSteps[])(SubScreenMenu *menu);

void ChangeSpecialWeaponStatus(SubScreenMenu *menu);
void ChangeBodyParts(SubScreenMenu *menu);
void CalculateBusterRatings(const void *unused, uint8_t *parts);

#endif
