#include "scalar_types.h"
#include "state_tables.h"
#include "traveling_pulse_glow.h"

/* 0x800F62E8 in DAT/ST1CT.BIN */
TravelingPulseGlowData *g_travelingPulseGlowData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_flares_and_glows_3_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_travelingPulseGlowData, sizeof(g_travelingPulseGlowData)},
    {"DAT/ST54T.BIN", (void *)&g_travelingPulseGlowData, sizeof(g_travelingPulseGlowData)},
    {0},
};
