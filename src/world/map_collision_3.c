#include "entity.h"
#include "game_functions.h"
#include "model_map_hits.h"
#include "models_props.h"

/* 0x800FADB0 */
int MoveAndRecordMapHits(Model *entity)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(entity);
    int flags;
    data->flagData.bytes.flags = 0;
    flags = TestEntityMapCollision((EntityBody *)entity);
    if (flags & COLLISION_OFF_MAP)
        data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_OFF_MAP;
    if (flags < 0) {
        flags = MoveEntityWithMapCollision((EntityBody *)entity);
        if (flags < 0)
            entity->position.coordinates = entity->previousPosition;
        if (flags & COLLISION_WALL)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_WALL;
        if (flags & COLLISION_FLOOR)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_FLOOR;
        if (flags & COLLISION_CEILING)
            data->flagData.bytes.flags |= SPINNING_PLATFORM_CONTACT_CEILING;
    }
    return 0;
}
