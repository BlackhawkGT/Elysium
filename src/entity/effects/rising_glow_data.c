#include "effect_functions.h"
#include "rising_glow_tables.h"
#include "state_tables.h"

void RisingGlow_Init(Model *self);
void RisingGlow_RiseAndSpin(Model *self);
void RisingGlow_SinkAndFadeOut(Model *self);
void RisingGlow_WobbleAndFadeOut(Model *self);

/* 0x800FE948 */
ModelFunc g_risingGlowStates[] = {
    RisingGlow_Init,
    RisingGlow_RiseAndSpin,
    RisingGlow_SinkAndFadeOut,
    RisingGlow_WobbleAndFadeOut,
};

/* 0x800FE958 */
uint8_t g_unusedRisingGlowBytes[4] = {
    6,
    14,
    15,
    16,
};
