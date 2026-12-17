#include "entity_position_shift.h"

/* 0x8003DF20 */
void TranslateEntityXZ(void *entity, const ShortVector *offset)
{
    EntityBody *object = entity;
    object->position.components.x.value =
        (int32_t)((uint32_t)object->position.components.x.value + (uint32_t)(int32_t)offset->x * 0x10000u);
    object->position.components.z.value =
        (int32_t)((uint32_t)object->position.components.z.value + (uint32_t)(int32_t)offset->z * 0x10000u);
    object->previousPosition.x.value =
        (int32_t)((uint32_t)object->previousPosition.x.value + (uint32_t)(int32_t)offset->x * 0x10000u);
    object->previousPosition.z.value =
        (int32_t)((uint32_t)object->previousPosition.z.value + (uint32_t)(int32_t)offset->z * 0x10000u);
}

/* 0x8003DF74 */
void TranslateShortPositionXZ(void *entity, const ShortVector *offset)
{
    SmallEntity *object = entity;
    object->position.x = (int16_t)((uint16_t)object->position.x + (uint16_t)offset->x);
    object->position.z = (int16_t)((uint16_t)object->position.z + (uint16_t)offset->z);
}
