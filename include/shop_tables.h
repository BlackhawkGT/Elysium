#ifndef MML2_SHOP_TABLES_H
#define MML2_SHOP_TABLES_H

#include "scalar_types.h"

/* Message numbers in g_shopDialogueMessages, one record per shop. */
typedef struct ShopMessages {
    uint8_t greeting;
    uint8_t menu;
    uint8_t menuRepeat;
    uint8_t confirm;
    uint8_t thanks;
    uint8_t refillMenu;
    uint8_t canteenRefillPrice;
    uint8_t medicineRefillPrice;
    uint8_t refillThanks;
    uint8_t alreadyFull;
    uint8_t notOwned;
    uint8_t notEnoughZenny;
    uint8_t farewell;
    uint8_t refillNotEnoughZenny;
    uint8_t upgradeConfirm;
    uint8_t _0F;
} ShopMessages;

typedef struct ShopItemRange {
    uint16_t base, count;
} ShopItemRange;
extern short g_shopSellExclusions[];
extern ShopItemRange g_shopItemListLayout[2];
extern short g_shopExcludedItems[];
extern short g_shopItemList[];

extern uint32_t g_shopItemIconTextures[];

/* Prices by item number from 0x380; a negative price is in units of 500 zenny. */
extern int16_t g_shopPrices[256];
extern int16_t g_lifeGaugeUpgradePrices[6];
extern int16_t g_canteenUpgradePrices[16];
extern int16_t g_medicineUpgradePrices[16];

#endif
