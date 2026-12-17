#include "scalar_types.h"
#include "scene_script.h"
#include "state_tables.h"
#include "shop_menu.h"

/* 0x800F150C in DAT/ST0AT.BIN */
SceneWord g_shopSceneSetup[2] = {
    SCENE_AT_FRAME(0),
    SCENE_END,
};

/* 0x800F1830 in DAT/ST0AT.BIN */
ShopMenu g_shopMenu = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_shop_2_data[] = {
    {"DAT/ST0AT.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST0AT.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST1A01T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1A01T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST1AT.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1AT.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST1B01T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1B01T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST1BT.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST1BT.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST2502T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST2502T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST25T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST25T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST2901T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST2901T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST29T.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST29T.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST3BT.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST3BT.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {"DAT/ST3FT.BIN", (void *)&g_shopMenu, sizeof(g_shopMenu)},
    {"DAT/ST3FT.BIN", (void *)&g_shopSceneSetup, sizeof(g_shopSceneSetup)},
    {0},
};
