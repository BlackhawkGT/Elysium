#include "scene_packed_projection.h"
#include "game_functions.h"
#include "struct_copies.h"
#include "model_part_transform_views.h"

/* 0x800F9A8C */
ScenePackedCoordinates GetAttachedEntityPosition(Unit *entity)
{
    LongVector transformed;
    union {
        ScenePackedCoordinates point;
        uint32_t words[2];
    } position;
    ScenePackedCoordinates localPoint;
    AttachedEntityWork *attachment = &((AttachedEntityData *)entity)->attachment.work;
    void *parent = attachment->owner;
    if (parent) {
        position.words[1] = 0;
        position.words[0] = 0;
        switch (GetEntityPool(((EntityHeader *)parent)->index)) {
            case 0:
                break;
            case 0x20:
                localPoint = *(ScenePackedCoordinates *)&entity->position;
                TransformPointByModelPart(parent, attachment->part, &localPoint, &position.point);
                return position.point;
            case 0x60:
            default:
                position.point.x = (uint16_t)((EntityBody *)parent)->position.components.x.parts.units;
                position.point.y = (uint16_t)((EntityBody *)parent)->position.components.y.parts.units;
                position.point.z = (uint16_t)((EntityBody *)parent)->position.components.z.parts.units;
                break;
            case 0xA0:
                position.point = *(ScenePackedCoordinates *)&((Unit *)parent)->position;
                break;
            case 0xE0:
                break;
        }
        transformed = RotateVectorYXZ(
            &((EntityBody *)parent)->rotation, (uint32_t)(uint16_t)attachment->position.x << 4,
            (uint32_t)(uint16_t)attachment->position.y << 4, (uint32_t)(uint16_t)attachment->position.z << 4);
        position.point.x = (uint16_t)position.point.x + (uint16_t)(transformed.x >> 16);
        position.point.y = (uint16_t)position.point.y + (uint16_t)(transformed.y >> 16);
        position.point.z = (uint16_t)position.point.z + (uint16_t)(transformed.z >> 16);
        return position.point;
    }
    return *(ScenePackedCoordinates *)&entity->position;
}
