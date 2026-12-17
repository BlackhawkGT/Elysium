#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107558 */
int16_t g_glydesAirshipNinoRoofImpactSpots[4] = {
    116,
    -16,
    -720,
    0,
};

/* 0x80107560 */
int16_t g_glydesAirshipNinoRoofSecondImpactSpot[4] = {
    -24,
    -64,
    -480,
    0,
};

/* 0x80107568 */
int16_t g_glydesAirshipNinoRoofThirdImpactSpot[4] = {
    132,
    -224,
    -84,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glydes_airship_2_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofImpactSpots, sizeof(g_glydesAirshipNinoRoofImpactSpots)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofSecondImpactSpot, sizeof(g_glydesAirshipNinoRoofSecondImpactSpot)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofThirdImpactSpot, sizeof(g_glydesAirshipNinoRoofThirdImpactSpot)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofImpactSpots, sizeof(g_glydesAirshipNinoRoofImpactSpots)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofSecondImpactSpot, sizeof(g_glydesAirshipNinoRoofSecondImpactSpot)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofThirdImpactSpot, sizeof(g_glydesAirshipNinoRoofThirdImpactSpot)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofImpactSpots, sizeof(g_glydesAirshipNinoRoofImpactSpots)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofSecondImpactSpot, sizeof(g_glydesAirshipNinoRoofSecondImpactSpot)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofThirdImpactSpot, sizeof(g_glydesAirshipNinoRoofThirdImpactSpot)},
    {0},
};
