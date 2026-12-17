#include "entity_model_parts.h"
#include "sera_particle_work.h"
#include "struct_copies.h"

/* 0x800EE0D8 */
PaddedShortVector GetExtendedPartsMidpoint(void *model, SeraParticleWork *data)
{
    PaddedShortVector midpoint;
    PartPosition *inner;
    PartPosition *outer;
    ShortVector secondTip;
    inner = GetModelPartPosition(data->owner, 3);
    outer = GetModelPartPosition(data->owner, 4);
    midpoint.x = outer->x - (inner->x - outer->x);
    midpoint.y = outer->y - (inner->y - outer->y);
    midpoint.z = outer->z - (inner->z - outer->z);
    inner = GetModelPartPosition(data->owner, 6);
    outer = GetModelPartPosition(data->owner, 7);
    secondTip.x = outer->x - (inner->x - outer->x);
    secondTip.y = outer->y - (inner->y - outer->y);
    secondTip.z = outer->z - (inner->z - outer->z);
    midpoint.x = (midpoint.x + secondTip.x) >> 1;
    midpoint.y = (midpoint.y + secondTip.y) >> 1;
    midpoint.z = (midpoint.z + secondTip.z) >> 1;
    return midpoint;
}
