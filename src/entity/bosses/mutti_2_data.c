#include "scalar_types.h"
#include "state_tables.h"

/* 0x801077BC */
uint16_t g_muttiDamagedShipSmokePoints[2][4] = {
    { 512, 2048, 65488, 0 },
    { 512, 256, 65488, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_mutti_2_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_muttiDamagedShipSmokePoints, sizeof(g_muttiDamagedShipSmokePoints)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiDamagedShipSmokePoints, sizeof(g_muttiDamagedShipSmokePoints)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiDamagedShipSmokePoints, sizeof(g_muttiDamagedShipSmokePoints)},
    {"DAT/ST17T.BIN", (void *)&g_muttiDamagedShipSmokePoints, sizeof(g_muttiDamagedShipSmokePoints)},
    {0},
};
