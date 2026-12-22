#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "sky_effects.h"
#include "state_tables.h"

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

void IcefieldAurora_Init(Unit *self);
void IcefieldAurora_Draw(Unit *self);

/* 0x800F2EE0 in DAT/ST11T.BIN */
UnitFunc g_icefieldAuroraStates[2] = {
    IcefieldAurora_Init,
    IcefieldAurora_Draw,
};

void Rainbow_Init(SmallEntity *self);
void Rainbow_Draw(SmallEntity *self);

/* 0x800EF80C */
SmallEntityFunc g_rainbowStates[] = {
    Rainbow_Init,
    Rainbow_Draw,
};

/* 0x800EB854 in DAT/ST5BT.BIN */
LensFlareSprite g_sunLensFlareVariant0Sprites[4] = {
    /* 0 */ { 0, 2, 0x8, 0, 0x22E0E0E0 },
    /* 1 */ { 0, 2, 0x30, 0x404040, 0x22C0C0C0 },
    /* 2 */ { 0, 2, 0x300060, 0, 0x22404040 },
    /* 3 */ { 32767, 0, 0, 0, 0 },
};

/* 0x800EB894 in DAT/ST5BT.BIN */
LensFlareSprite g_sunLensFlareVariant1Sprites[15] = {
    /* 0 */ { 176, 3, 0xC, 0, 0x22202020 },
    /* 1 */ { 256, 3, 0x8, 0, 0x22404040 },
    /* 2 */ { 304, 3, 0xC, 0, 0x22505050 },
    /* 3 */ { 368, 3, 0x60000, 0x101010, 0x22202020 },
    /* 4 */ { 384, 3, 0xA, 0, 0x22606060 },
    /* 5 */ { 432, 2, 0x10, 0, 0x22303030 },
    /* 6 */ { 544, 3, 0x8, 0, 0x22606060 },
    /* 7 */ { 608, 3, 0xC0000, 0x101010, 0x22202020 },
    /* 8 */ { 736, 3, 0xA, 0, 0x22505050 },
    /* 9 */ { 928, 1, 0x200021, 0, 0x22181818 },
    /* 10 */ { 928, 1, 0x200014, 0, 0x22282828 },
    /* 11 */ { 928, 1, 0xA, 0, 0x22181818 },
    /* 12 */ { 992, 2, 0x12, 0, 0x22808080 },
    /* 13 */ { 1136, 3, 0x9, 0, 0x22808080 },
    /* 14 */ { 32767, 0, 0, 0, 0 },
};

/* 0x800EB984 in DAT/ST5BT.BIN */
/* 0x8010532C in DAT/ST15T.BIN */
LensFlareSprite *g_sunLensFlareVariants[2] = {
    g_sunLensFlareVariant0Sprites,
    g_sunLensFlareVariant1Sprites,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_sky_effects_data[] = {
    {"DAT/ST00T.BIN", &g_rainbowBrightBandWidths, sizeof(g_rainbowBrightBandWidths)},
    {"DAT/ST00T.BIN", &g_rainbowBrightColors, sizeof(g_rainbowBrightColors)},
    {"DAT/ST00T.BIN", &g_rainbowDarkBandWidths, sizeof(g_rainbowDarkBandWidths)},
    {"DAT/ST00T.BIN", &g_rainbowDarkColors, sizeof(g_rainbowDarkColors)},
    {"DAT/ST20T.BIN", &g_rainbowBrightBandWidths, sizeof(g_rainbowBrightBandWidths)},
    {"DAT/ST20T.BIN", &g_rainbowBrightColors, sizeof(g_rainbowBrightColors)},
    {"DAT/ST20T.BIN", &g_rainbowDarkBandWidths, sizeof(g_rainbowDarkBandWidths)},
    {"DAT/ST20T.BIN", &g_rainbowDarkColors, sizeof(g_rainbowDarkColors)},
    {0},
};
