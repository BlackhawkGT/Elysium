#include "ps1_libgte.h"
#include "effect_sprite.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_cell_drawing.h"
#include "libgte.h"
#include "point_projection.h"
#include <INLINE_C.H>

/* 0x80039D70 */
void SetRotAndTransMatrix(MATRIX *matrix)
{
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
}

/* 0x80039DB8 */
int CullWorldPrimitive(EffectSprite *primitive, short *point, int *viewPosition, short *screenPosition, int scaleUp)
{
    int *view;
    *(uint32_t *)point = primitive->xy;
    *(uint32_t *)&point[2] = primitive->z;
    if (scaleUp != 0) {
        point[0] = (uint32_t)point[0] << g_mapScaleShift;
        point[1] = (uint32_t)point[1] << g_mapScaleShift;
        point[2] = (uint32_t)point[2] << g_mapScaleShift;
    }
    gte_ldv0(point);
    gte_rt();
    view = viewPosition;
    gte_stlvnl(viewPosition);
    if (view[2] > (int)((uint32_t)g_pointDrawDistance * 4) || view[2] < 48) {
        return 1;
    }
    gte_rtps_b();
    gte_stsxy(screenPosition);
    if (!IN_WIDE_RANGE(screenPosition[0], 352, 1024)) { /* widescreen */
        return 1;
    }
    return (uint16_t)(screenPosition[1] + 136) > 1024;
}

/* 0x8003C3D4 */
int BuildBillboardTransform(uint32_t *point, uint16_t *screenPosition)
{
    struct {
        uint32_t mat[8];
        int vec[4];
        uint32_t ang[2];
        uint32_t flags;
    } work;
    work.ang[0] = (*(uint32_t *)&g_cameraState.rotation.angles.pitch) & 0xffff;
    work.mat[0] = 4096;
    work.mat[1] = 0;
    work.mat[2] = 4096;
    work.mat[3] = 0;
    work.mat[4] = 4096;
    work.mat[5] = 0;
    work.mat[6] = 0;
    work.mat[7] = 0;
    work.ang[1] = 0;
    RotMatrixZYX_gte((SVECTOR *)work.ang, (MATRIX *)work.mat);
    work.vec[2] = 0;
    work.vec[0] = 0;
    work.vec[1] = g_cameraState.position.y;
    TransMatrix((MATRIX *)work.mat, (VECTOR *)work.vec);
    gte_SetRotMatrix(work.mat);
    gte_SetTransMatrix(work.mat);
    gte_ldv0(point);
    gte_rtps();
    gte_stflg(&work.flags);
    gte_stsxy(screenPosition);
    if ((int)work.flags < 0) {
        return -1;
    }
    return 0;
}
