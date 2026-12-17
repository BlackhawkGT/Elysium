#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F3F80 in DAT/ST2BT.BIN */
int16_t g_itemPickupRanges[4] = { 64, 24, 128, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_item_pickup_data[] = {
    {"DAT/ST2BT.BIN", (void *)&g_itemPickupRanges, sizeof(g_itemPickupRanges)},
    {"DAT/ST3BT.BIN", (void *)&g_itemPickupRanges, sizeof(g_itemPickupRanges)},
    {0},
};
