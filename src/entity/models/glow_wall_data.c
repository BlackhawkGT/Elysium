#include "effect_functions.h"
#include "entity_state_dispatch.h"
#include "state_tables.h"
#include "glow_wall_work.h"

void GlowWall_Init(Model *self);
void GlowWall_HitAndDrawUntilDone(Model *self);

/* 0x800FE984 */
ModelFunc g_glowWallStates[] = {
    GlowWall_Init,
    GlowWall_HitAndDrawUntilDone,
};

/* 0x800FE97C */
GlowWallShape g_glowWallShapes[1] = {
    { 6, 96, 1536, 96 },
};
