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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_gray_particles_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_whiteFlashStates, sizeof(g_whiteFlashStates)},
    {"DAT/ST03T.BIN", (void *)&g_whiteFlashStates, sizeof(g_whiteFlashStates)},
    {"DAT/ST1101T.BIN", (void *)&g_whiteFlashStates, sizeof(g_whiteFlashStates)},
    {"DAT/ST11T.BIN", (void *)&g_whiteFlashStates, sizeof(g_whiteFlashStates)},
    {"DAT/ST12T.BIN", (void *)&g_stripBends, sizeof(g_stripBends)},
    {"DAT/ST38T.BIN", (void *)&g_stripBends, sizeof(g_stripBends)},
    {"DAT/ST4BT.BIN", (void *)&g_whiteFlashStates, sizeof(g_whiteFlashStates)},
    {"DAT/ST4CT.BIN", (void *)&g_stripBends, sizeof(g_stripBends)},
    {0},
};
