#include "state_tables.h"
#include "sub_screen_menu_state.h"
#include "sub_screen_page_data.h"

void UpdateWeaponDevelopmentPreview(Actor *self);
void ShowMapPage(SubScreenMenu *menu);
void ShowItemPage(SubScreenMenu *subScreen);
void ShowEquipmentPage(SubScreenMenu *subScreen);
void ShowOptionsPage(SubScreenMenu *menu);

/* 0x8006C210 */
/* The update functions of actor type 0x65, by subtype, while the pause screen runs. */
ActorFunc g_subScreenWeaponDevelopmentPreviewSubtypes[1] = { UpdateWeaponDevelopmentPreview };

/* 0x8006C214 */
/* The actor types while the pause screen runs; OpenSubScreen puts this table in g_actorTypes. Only type 0x65, the menu
   actor, is set. */
/* clang-format off */
ActorFunc *g_subScreenActorTypes[102] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, g_subScreenWeaponDevelopmentPreviewSubtypes
};
/* clang-format on */

/* 0x8006C3AC */
/* The pages from ShowMapPage on are in COMMON/SUBSCN.BIN. */
SubScreenState g_subScreenStates[] = {
    StartSubScreen, RunSubScreenMenu, CloseSubScreen, ShowMapPage, ShowItemPage, ShowEquipmentPage, ShowOptionsPage,
};

/* 0x800692E0 */
const SubScreenPageData g_subScreenPageData[6] = {
    { 0x475C400, 0x1640001 }, { 0, 20480 }, { 10, 20480 }, { 20, 59392 }, { 49, 73728 }, { 85, 57344 },
};
