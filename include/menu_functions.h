#ifndef MML2_MENU_FUNCTIONS_H
#define MML2_MENU_FUNCTIONS_H

#include "scalar_types.h"

void OpenSubScreen(void);
unsigned int UpdateSubScreen(void);

extern uint8_t g_originalBusterPartNextSteps[4];

struct ShopMenu;
struct SubScreenMenu;
int MoveShopMenuCursor(struct ShopMenu *shop);

void UpdateShopItemSoldOut(struct ShopMenu *shop, short item);

void StartOnOptionsPage(void);
void DrawVolumeBar(struct SubScreenMenu *menu, uint32_t screenX, short screenY);
void PulseHighlightColor(void);

#endif
