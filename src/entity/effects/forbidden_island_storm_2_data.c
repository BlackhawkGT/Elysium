#include "forbidden_island_storm_states.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F1354 in DAT/ST02T.BIN */
BackdropTexture g_forbiddenIslandStormBackdropTextures[8] = {
    { 768, 384, 0, 503, 128, 503 },   { 832, 256, 80, 503, 208, 503 }, { 768, 256, 112, 503, 112, 503 },
    { 768, 256, 0, 498, 0, 498 },     { 448, 256, 0, 499, 0, 499 },    { 512, 256, 0, 498, 0, 498 },
    { 768, 256, 112, 503, 112, 503 }, { 704, 256, 0, 498, 0, 498 },
};

/* 0x800F13D8 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormNineRingHeights[10] = {
    -1750, -1550, -1350, -1150, -900, -650, -400, -200, 0, 0,
};

/* 0x800F13EC in DAT/ST02T.BIN */
uint16_t g_forbiddenIslandStormNineRingRadii[10] = {
    1200, 1100, 950, 800, 750, 750, 800, 950, 1100, 1100,
};

/* 0x800F1400 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormNineRingSizes[10] = {
    256, 224, 240, 240, 240, 256, 256, 256, 256, 256,
};

/* 0x800F1414 in DAT/ST02T.BIN */
uint8_t g_forbiddenIslandStormNineRingSpriteColumns[8] = {
    0, 64, 128, 64, 0, 64, 128, 64,
};

/* 0x800F141C in DAT/ST02T.BIN */
signed char g_forbiddenIslandStormNineRingPaletteShifts[12] = {
    0, 16, 32, 48, 64, 48, 32, 16, 0, 0, 0, 0,
};

/* 0x800F1428 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormSparseRingHeights[8] = {
    -800, -650, -550, -400, -400, -300, -200, -200,
};

/* 0x800F1438 in DAT/ST02T.BIN */
uint16_t g_forbiddenIslandStormSparseRingRadii[8] = {
    900, 1000, 900, 1050, 950, 1050, 900, 950,
};

/* 0x800F1448 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormSparseRingSizes[8] = {
    128, 170, 210, 256, 256, 210, 170, 128,
};

/* 0x800F1458 in DAT/ST02T.BIN */
signed char g_forbiddenIslandStormSparseRingPaletteShifts[8] = {
    48, 16, 16, 32, 32, 48, 48, 64,
};

/* 0x800F1460 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormFourRingHeights[6] = {
    -1550, -1350, -1150, -900, -650, -400,
};

/* 0x800F146C in DAT/ST02T.BIN */
uint16_t g_forbiddenIslandStormFourRingRadii[6] = {
    1100, 950, 800, 750, 750, 800,
};

/* 0x800F1478 in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormFourRingSizes[6] = {
    224, 240, 240, 240, 256, 256,
};

/* 0x800F1484 in DAT/ST02T.BIN */
uint8_t g_forbiddenIslandStormFourRingSpriteColumns[8] = {
    0, 64, 128, 64, 0, 64, 128, 64,
};

/* 0x800F148C in DAT/ST02T.BIN */
signed char g_forbiddenIslandStormFourRingPaletteShifts[8] = {
    16, 32, 48, 64, 48, 32, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_forbidden_island_storm_2_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormBackdropTextures, sizeof(g_forbiddenIslandStormBackdropTextures)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormFourRingHeights, sizeof(g_forbiddenIslandStormFourRingHeights)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormFourRingPaletteShifts, sizeof(g_forbiddenIslandStormFourRingPaletteShifts)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormFourRingRadii, sizeof(g_forbiddenIslandStormFourRingRadii)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormFourRingSizes, sizeof(g_forbiddenIslandStormFourRingSizes)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormFourRingSpriteColumns, sizeof(g_forbiddenIslandStormFourRingSpriteColumns)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormNineRingHeights, sizeof(g_forbiddenIslandStormNineRingHeights)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormNineRingPaletteShifts, sizeof(g_forbiddenIslandStormNineRingPaletteShifts)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormNineRingRadii, sizeof(g_forbiddenIslandStormNineRingRadii)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormNineRingSizes, sizeof(g_forbiddenIslandStormNineRingSizes)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormNineRingSpriteColumns, sizeof(g_forbiddenIslandStormNineRingSpriteColumns)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormSparseRingHeights, sizeof(g_forbiddenIslandStormSparseRingHeights)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormSparseRingPaletteShifts, sizeof(g_forbiddenIslandStormSparseRingPaletteShifts)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormSparseRingRadii, sizeof(g_forbiddenIslandStormSparseRingRadii)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormSparseRingSizes, sizeof(g_forbiddenIslandStormSparseRingSizes)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormBackdropTextures, sizeof(g_forbiddenIslandStormBackdropTextures)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormFourRingHeights, sizeof(g_forbiddenIslandStormFourRingHeights)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormFourRingPaletteShifts, sizeof(g_forbiddenIslandStormFourRingPaletteShifts)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormFourRingRadii, sizeof(g_forbiddenIslandStormFourRingRadii)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormFourRingSizes, sizeof(g_forbiddenIslandStormFourRingSizes)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormFourRingSpriteColumns, sizeof(g_forbiddenIslandStormFourRingSpriteColumns)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormNineRingHeights, sizeof(g_forbiddenIslandStormNineRingHeights)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormNineRingPaletteShifts, sizeof(g_forbiddenIslandStormNineRingPaletteShifts)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormNineRingRadii, sizeof(g_forbiddenIslandStormNineRingRadii)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormNineRingSizes, sizeof(g_forbiddenIslandStormNineRingSizes)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormNineRingSpriteColumns, sizeof(g_forbiddenIslandStormNineRingSpriteColumns)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormSparseRingHeights, sizeof(g_forbiddenIslandStormSparseRingHeights)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormSparseRingPaletteShifts, sizeof(g_forbiddenIslandStormSparseRingPaletteShifts)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormSparseRingRadii, sizeof(g_forbiddenIslandStormSparseRingRadii)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormSparseRingSizes, sizeof(g_forbiddenIslandStormSparseRingSizes)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormBackdropTextures, sizeof(g_forbiddenIslandStormBackdropTextures)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormFourRingHeights, sizeof(g_forbiddenIslandStormFourRingHeights)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormFourRingPaletteShifts, sizeof(g_forbiddenIslandStormFourRingPaletteShifts)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormFourRingRadii, sizeof(g_forbiddenIslandStormFourRingRadii)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormFourRingSizes, sizeof(g_forbiddenIslandStormFourRingSizes)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormFourRingSpriteColumns, sizeof(g_forbiddenIslandStormFourRingSpriteColumns)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormNineRingHeights, sizeof(g_forbiddenIslandStormNineRingHeights)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormNineRingPaletteShifts, sizeof(g_forbiddenIslandStormNineRingPaletteShifts)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormNineRingRadii, sizeof(g_forbiddenIslandStormNineRingRadii)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormNineRingSizes, sizeof(g_forbiddenIslandStormNineRingSizes)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormNineRingSpriteColumns, sizeof(g_forbiddenIslandStormNineRingSpriteColumns)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormSparseRingHeights, sizeof(g_forbiddenIslandStormSparseRingHeights)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormSparseRingPaletteShifts, sizeof(g_forbiddenIslandStormSparseRingPaletteShifts)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormSparseRingRadii, sizeof(g_forbiddenIslandStormSparseRingRadii)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormSparseRingSizes, sizeof(g_forbiddenIslandStormSparseRingSizes)},
    {0},
};
