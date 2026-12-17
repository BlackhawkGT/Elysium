#include "ps1_libgte.h"
#include "entity.h"
#include "libgte.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800BA090 */
void TransformCollisionVector(MATRIX *matrix, EntityPosition *point, EntityPosition *center)
{
    VECTOR relative;
    VECTOR rotated;

    relative.x = point->x.value - center->x.value;
    relative.y = point->y.value - center->y.value;
    relative.z = point->z.value - center->z.value;
    ApplyMatrixLV(matrix, &relative, &rotated);
    point->x.value = center->x.value + rotated.x;
    point->y.value = center->y.value + rotated.y;
    point->z.value = center->z.value + rotated.z;
}
