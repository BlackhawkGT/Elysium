#ifndef MML2_FLUTTER_WEAPON_STATS_H
#define MML2_FLUTTER_WEAPON_STATS_H

#include "entity.h"
#include "menus.h"
#include "message_frame_data.h"

extern MessageBorderColors g_bevelBoxBorderColors;
/* The map inset puts the model at { 0, 0, 664 }. */
extern PaddedShortVector g_weaponPreviewInsetPoint;

void WeaponDevelopmentMenu_ShowWeaponModel(WeaponDevelopmentMenu *menu, uint8_t weapon);
void DrawWeaponPreviewInset(uint8_t *preview, int x, int y, int z);
void DrawBevelBox(int x, int y, int w, int h, int z);

#endif
