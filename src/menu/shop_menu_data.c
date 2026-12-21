#include "state_tables.h"

/* 0x800F1850 in DAT/ST0AT.BIN */
short g_shopItemList[128] = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_shop_menu_data[] = {
    {"DAT/ST0AT.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1A01T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1AT.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1B01T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1BT.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST2502T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST25T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST2901T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST29T.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST3BT.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST3FT.BIN", &g_shopItemList, sizeof(g_shopItemList)},
    {0},
};
