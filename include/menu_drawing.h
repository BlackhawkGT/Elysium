#ifndef MML2_MENU_DRAWING_H
#define MML2_MENU_DRAWING_H

#include "auto_nav_functions.h"
#include "controller.h"
#include "map_screen.h"
#include "menus.h"
#include "menu_data.h"
#include "player_animation_weapon_tables.h"

typedef struct RatingBarLabelSprite {
    short x;
    short y;
    uint32_t uv;
    uint32_t wh;
} RatingBarLabelSprite;

typedef struct IconPlacement {
    uint8_t u;
    uint8_t v;
    short w;
} IconPlacement;

extern RatingBarLabelSprite g_ratingBarLabelSprites[9];
extern IconPlacement g_currentEquipmentIconSpots[];
extern IconPlacement g_currentEquipmentTitleSprites[];
extern IconPlacement g_currentEquipmentTitleSpritesJapanese[];
extern uint32_t g_itemIconTextures[14];
extern MenuChoice g_controllerButtonChoices[];
extern MenuChoice g_digitalControllerButtonChoices[];
extern MenuChoice g_pointOfViewChoices[];
extern MenuChoice g_vibrationChoices[];
extern MenuChoice g_rubyTextChoices[];
extern MenuChoice g_soundOutputChoices[];
extern MenuChoice g_lockOnChoices[];
extern MenuChoice g_soundVolumeChoices[];

#define EQUIPMENT_TITLE_PALETTE_BITS 0x7f1100

void DrawAutoNavDestinationName(uint32_t textPosition, uint8_t stage, uint8_t area);
void DrawScrollBar(SubScreenMenu *menu, short x, short y);
void ShowSpecialWeaponModel(SubScreenMenu *menu, uint8_t weapon);

#endif
