#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgte.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* 0x8003C4E8 */
int ProjectRenderVector(short *point, int dx, short *depth)
{
    /* The GTE reads eight bytes for each vector. */
    struct {
        int mat[8];
        VECTOR viewPoint;
        short vertex[4];
        short screen[2][2];
    } work;
    int width;
    unsigned int scaleShift;

    work.mat[0] = 4096;
    work.mat[1] = 0;
    work.mat[2] = 4096;
    work.mat[3] = 0;
    work.mat[4] = 4096;
    work.mat[5] = 0;
    work.mat[6] = 0;
    work.mat[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    work.vertex[0] = (uint32_t)point[0] << g_mapScaleShift;
    work.vertex[1] = (uint32_t)point[1] << g_mapScaleShift;
    work.vertex[2] = (uint32_t)point[2] << g_mapScaleShift;
    gte_ldv0(work.vertex);
    gte_rt();
    gte_stlvnl(&work.viewPoint);
    if (work.viewPoint.z > g_pointDrawDistance * 4 || work.viewPoint.z < 48) {
        return 0;
    }
    gte_rtps_b();
    gte_stsxy(work.screen[0]);
    if ((uint16_t)(work.screen[0][0] + 352) > 1024 || (uint16_t)(work.screen[0][1] + 136) > 1024) {
        return 0;
    }
    gte_SetRotMatrix(work.mat);
    gte_SetTransMatrix(work.mat);
    work.vertex[0] = work.viewPoint.x;
    work.vertex[1] = work.viewPoint.y;
    work.vertex[2] = work.viewPoint.z;
    gte_ldv0(work.vertex);
    gte_rtps();
    work.vertex[0] = (uint32_t)work.viewPoint.x + (uint32_t)dx;
    gte_stsxy(work.screen[0]);
    gte_ldv0(work.vertex);
    gte_rtps();
    if (depth != 0) {
        *depth = work.viewPoint.z >> 2;
    }
    gte_stsxy(work.screen[1]);
    width = work.screen[1][0] - work.screen[0][0];
    scaleShift = g_mapScaleShift;
    if (width >= 0) {
        return width << scaleShift;
    }
    return (work.screen[0][0] - work.screen[1][0]) << scaleShift;
}
