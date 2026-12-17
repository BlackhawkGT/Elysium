#ifndef MML2_ITEMS_PAGE_H
#define MML2_ITEMS_PAGE_H

#include "menus.h"

#define MENU_BLANK_GLYPH 0x4c

typedef struct ItemMenuInfo {
    uint8_t icon;
    signed char useAction;
    signed char usable;
    uint8_t _03;
} ItemMenuInfo;

extern ItemMenuInfo g_keyItemMenuInfo[48];
extern ItemMenuInfo g_specialItemMenuInfo[128];
extern void (*g_itemPageSteps[5])(SubScreenMenu *menu);

int GetItemUseType(short item);
int IsItemUsable(short item);
void ShowItemPage(SubScreenMenu *subScreen);
void RunItemPageMenu(SubScreenMenu *menu);
void ShowItemList(SubScreenMenu *menu);
void FormatTwoDigits(char *text, uint8_t value);

int CommentOnItem(SubScreenMenu *menu);
uint32_t DrawItemIcon(uint32_t screenX, short screenY, short item, int dimmed);

#endif
