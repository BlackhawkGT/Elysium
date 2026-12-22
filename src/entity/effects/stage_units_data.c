#include "drill_bon_bomb_tether.h"
#include "falling_debris.h"
#include "scalar_types.h"
#include "shoebafun_sparkle.h"
#include "snowstorm_overlay.h"
#include "state_tables.h"

/* 0x800FE4E8 in DAT/ST40T.BIN */
uint8_t g_elysiumLightEffectFaces[4][4] = {
    { 0, 1, 7, 8 },
    { 2, 3, 1, 8 },
    { 4, 5, 3, 8 },
    { 6, 7, 5, 8 },
};

/* 0x800FED7C */
FallingDebrisUV g_fallingDebrisUVs[4] = {
    { 136, 96, 31, 31 },
    { 128, 96, 63, 63 },
    { 192, 64, 31, 32 },
    { 192, 64, 63, 63 },
};

/* 0x8010820C in DAT/ST12T.BIN */
signed char g_mandaRuinsRibbonSwaySteps[32] = {
    1, 2, 3, 4, 4, 4, 4, 4, 3, 3, 2, 2, 1, 0, 1, 2, 3, 3, 4, 4, 4, 4, 8, 4, 4, 4, 3, 2, 1, 2, 3, 4,
};

/* 0x800FECFC */
SVECTOR g_fallingDebrisQuads[4][4] = {
    { { -64, -32, 0, 0 }, { 64, -32, 0, 0 }, { -64, 32, 0, 0 }, { 64, 32, 0, 0 } },
    { { -128, -64, 0, 0 }, { 128, -64, 0, 0 }, { -128, 64, 0, 0 }, { 128, 64, 0, 0 } },
    { { -256, -128, 0, 0 }, { 256, -128, 0, 0 }, { -256, 128, 0, 0 }, { 256, 128, 0, 0 } },
    { { -256, -256, 0, 0 }, { 256, -256, 0, 0 }, { -256, 256, 0, 0 }, { 256, 256, 0, 0 } },
};

/* 0x800F1518 in DAT/ST02T.BIN */
SnowstormOverlayWave g_snowstormOverlayWaves[2] = {
    { 48, 16, 320, -240 },
    { 16, 0, -8, 8 },
};

/* 0x801012BC in DAT/ST0FT.BIN */
uint32_t g_unitGlowColors[8] = {
    1, 0, 0x10000, 0x10001, 0x100, 0x101, 0x10101, 0x10100,
};

void CandleFlame_Yosyonke_DrawFlame(Unit *self);
void SaulKadaRuinsBFlame_Init(Unit *self);
void SaulKadaRuinsBFlame_Animate(Unit *self);
void MandaRuinsUnit_DrawSwayingRibbon(Unit *self);
void ElysiumLightEffect_DrawPulsingLight(Unit *self);
void SeraTeleportLight(Unit *self);
void ElysiumLightEffect_DrawFadingSparkLine(Unit *self);

/* 0x800EFDD0 in DAT/ST0AT.BIN */
UnitFunc g_candleFlameYosyonkeVariants[] = {
    CandleFlame_Yosyonke_DrawFlame,
    DoNothing,
};

/* 0x80100F6C in DAT/ST27T.BIN */
UnitFunc g_saulKadaRuinsBFlameStates[] = {
    SaulKadaRuinsBFlame_Init,
    SaulKadaRuinsBFlame_Animate,
    DespawnUnit,
};

/* 0x8010822C in DAT/ST12T.BIN and DAT/ST13T.BIN */
UnitFunc g_mandaRuinsRibbonVariants[] = {
    MandaRuinsUnit_DrawSwayingRibbon,
};

/* 0x800FE4D8 in DAT/ST40T.BIN */
UnitFunc g_elysiumLightEffectVariants[] = {
    ElysiumLightEffect_DrawPulsingLight,
    DoNothing,
    SeraTeleportLight,
    ElysiumLightEffect_DrawFadingSparkLine,
};

/* 0x800FB58C in DAT/ST26T.BIN */
CounterUnitFunc g_shoebafunSparkleStates[] = {
    ShoebafunSparkle_Init,
    ShoebafunSparkle_Rise,
};
