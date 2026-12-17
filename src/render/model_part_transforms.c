#include "ps1_libgte.h"
#include "model_part_transform_views.h"
#include "scalar_types.h"

/* 0x8003EFF0 */
void GetPointAlongModelPart(void *object, int part, int distance, void *output)
{
    ModelPartGroupMatrices *slot = GetModelPartGroup(object, part >> 2);
    ModelPartMatrixCopy matrix;
    SVECTOR offset;
    int16_t *point = output;
    matrix.copy = slot->matrices[part & 3];
    offset.x = 0;
    offset.y = 0;
    offset.z = (int16_t)(0u - ((uint32_t)distance << 3));
    ApplyMatrixSV(&matrix.matrix, &offset, output);
    point[0] = (int16_t)(point[0] + slot->object.positions[part & 3].x);
    point[1] = (int16_t)(point[1] + slot->object.positions[part & 3].y);
    point[2] = (int16_t)(point[2] + slot->object.positions[part & 3].z);
}

/* 0x8003F0F0 */
void TransformPointByModelPart(void *object, int part, void *offset, void *output)
{
    ModelPartGroupMatrices *slot = GetModelPartGroup(object, part >> 2);
    ModelPartMatrixCopy matrix;
    int16_t *delta = offset;
    int16_t *point = output;
    matrix.copy = slot->matrices[part & 3];
    delta[0] = (int16_t)((uint32_t)(uint16_t)delta[0] << 3);
    delta[1] = (int16_t)((uint32_t)(uint16_t)delta[1] << 3);
    delta[2] = (int16_t)((uint32_t)(uint16_t)delta[2] << 3);
    ApplyMatrixSV(&matrix.matrix, offset, output);
    point[0] = (int16_t)(point[0] + slot->object.positions[part & 3].x);
    point[1] = (int16_t)(point[1] + slot->object.positions[part & 3].y);
    point[2] = (int16_t)(point[2] + slot->object.positions[part & 3].z);
}

/* 0x80041200 - both seven-bit divisors must be nonzero */
void UpdateMotionTrackValue(uint32_t *track, int value)
{
    uint32_t packed = *track;
    unsigned a = (packed >> 16) & 0x7f;
    unsigned b = (packed >> 23) & 0x7f;
    unsigned step = 256u / a;
    unsigned period = step * (256u / b);
    unsigned phase = (unsigned)value / period;
    unsigned remainder;
    if (phase > 3) {
        phase = 3;
    }
    remainder = (unsigned)value % period;
    *track = (packed & 0x3fff0000u) | (((remainder % step) * a) | ((remainder / step) * b << 8) | (phase << 30));
}

/* 0x8004111C */
void UpdateMotionVectorState(Actor *object)
{
    uintptr_t slot = 0;
    uint32_t scale = 0x00404040;
    int count = object->jointCount;
    int part;
    for (part = 0; part < count; ++part) {
        int index = part & 3;
        if (!index) {
            slot = (uintptr_t)GetModelPartGroup(object, part >> 2);
        }
        *(uint32_t *)(slot + sizeof(((ModelPartGroup *)0)->matrices) + sizeof(((ModelPartGroup *)0)->positions) +
                      (unsigned)index * sizeof(uint32_t)) = scale;
    }
    object->engineFlags |= ENGINE_PART_SCALES;
}
