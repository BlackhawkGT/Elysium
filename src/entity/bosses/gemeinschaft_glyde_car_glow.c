#include "frame_counter.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"
void QueueTexturedQuadAtPoint();


/* 0x800FB00C */
void GemeinschaftGlydeCarGlow_CalincaTundraB_PulseSteadyGlow(Unit *self)
{
    int wave = g_sinTable64[((g_frameCounter << 2) & 0x3C) >> 1];
    int masked;
    COLOR_WAVE_UNIT_DATA(self)->size = (wave >> 8) + 32;
    masked = wave & 0x1FC0;
    COLOR_WAVE_UNIT_DATA(self)->colorCodeData.colorCode = ((masked << 11) | (masked << 3) | (wave >> 5)) + 0x2E404040;
    QueueTexturedQuadAtPoint(self);
}
