#include "scalar_types.h"
#include "state_tables.h"

/* 0x801033E2 */
int16_t g_glydesBaseItemX = 0;

/* 0x801033E4 */
int16_t g_glydesBaseItemZ = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_glydes_base_a_2_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseItemX, sizeof(g_glydesBaseItemX)},
    {"DAT/ST3001T.BIN", (void *)&g_glydesBaseItemZ, sizeof(g_glydesBaseItemZ)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseItemX, sizeof(g_glydesBaseItemX)},
    {"DAT/ST30T.BIN", (void *)&g_glydesBaseItemZ, sizeof(g_glydesBaseItemZ)},
    {0},
};
