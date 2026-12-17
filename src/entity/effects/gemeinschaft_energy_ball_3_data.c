#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FDAA4 */
uint16_t g_gemeinschaftEnergyBallRingAngles[16] = {
    0, 512, 1024, 1536, 2048, 2560, 3072, 3584, 256, 768, 1280, 1792, 2304, 2816, 3328, 3840,
};

/* 0x800FDAC4 */
uint16_t g_gemeinschaftEnergyBallRingShifts[64] = {
    3, 4, 5, 6, 3, 4, 5, 6, 3, 4, 5, 6, 3, 4, 5, 6, 4, 5, 6, 7,  4, 5, 6, 7,  4, 5, 6, 7,  4, 5, 6, 7,
    6, 7, 8, 9, 6, 7, 8, 9, 6, 7, 8, 9, 6, 7, 8, 9, 7, 8, 9, 10, 7, 8, 9, 10, 7, 8, 9, 10, 7, 8, 9, 10,
};

/* 0x800FDB44 */
uint16_t g_gemeinschaftEnergyBallRingHeights[16] = {
    0, -2, -5, -7, -1, -6, -1, -1, -3, -4, -1, -4, -3, -5, -9, -2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_gemeinschaft_energy_ball_3_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftEnergyBallRingAngles, sizeof(g_gemeinschaftEnergyBallRingAngles)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftEnergyBallRingHeights, sizeof(g_gemeinschaftEnergyBallRingHeights)},
    {"DAT/ST0E01T.BIN", (void *)&g_gemeinschaftEnergyBallRingShifts, sizeof(g_gemeinschaftEnergyBallRingShifts)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftEnergyBallRingAngles, sizeof(g_gemeinschaftEnergyBallRingAngles)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftEnergyBallRingHeights, sizeof(g_gemeinschaftEnergyBallRingHeights)},
    {"DAT/ST0E02T.BIN", (void *)&g_gemeinschaftEnergyBallRingShifts, sizeof(g_gemeinschaftEnergyBallRingShifts)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftEnergyBallRingAngles, sizeof(g_gemeinschaftEnergyBallRingAngles)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftEnergyBallRingHeights, sizeof(g_gemeinschaftEnergyBallRingHeights)},
    {"DAT/ST0ET.BIN", (void *)&g_gemeinschaftEnergyBallRingShifts, sizeof(g_gemeinschaftEnergyBallRingShifts)},
    {0},
};
