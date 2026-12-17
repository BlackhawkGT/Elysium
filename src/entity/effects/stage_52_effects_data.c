#include "state_tables.h"

void Stage52Unit_DrawGlowAtPlayer(Unit *self);
void Stage52Unit_DrawGlowOnEntity(Unit *self);
void Stage52Unit_DrawRingColumn(Unit *self);
void Stage52Unit_DrawRisingSparks(Unit *self);
void Stage52Unit_DrawTrailingRibbon(Unit *self);
void Stage52Unit_DrawDriftingSprite(Unit *self);
void Stage52Unit_DrawSpinningQuad(Unit *self);
void Stage52Unit_DrawPulsingGlowDisk(Unit *self);

/* 0x800F2194 */
UnitFunc g_stage52UnitVariants[] = {
    Stage52Unit_DrawGlowAtPlayer, Stage52Unit_DrawGlowOnEntity,    Stage52Unit_DrawRingColumn,
    Stage52Unit_DrawRisingSparks, Stage52Unit_DrawTrailingRibbon,  Stage52Unit_DrawDriftingSprite,
    Stage52Unit_DrawSpinningQuad, Stage52Unit_DrawPulsingGlowDisk,
};
