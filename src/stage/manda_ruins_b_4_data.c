#include "stage_spawner_data.h"
#include "state_tables.h"

/* 0x801053C8 */
FrongelPairSpawn g_mandaRuinsBFrongelPairs[2] = {
    { -2688, -192, -1024, 0, 128, 0, 13, 0x00, 1, 2 },
    { -640, -192, 3712, 0, 0, -128, 15, 0x00, 3, 4 },
};

/* 0x801053E8 */
FrongelPairSpawn g_mandaRuinsBFrongelPairsLater[3] = {
    { -2688, -192, -1024, 0, 128, 0, 13, 0x00, 1, 2 },
    { -640, -192, 3712, 0, 0, -128, 15, 0x10, 3, 4 },
    { 2688, -192, 3328, 2048, 0, -128, 4, 0x10, 5, 6 },
};
