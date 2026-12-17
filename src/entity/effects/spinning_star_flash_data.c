#include "scalar_types.h"
#include "spinning_star_flash_work.h"
#include "state_tables.h"

/* 0x800F62F4 in DAT/ST1CT.BIN */
StarFlashData *g_starFlashData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_spinning_star_flash_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_starFlashData, sizeof(g_starFlashData)},
    {"DAT/ST54T.BIN", (void *)&g_starFlashData, sizeof(g_starFlashData)},
    {0},
};
