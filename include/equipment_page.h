#ifndef MML2_EQUIPMENT_PAGE_H
#define MML2_EQUIPMENT_PAGE_H

#include "scalar_types.h"
#include "menu_data.h"

typedef struct TabSprite {
    uint32_t xy;
    uint32_t uv;
    uint32_t wh;
} TabSprite;

extern TabSprite g_subScreenTabs[5];
extern signed char g_weaponAimChoiceValues[];
extern MenuChoice g_mainWeaponAimChoices[];
extern MenuChoice g_specialWeaponAimChoices[];

void DrawMenuLayout(void);
void DrawAreaLocationName(uint32_t textPosition, uint8_t stage, uint8_t area);

#endif
