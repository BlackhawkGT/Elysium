#include "entity_sight_line.h"
#include "game_functions.h"
#include "game_macros.h"

CollisionShape g_sightCheckBounds;
EntityPosition g_sightCheckPrevious;
LongVector g_sightCheckStep;

/* 0x80044AD0 */
int TestLineOfSight(uint32_t flags, const int16_t *from, const int16_t *to, uint32_t settings)
{
    EntityPosition current;
    unsigned stepCount;
    int dx, dy, dz;
    /* The start height, then the rise to the target. */
    int y;

    stepCount = settings & 0xffff;
    g_sightCheckBounds.maxX = g_sightCheckBounds.maxY = g_sightCheckBounds.maxZ = stepCount;
    g_sightCheckBounds.minX = g_sightCheckBounds.minY = g_sightCheckBounds.minZ = -stepCount;
    stepCount = settings >> 16;
    stepCount <<= 4;
    RotateVectorY(&g_sightCheckStep, GetHeadingToShort(to, from), 0, 0, -stepCount);
    stepCount = (GetDistanceXZShort(from, to) << 4) / (int)stepCount;
    if (stepCount == 0)
        stepCount = 1;
    current.x.value = from[0] << 16;
    current.y.value = y = from[1] << 16;
    current.z.value = from[2] << 16;
    dx = g_sightCheckStep.x;
    dz = g_sightCheckStep.z;
    y = ((to[1] >> g_mapScaleShift) << 16) - y;
    dy = y / (int)stepCount;
    g_sightCheckPrevious = current;
    while (stepCount-- > 0) {
        current.x.value += dx;
        current.y.value += dy;
        current.z.value += dz;
        if (TestLineMapCollision(&current, &g_sightCheckPrevious, &g_sightCheckBounds, flags) < 0)
            return 1;
        g_sightCheckPrevious = current;
    }
    return 0;
}
