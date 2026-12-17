#include "sky_effects.h"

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
const FileTable g_fileTables_entity_effects_sun_lens_flare_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST15T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST15T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST16T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST16T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST16T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1703T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1703T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1704T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1704T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1706T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1706T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST17T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST17T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST17T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1802T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1802T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1804T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1804T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST18T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST18T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST18T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST1CT.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST1CT.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST1CT.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST20T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST20T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST20T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST48T.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST48T.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST48T.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {"DAT/ST5BT.BIN", (void *)&g_sunLensFlareVariant0Sprites, sizeof(g_sunLensFlareVariant0Sprites)},
    {"DAT/ST5BT.BIN", (void *)&g_sunLensFlareVariant1Sprites, sizeof(g_sunLensFlareVariant1Sprites)},
    {"DAT/ST5BT.BIN", (void *)&g_sunLensFlareVariants, sizeof(g_sunLensFlareVariants)},
    {0},
};
