#include "drill_bon_bomb_tether.h"
#include "fading_flicker_burst.h"
#include "state_tables.h"
#include "flares_and_glows.h"

/* 0x800FCF40 in DAT/ST1D01T.BIN */
UnitFunc g_fadingFlickerBurstStates[] = {
    FadingFlickerBurst_Init,
    DrawFadingFlickerBurst,
    DespawnUnit,
};

/* 0x800F4948 in DAT/ST1CT.BIN */
ColorPair g_lensFlareColors[2][10] = {
    { { 0xF4202020, 0x22000000 },
      { 0xF4101010, 0x22000000 },
      { 0xF4202020, 0x22000000 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 } },
    { { 0xF4202020, 0x22000000 },
      { 0xF4101010, 0x22000000 },
      { 0xF4202020, 0x22000000 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 },
      { 0, 0 } },
};

/* 0x800F49E8 in DAT/ST1CT.BIN */
FlareLayoutEntry g_lensFlareLayouts[32] = {
    { 0, 0, { 0x180000 } },    { 256, 1, { 0x100000 } },  { 768, 0, { 0x180000 } },  { 1216, 2, { 0x1C0020 } },
    { 1536, 0, { 0x180000 } }, { 1936, 1, { 0x180000 } }, { 2240, 2, { 0x100000 } }, { 2304, 1, { 0x100000 } },
    { 2640, 0, { 0x180000 } }, { 3056, 1, { 0x100000 } }, { 3136, 0, { 0x180000 } }, { 3584, 1, { 0x100000 } },
    { 3824, 1, { 0x180000 } }, { 3840, 0, { 0x180000 } }, { 4416, 2, { 0x1C0018 } }, { 4608, 1, { 0x100000 } },
    { 0, 0, { 0x180000 } },    { 256, 1, { 0x100000 } },  { 768, 0, { 0x180000 } },  { 1216, 2, { 0x1C0020 } },
    { 1536, 0, { 0x180000 } }, { 1936, 1, { 0x180000 } }, { 2240, 2, { 0x100000 } }, { 2304, 1, { 0x100000 } },
    { 2640, 0, { 0x180000 } }, { 3056, 1, { 0x100000 } }, { 3136, 0, { 0x180000 } }, { 3584, 1, { 0x100000 } },
    { 3824, 1, { 0x180000 } }, { 3840, 0, { 0x180000 } }, { 4416, 2, { 0x1C0018 } }, { 4608, 1, { 0x100000 } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_flares_and_glows_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_lensFlareColors, sizeof(g_lensFlareColors)},
    {"DAT/ST1CT.BIN", (void *)&g_lensFlareLayouts, sizeof(g_lensFlareLayouts)},
    {"DAT/ST1D01T.BIN", (void *)&g_fadingFlickerBurstStates, sizeof(g_fadingFlickerBurstStates)},
    {"DAT/ST1DT.BIN", (void *)&g_fadingFlickerBurstStates, sizeof(g_fadingFlickerBurstStates)},
    {"DAT/ST54T.BIN", (void *)&g_lensFlareColors, sizeof(g_lensFlareColors)},
    {"DAT/ST54T.BIN", (void *)&g_lensFlareLayouts, sizeof(g_lensFlareLayouts)},
    {0},
};
