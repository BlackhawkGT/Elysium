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
