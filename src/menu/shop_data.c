#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "message_script_encoding.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "shop_menu.h"
#include "shop_price_text.h"
#include "shop_tables.h"
#include "state_tables.h"

void ShopMenu_Sell(struct EventScene *unused, ShopMenu *shopMenu);

/* clang-format off */
/* JP 0x800EFA2C; US 0x800EFD38 in DAT/ST1AT.BIN. Items put on sale at story progress 0 (ended by 0xFF and padded with
   zeros to a whole word). */
uint8_t g_shopStockAtProgress0[12] = {
    ITEM_POWER_RAISER,  ITEM_TURBO_CHARGER, ITEM_RANGE_BOOSTER, ITEM_NORMAL_ARMOR,  ITEM_ENERGY_CANTEEN, ITEM_MEDICINE_BOTTLE,
    ITEM_BIONIC_PARTS,  ITEM_EXTRA_PACK,    ITEM_MEDICINE_PACK, ITEM_ROLLERBOARD,   ITEM_LIGHT_CHIP,     0xFF /* end */
};

/* JP 0x800EFA38; US 0x800EFD44 in DAT/ST1AT.BIN. Items put on sale at story progress 2. */
uint8_t g_shopStockAtProgress2[8] = {
    ITEM_BLASTER_UNIT, ITEM_BUSTER_UNIT, ITEM_AUTOFIRE_UNIT, ITEM_PADDED_ARMOR, ITEM_LONG_BARREL, ITEM_BOTTLE_ROCKET,
    0xFF /* end */,    0
};

/* JP 0x800EFA40; US 0x800EFD4C in DAT/ST1AT.BIN. Items put on sale at story progress 5. */
uint8_t g_shopStockAtProgress5[8] = {
    ITEM_PADDED_ARMOR_OMEGA, ITEM_HYPER_CARTRIDGE, ITEM_LIGHT_BARRIER, ITEM_AQUA_CHIP, ITEM_RESISTOR_CHIP,
    0xFF /* end */,          0,                    0
};

/* JP 0x800EFA48; US 0x800EFD54 in DAT/ST1AT.BIN. Items put on sale at story progress 10. */
uint8_t g_shopStockAtProgress10[4] = { ITEM_JOINT_PLUG, 0xFF /* end */, 0, 0 };

/* JP 0x800EFA4C; US 0x800EFD58 in DAT/ST1AT.BIN. Items put on sale at story progress 11. */
uint8_t g_shopStockAtProgress11[8] = {
    ITEM_POWER_RAISER_ALPHA, ITEM_TURBO_CHARGER_ALPHA, ITEM_RAPID_FIRE_ALPHA, ITEM_PADDED_HELMET, ITEM_LINK_ARMOR,
    ITEM_FLAME_BARRIER,      ITEM_SUPERBALL,           0xFF /* end */
};

/* JP 0x800EFA54; US 0x800EFD60 in DAT/ST1AT.BIN. Items put on sale at story progress 14. */
uint8_t g_shopStockAtProgress14[8] = {
    ITEM_BLASTER_UNIT_OMEGA, ITEM_BUSTER_UNIT_OMEGA, ITEM_POWER_BLASTER_OMEGA, ITEM_LINK_ARMOR_OMEGA,
    0xFF /* end */,          0,                      0,                        0
};

/* JP 0x800EFA5C; US 0x800EFD68 in DAT/ST1AT.BIN. Items put on sale at story progress 17. */
uint8_t g_shopStockAtProgress17[8] = {
    ITEM_POWER_RAISER_OMEGA, ITEM_RANGE_BOOSTER_OMEGA, ITEM_RAPID_FIRE_OMEGA, ITEM_UPGRADE_PACK_OMEGA, ITEM_KEVLAR_ARMOR,
    0xFF /* end */,          0,                        0
};

/* JP 0x800EFA64; US 0x800EFD70 in DAT/ST1AT.BIN. Items put on sale at story progress 18. */
uint8_t g_shopStockAtProgress18[4] = { ITEM_KEVLAR_ARMOR_OMEGA, 0xFF /* end */, 0, 0 };
/* clang-format on */

