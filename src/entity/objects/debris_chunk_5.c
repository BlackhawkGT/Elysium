#include "debris_chunk_trail_work.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"

/* 0x800F73A0 */
void DebrisChunk_ProjectPoint(Model *self, short pointIndex, uint16_t *screen, uint16_t *depth, int *size)
{
    int value;
    ResidualVector *work = &g_workPoint.parts;
    DebrisChunkTrailWork *points = DEBRIS_CHUNK_TRAIL(self);
    value = pointIndex;
    work->x = points->x[value];
    work->y = points->y[value];
    work->z = points->z[value];
    value = (g_cosTable64[g_debrisChunkTrailSegment] << 7) >> 12;
    TransformPlayerRenderVector(&g_workPoint.parts.x, screen);
    value = ProjectRenderVector(&g_workPoint.parts.x, value, (short *)depth);
    *size = value;
}
