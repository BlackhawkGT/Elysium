#include "sky_effects.h"
#include "state_tables.h"
#include "scalar_types.h"
#include "entity_spawn.h"
#include "player.h"

void SunLensFlare_Init(SmallEntity *self);
void SunLensFlare_Draw(SmallEntity *self);

/* 0x80105334 in DAT/ST15T.BIN */
SmallEntityFunc g_sunLensFlareStates[] = {
    SunLensFlare_Init,
    SunLensFlare_Draw,
};

/* 0x800F4C28 in DAT/ST1CT.BIN */
EntitySpawn g_stage1CEventSlot0CutsceneLightEffect[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, 0x0C, 0x19, 0, 0, 0, { 28, 4, 198, 1 }, 0, 0, 0, 0 },
};

/* 0x800EF814 in DAT/ST00T.BIN */
int16_t g_rainbowDarkBandWidths[4] = { 3, 18, 3, 0 };

/* 0x800EF81C in DAT/ST00T.BIN */
int16_t g_rainbowBrightBandWidths[6] = {
    3, 6, 6, 6, 3, 0,
};

/* 0x800EF828 in DAT/ST00T.BIN */
uint8_t g_rainbowSegmentColors[28] = {
    0, 1, 2, 3, 4, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 4, 3, 2, 1, 0, 0, 0, 0,
};

/* 0x800EF844 in DAT/ST00T.BIN */
FourColors g_rainbowDarkColors[7] = {
    { { 0, 0, 0, 0 } },
    { { 0, 0x1F1200, 0x1F1200, 0 } },
    { { 0, 0x3E2400, 0x3E2400, 0 } },
    { { 0, 0x5D3600, 0x5D3600, 0 } },
    { { 0, 0x7C4800, 0x7C4800, 0 } },
    { { 0, 0x9B5A00, 0x9B5A00, 0 } },
    { { 0x80800, 0x9B5A00, 0x9B5A00, 0 } },
};

/* 0x800EF8B4 in DAT/ST00T.BIN */
SixColors g_rainbowBrightColors[7] = {
    { { 0, 0, 0, 0, 0, 0 } },
    { { 0, 0x1F, 0x1F1F, 0x1F1F00, 0x1F001F, 0 } },
    { { 0, 0x3F, 0x3F3F, 0x3F3F00, 0x3F003F, 0 } },
    { { 0xF, 0x5F, 0x5F5F, 0x5F5F00, 0x5F005F, 0xF000F } },
    { { 0xF, 0x7F, 0x7F7F, 0x7F7F00, 0x7F007F, 0xF000F } },
    { { 0x1F, 0x8F, 0x8F8F, 0x8F8F00, 0x8F008F, 0x1F001F } },
    { { 0x1F, 0x9F, 0xAFAF, 0xAFAF00, 0x9F009F, 0x1F001F } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_sky_effects_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_rainbowBrightBandWidths, sizeof(g_rainbowBrightBandWidths)},
    {"DAT/ST00T.BIN", (void *)&g_rainbowBrightColors, sizeof(g_rainbowBrightColors)},
    {"DAT/ST00T.BIN", (void *)&g_rainbowDarkBandWidths, sizeof(g_rainbowDarkBandWidths)},
    {"DAT/ST00T.BIN", (void *)&g_rainbowDarkColors, sizeof(g_rainbowDarkColors)},
    {"DAT/ST00T.BIN", (void *)&g_rainbowSegmentColors, sizeof(g_rainbowSegmentColors)},
    {"DAT/ST15T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST16T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1703T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1704T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1706T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST17T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1802T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1804T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST18T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST1CT.BIN", (void *)&g_stage1CEventSlot0CutsceneLightEffect, sizeof(g_stage1CEventSlot0CutsceneLightEffect)},
    {"DAT/ST1CT.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST20T.BIN", (void *)&g_rainbowBrightBandWidths, sizeof(g_rainbowBrightBandWidths)},
    {"DAT/ST20T.BIN", (void *)&g_rainbowBrightColors, sizeof(g_rainbowBrightColors)},
    {"DAT/ST20T.BIN", (void *)&g_rainbowDarkBandWidths, sizeof(g_rainbowDarkBandWidths)},
    {"DAT/ST20T.BIN", (void *)&g_rainbowDarkColors, sizeof(g_rainbowDarkColors)},
    {"DAT/ST20T.BIN", (void *)&g_rainbowSegmentColors, sizeof(g_rainbowSegmentColors)},
    {"DAT/ST20T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST48T.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {"DAT/ST5BT.BIN", (void *)&g_sunLensFlareStates, sizeof(g_sunLensFlareStates)},
    {0},
};