/* JP 0x800EFA68; US 0x800EFD74 in DAT/ST1AT.BIN. 0 where nothing new goes on sale. */
uint8_t *g_shopStockByProgress[19] = {
    g_shopStockAtProgress0,  /* 0 */
    0,                       /* 1 */
    g_shopStockAtProgress2,  /* 2 */
    0,                       /* 3 */
    0,                       /* 4 */
    g_shopStockAtProgress5,  /* 5 */
    0,                       /* 6 */
    0,                       /* 7 */
    0,                       /* 8 */
    0,                       /* 9 */
    g_shopStockAtProgress10, /* 10 */
    g_shopStockAtProgress11, /* 11 */
    0,                       /* 12 */
    0,                       /* 13 */
    g_shopStockAtProgress14, /* 14 */
    0,                       /* 15 */
    0,                       /* 16 */
    g_shopStockAtProgress17, /* 17 */
    g_shopStockAtProgress18, /* 18 */
};

/* JP 0x800EFAB4; US 0x800EFDC0 in DAT/ST1AT.BIN. Items also put on sale at story progress 0. */
uint8_t g_shopExtraStockAtProgress0[4] = { ITEM_TOILET_CLEANER, 0xFF /* end */, 0, 0 };

/* JP 0x800EFAB8; US 0x800EFDC4 in DAT/ST1AT.BIN. Items also put on sale at story progress 4. */
uint8_t g_shopExtraStockAtProgress4[4] = { ITEM_STUFFED_DOLL, ITEM_MODEL_SHIP, 0xFF /* end */, 0 };

/* JP 0x800EFABC; US 0x800EFDC8 in DAT/ST1AT.BIN. Items also put on sale at story progress 6. */
uint8_t g_shopExtraStockAtProgress6[4] = { ITEM_CUSHION, 0xFF /* end */, 0, 0 };

/* JP 0x800EFAC0; US 0x800EFDCC in DAT/ST1AT.BIN. Items also put on sale at story progress 12. */
uint8_t g_shopExtraStockAtProgress12[4] = { ITEM_WALLPAPER, ITEM_PAINTING, ITEM_GAME_CARTRIDGE, 0xFF /* end */ };

/* JP 0x800EFAC4; US 0x800EFDD0 in DAT/ST1AT.BIN. 0 where nothing new goes on sale. */
uint8_t *g_shopExtraStockByProgress[19] = {
    g_shopExtraStockAtProgress0,  /* 0 */
    0,                            /* 1 */
    0,                            /* 2 */
    0,                            /* 3 */
    g_shopExtraStockAtProgress4,  /* 4 */
    0,                            /* 5 */
    g_shopExtraStockAtProgress6,  /* 6 */
    0,                            /* 7 */
    0,                            /* 8 */
    0,                            /* 9 */
    0,                            /* 10 */
    0,                            /* 11 */
    g_shopExtraStockAtProgress12, /* 12 */
    0,                            /* 13 */
    0,                            /* 14 */
    0,                            /* 15 */
    0,                            /* 16 */
    0,                            /* 17 */
    0,                            /* 18 */
};

/* JP 0x800EFB1C; US 0x800EFE28 in DAT/ST1AT.BIN */
ShopMenuStateHandler g_shopMenuStates[4] = {
    ShopMenu_Greet,
    ShopMenu_Buy,
    ShopMenu_Sell,
    ShopMenu_RechargeCanteen,
};

/* 0x8007126C */
int16_t g_shopPrices[256] = {
    0,     0,    0,     0,     0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    0,     0,    0,     0,     0,    1600, 16000, -1600, 800,   8000,  -800,  1200,  12000, -1200, 1000,  10000,
    -1000, 3000, 4000,  8000,  2500, 2500, 10000, 10000, 25000, 8500,  8500,  4000,  4000,  2000,  -70,   -104,
    -70,   5000, -64,   100,   0,    0,    0,     0,     0,     5000,  10000, 0,     0,     3500,  15000, 25000,
    -80,   -120, -160,  -200,  0,    0,    0,     0,     0,     5000,  5000,  5000,  5000,  5000,  0,     0,
    0,     0,    0,     0,     0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    0,     0,    0,     0,     0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    0,     0,    0,     0,     0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    600,   6400, 2000,  -300,  -100, 0,    0,     0,     -200,  3000,  500,   10000, -400,  20000, 30000, 0,
    0,     0,    0,     0,     500,  1200, 1000,  100,   5500,  4000,  800,   1000,  1000,  0,     0,     500,
    0,     4500, 0,     0,     5000, 0,    3200,  0,     0,     10000, 6500,  -100,  0,     0,     9500,  0,
    0,     1000, 10000, 4500,  0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     5000,  20000,
    -200,  100,  20000, 20000, 500,  500,  500,   10000, -100,  1000,  800,   100,   50,    -240,  -400,  -800,
    0,     0,    0,     0,     0,    0,    0,     0,     0,     0,     1500,  5000,  1200,  30000, -90,   -120,
    -80,   0,    0,     0,     0,    0,    0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    0,     0,    0,     0,     0,    0,    0,     0,     500,   400,   2000,  0,     0,     0,     0,     0,
};

