#ifndef MML2_SHOP_MENU_H
#define MML2_SHOP_MENU_H
#include "scalar_types.h"
struct EventScene;
typedef struct ShopMenu {
    union {
        struct {
            uint8_t mode, page, step, subStep;
        } values;
        uint32_t steps;
    } progress;
    uint8_t cursorRow, topRow, itemCount, visibleRows;
    union {
        struct {
            signed char cursorSlide;
            signed char scrollSlide;
            uint8_t _0A, _0B;
        } values;
        int32_t slides;
    } slideData;
    uint16_t item;
    uint8_t shopIndex;
    signed char unusedChoice;
    int32_t price;
    uint8_t _14[12];
} ShopMenu;

typedef void (*ShopMenuPageHandler)(ShopMenu *shopMenu);
typedef void (*ShopMenuStateHandler)(struct EventScene *scene, ShopMenu *shop);

extern ShopMenuStateHandler g_shopMenuStates[4];
extern ShopMenuPageHandler g_shopMenuPages[3];

void RunShopMenuState(struct EventScene *scene);
void ShopMenu_Buy(struct EventScene *unused, ShopMenu *shopMenu);
void ShopMenu_Greet(struct EventScene *scene, ShopMenu *shop);
void ShopMenu_ShowIntro(ShopMenu *shop);
void ShopMenu_RechargeCanteen(struct EventScene *unused, ShopMenu *shop);
void UpdateShopMenu(ShopMenu *shop);
int GetShopPrice(short item, int applyReputation);
void BuildShopItemList(ShopMenu *shop, int mode);
void BuyShopItem(ShopMenu *shop, short item);
void DrawShopMenu(ShopMenu *shop, uint32_t listMode);
void DrawShopItemIcon(int screenX, short screenY, short item);

/* Cursor x offsets, one per two frames. */
extern signed char g_shopCursorSway[16];
/* Corner words of the scroll arrows. */
extern uint32_t g_shopUpArrowPoints[3];
extern uint32_t g_shopDownArrowPoints[3];

#define g_messageNumber (*(int32_t *)&g_messageBoxes[3].number)

#include "message_data.h"
#endif
