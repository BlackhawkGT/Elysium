#include "state_tables.h"

/* 0x800F1850 in DAT/ST0AT.BIN */
short g_shopItemList[128] = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_menu_shop_menu_data[] = {
    {"DAT/ST0AT.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1A01T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1AT.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1B01T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST1BT.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST2502T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST25T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST2901T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST29T.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST3BT.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {"DAT/ST3FT.BIN", (void *)&g_shopItemList, sizeof(g_shopItemList)},
    {0},
};
