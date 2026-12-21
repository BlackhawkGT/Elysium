#include "state_tables.h"
#include "ground_debris.h"

void GroundDebris_FallFar(Unit *self);
void GroundDebris_FallShort(Unit *self);

/* 0x800FA10C in DAT/ST1001T.BIN */
UnitFunc g_groundDebrisSteps[] = {
    GroundDebris_FallFar,
    GroundDebris_FallShort,
};

/* 0x800FA04C in DAT/ST1001T.BIN */
GroundDebrisStyle g_groundDebrisStyles[3] = {
    { 0, 1, -640, 128, 2, 2 },
    { 1, 1, -512, 64, 2, 1 },
    { 0, 2, -768, 256, 4, 4 },
};
