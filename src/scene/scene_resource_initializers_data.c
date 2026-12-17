#include "pulse_glow_work.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F62E4 in DAT/ST1CT.BIN */
void *g_lensFlareData = 0;

/* 0x800F62EC in DAT/ST1CT.BIN */
PulseGlowWork *g_growingPulseGlowData = 0;

/* 0x800F62F0 in DAT/ST1CT.BIN */
PulseGlowWork *g_sparkingGlowData = 0;

/* 0x800F62F8 in DAT/ST1CT.BIN */
void *g_screenOverlayData = 0;

/* 0x800F62FC in DAT/ST1CT.BIN */
void *g_animatedQuadData = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_scene_resource_initializers_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_animatedQuadData, sizeof(g_animatedQuadData)},
    {"DAT/ST1CT.BIN", (void *)&g_growingPulseGlowData, sizeof(g_growingPulseGlowData)},
    {"DAT/ST1CT.BIN", (void *)&g_lensFlareData, sizeof(g_lensFlareData)},
    {"DAT/ST1CT.BIN", (void *)&g_screenOverlayData, sizeof(g_screenOverlayData)},
    {"DAT/ST1CT.BIN", (void *)&g_sparkingGlowData, sizeof(g_sparkingGlowData)},
    {"DAT/ST54T.BIN", (void *)&g_animatedQuadData, sizeof(g_animatedQuadData)},
    {"DAT/ST54T.BIN", (void *)&g_growingPulseGlowData, sizeof(g_growingPulseGlowData)},
    {"DAT/ST54T.BIN", (void *)&g_lensFlareData, sizeof(g_lensFlareData)},
    {"DAT/ST54T.BIN", (void *)&g_screenOverlayData, sizeof(g_screenOverlayData)},
    {"DAT/ST54T.BIN", (void *)&g_sparkingGlowData, sizeof(g_sparkingGlowData)},
    {0},
};
