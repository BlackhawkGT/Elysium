#include "scalar_types.h"
#include "scene_state_dispatch.h"
#include "state_tables.h"

void WhiteFlash_Init(SmallEntity *self);
void WhiteFlash_DrawSpikedRing(SmallEntity *self);
void WhiteFlash_DrawFadingRing(SmallEntity *self);

/* 0x800F2F88 in DAT/ST11T.BIN */
SmallEntityFunc g_whiteFlashStates[3] = {
    WhiteFlash_Init,
    WhiteFlash_DrawSpikedRing,
    WhiteFlash_DrawFadingRing,
};

/* 0x80108334 in DAT/ST12T.BIN */
signed char g_stripBends[32] = {
    0, 2, 1, 3, 0, 0, 1, 2, 0, 2, 0, 1, 0, 2, 1, 0, 1, 2, 1, 1, 1, 2, 0, 1, 0, 2, 1, 1, 2, 0, 1, 2,
};

/* 0x800F1534 in DAT/ST02T.BIN */
uint8_t g_ringSpikeLengthShifts[16] = {
    0, 2, 1, 3, 0, 4, 1, 3, 1, 2, 0, 3, 2, 4, 1, 3,
};

void GrayParticleBurst_Init(SmallEntity *self);
void GrayParticleBurst_FadeAndDraw(SmallEntity *self);

/* 0x8010832C in DAT/ST12T.BIN */
SmallEntityFunc g_grayParticleBurstStates[] = {
    GrayParticleBurst_Init,
    GrayParticleBurst_FadeAndDraw,
};
