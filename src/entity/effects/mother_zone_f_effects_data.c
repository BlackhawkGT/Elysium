#include "state_tables.h"
#include "scalar_types.h"

void MotherZoneFUnit_DrawBlueFlashBurst(Unit *self);
void MotherZoneFUnit_DrawFadingStreak(Unit *self);
void MotherZoneFUnit_DrawRisingSparks(Unit *self);
void MotherZoneFUnit_DrawSpinningRing(Unit *self);
void MotherZoneFUnit_DrawGlowingSquares(Unit *self);

/* 0x80101500 */
UnitFunc g_motherZoneFSceneEffectVariants[] = {
    MotherZoneFUnit_DrawBlueFlashBurst, MotherZoneFUnit_DrawFadingStreak,   MotherZoneFUnit_DrawRisingSparks,
    MotherZoneFUnit_DrawSpinningRing,   MotherZoneFUnit_DrawGlowingSquares,
};

/* 0x801014B8 */
int16_t g_drawBufferTpages[2] = {
    0,
    0x100,
};

/* 0x801014D4 */
int16_t g_seraBlackHoleRing[22] = {
    0, 0, 30, 188, 75, 470, 135, 842, 210, 1297, 300, 1819, 405, 2384, 525, 2953, 660, 3473, 810, 3877, 1024, 4096,
};
