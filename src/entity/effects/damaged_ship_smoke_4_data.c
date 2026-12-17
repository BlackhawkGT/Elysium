#include "colors.h"
#include "damaged_ship_smoke_work.h"
#include "state_tables.h"

/* 0x80104F8C in DAT/ST15T.BIN */
DamagedShipSmokeFrame g_damagedShipSmokeFrames[8] = {
    { 0x2F, 0x7CD2, 128, 64, 31, 56, 0x404040 },     { 0xE, 0x7C91, 48, 0, 47, 68, 0x404040 },
    { 0x4E, 0x7C91, 96, 0, 47, 72, COLOR_NEUTRAL },  { 0x4E, 0x7C91, 144, 0, 47, 76, COLOR_NEUTRAL },
    { 0x4E, 0x7C91, 0, 48, 47, 80, COLOR_NEUTRAL },  { 0x4E, 0x7C91, 48, 48, 47, 84, COLOR_NEUTRAL },
    { 0x4E, 0x7C91, 96, 48, 47, 88, COLOR_NEUTRAL }, { 0x4E, 0x7C91, 144, 48, 47, 92, COLOR_NEUTRAL },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_damaged_ship_smoke_4_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST16T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST1703T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST1704T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST1706T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST17T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST1802T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST1804T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST18T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST3BT.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST5301T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST5302T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {"DAT/ST53T.BIN", (void *)&g_damagedShipSmokeFrames, sizeof(g_damagedShipSmokeFrames)},
    {0},
};
