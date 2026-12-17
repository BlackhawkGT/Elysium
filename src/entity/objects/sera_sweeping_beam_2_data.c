#include "sera_beam_colors.h"
#include "state_tables.h"

/* 0x800FD878 */
uint32_t g_seraSweepingBeamHeadColors[2] = { 0xffffff, 0xff0000 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_sera_sweeping_beam_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_seraSweepingBeamHeadColors, sizeof(g_seraSweepingBeamHeadColors)},
    {"DAT/ST0E02T.BIN", (void *)&g_seraSweepingBeamHeadColors, sizeof(g_seraSweepingBeamHeadColors)},
    {"DAT/ST0ET.BIN", (void *)&g_seraSweepingBeamHeadColors, sizeof(g_seraSweepingBeamHeadColors)},
    {0},
};