/* 0x8007146C */
int16_t g_lifeGaugeUpgradePrices[6] = {
    1000, 5000, 10000, 30000, -100, -100,
};

/* 0x80071478 */
int16_t g_canteenUpgradePrices[16] = {
    400, 800, 1200, 1800, 2400, 3000, 4000, 5000, 6000, 7500, 10000, 12500, 15000, 17500, 20000, 20000,
};

/* 0x80071498 */
int16_t g_medicineUpgradePrices[16] = {
    1500, 3000, 4500, 6000, 7500, 9000, 10500, 12000, 13500, 15000, 16500, 18000, 20000, 20000, 20000, 20000,
};

/* 0x800F152C in DAT/ST0AT.BIN */
uint32_t g_shopItemIconTextures[11] = {
    0x7F110080, 0x7F110090, 0x7F1100A0, 0x7F1100B0, 0x7F1100C0, 0x7F1100D0,
    0x7F1100E0, 0x7F9310C0, 0x7F1100F0, 0x7F5310B0, 0x7F111070,
};

/* 0x800F1558 in DAT/ST0AT.BIN */
/* One message script line per row: the line offset, seven price digits, glyph 0x49 and the end code. */
/* clang-format off */
ShopRowText g_shopPriceTexts[7] = {
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
    { { 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x49, MESSAGE_COMMAND, MSGCMD_FINISH_INSERTED_TEXT } },
};
/* clang-format on */

/* 0x800F16C4 in DAT/ST0AT.BIN */
signed char g_shopCursorSway[16] = {
    2, 2, 2, 1, 1, 0, -1, -1, -2, -2, -2, -1, -1, 0, 1, 1,
};

/* 0x800F16D4 in DAT/ST0AT.BIN */
uint32_t g_shopUpArrowPoints[3] = { GPU_XY(148, 60), GPU_XY(164, 60), GPU_XY(156, 52) };

/* 0x800F16E0 in DAT/ST0AT.BIN */
uint32_t g_shopDownArrowPoints[3] = { GPU_XY(148, 158), GPU_XY(164, 158), GPU_XY(156, 166) };

/* 0x800F16EC in DAT/ST0AT.BIN */
/* Items that can't be sold. */
short g_shopSellExclusions[6] = {
    ITEM_FLAG_BASE + ITEM_ENERGY_CANTEEN,
    ITEM_FLAG_BASE + ITEM_MEDICINE_BOTTLE,
    ITEM_FLAG_BASE + ITEM_REAVERBOT_CLAW,
    ITEM_FLAG_BASE + ITEM_REAVERBOT_EYE,
    -1,
    0,
};

/* 0x800F16F8 in DAT/ST0AT.BIN */
ShopItemRange g_shopItemListLayout[2] = {
    { ITEM_ENERGY_CANTEEN, 120 },
    { ITEM_FIRST_BUSTER_PART, 60 },
};

/* 0x800F1950 in DAT/ST0AT.BIN */
short g_shopExcludedItems[16] = { 0 };

/* 0x800F150C in DAT/ST0AT.BIN */
SceneWord g_shopSceneSetup[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800F1830 in DAT/ST0AT.BIN */
ShopMenu g_shopMenu = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_shop_data[] = {
    {"DAT/ST0AT.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST0AT.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST0AT.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST1A01T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST1A01T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1A01T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST1AT.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST1AT.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1AT.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST1B01T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST1B01T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1B01T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST1BT.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST1BT.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1BT.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST2502T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST2502T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST2502T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST25T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST25T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST25T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST2901T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST2901T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST2901T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST29T.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST29T.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST29T.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST3BT.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST3BT.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST3BT.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {"DAT/ST3FT.BIN", &g_shopExcludedItems, sizeof(g_shopExcludedItems)},
    {"DAT/ST3FT.BIN", &g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST3FT.BIN", &g_shopPriceTexts, sizeof(g_shopPriceTexts)},
    {0},
};
