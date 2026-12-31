#include "drill_bon_bomb_tether.h"
#include "entity_helpers.h"
#include "fading_flicker_burst.h"
#include "flares_and_glows.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "traveling_pulse_glow.h"
#include "units.h"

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

/* 0x800F62E8 in DAT/ST1CT.BIN */
TravelingPulseGlowData *g_travelingPulseGlowData = 0;

void StartAtRandomPosition(Unit *self);
void UpdateTravelingPulseGlow(Unit *self);
void StartSparkingGlow(Unit *self);
void StartAnimatedQuadAtFrame4(Unit *self);

/* 0x800F48D8 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectLensFlareStates[] = {
    StartLensFlare,
    UpdateLensFlare,
    DespawnUnit,
};

/* 0x800F48E4 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectTravelingPulseGlowStates[] = {
    StartAtRandomPosition,
    UpdateTravelingPulseGlow,
    DespawnUnit,
};

/* 0x800F48FC in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectSparkingGlowStates[] = {
    StartSparkingGlow,
    UpdateSparkingGlow,
    DespawnUnit,
};

/* 0x800F4908 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectSpinningStarFlashStates[] = {
    StartWithRandomDrift,
    UpdateSpinningStarFlash,
    DespawnUnit,
};

/* 0x800F4920 in DAT/ST1CT.BIN */
UnitFunc g_cutsceneLightEffectAnimatedQuadStates[] = {
    StartAnimatedQuadAtFrame4,
    DrawAnimatedQuadFrame,
    DespawnUnit,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_flares_and_glows_data[] = {
    {"DAT/ST1CT.BIN", &g_travelingPulseGlowData, sizeof(g_travelingPulseGlowData)},
    {"DAT/ST54T.BIN", &g_travelingPulseGlowData, sizeof(g_travelingPulseGlowData)},
    {0},
};
