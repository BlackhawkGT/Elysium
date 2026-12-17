#include "equipment_page_controllers.h"
#include "game_globals.h"
#include "menu_data.h"

void RunBusterPartsMenu(SubScreenMenu *menu);
void ChangeEquippedBusterParts(SubScreenMenu *subScreen);
void ChangeBusterPartsSortOrder(SubScreenMenu *subScreen);
void SelectOriginalBusterPart(SubScreenMenu *menu);
void SelectNewBusterPart(SubScreenMenu *menu);

/* 0x801E2848 */
void (*g_busterPartsSteps[])(SubScreenMenu *menu) = {
    RunBusterPartsMenu, RunBusterPartsMenu, RunBusterPartsMenu, ChangeEquippedBusterParts, ChangeBusterPartsSortOrder,
};

/* 0x801E2860 */
void (*g_changeBusterPartSteps[6])(SubScreenMenu *menu) = {
    SelectOriginalBusterPart, SelectOriginalBusterPart, SelectOriginalBusterPart,
    SelectNewBusterPart,      SelectNewBusterPart,      SelectNewBusterPart,
};

/* 0x801E2994 */
SpecialWeaponModelSpot g_specialWeaponModelSpots[18] = {
    { 0, 0, 0, 0 },    { 0, 0, 0, 0 },    { 0, 0, 0, 0 },   { 0, 0, -264, 0 }, { 2, 12, 288, 0 },  { 0, 8, 200, 0 },
    { 0, 0, 336, 0 },  { 0, -8, 192, 0 }, { 0, 0, -64, 0 }, { 0, 10, 64, 0 },  { 0, -4, 0, 0 },    { 0, 0, -192, 0 },
    { 0, 0, -128, 0 }, { 0, 0, 0, 0 },    { 0, 0, 64, 0 },  { 0, 8, 0, 0 },    { 0, 10, -128, 0 }, { 0, 8, 64, 0 },
};
