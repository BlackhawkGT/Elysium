#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "scalar_types.h"
#include "spinning_platform.h"

/* 0x800FAB0C */
int MoveAndRevertOnVerticalHit(Model *entity)
{
    uint32_t result;
    int zone;
    SPINNING_PLATFORM_DATA(entity)->flagData.bytes.unusedMoveByte = 0;
    if (TestEntityMapCollision((struct EntityBody *)entity) < 0) {
        result = MoveEntityWithMapCollision((struct EntityBody *)entity);
        if ((int32_t)result < 0)
            entity->position.coordinates = entity->previousPosition;
        if (result & 0x3000) {
            entity->position.coordinates = entity->previousPosition;
            return 1;
        }
    } else {
        zone = FindAreaZone(&entity->position.coordinates);
        if (zone)
            CollideEntityWithAreaZone((struct EntityBody *)entity, zone);
    }
    return 0;
}

/* 0x800FB168 */
void AddModelBodyHitSphere(Model *model)
{
    int16_t center[3];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(model);
    EntityStats *stats = g_entityVariantStats[model->type] + 1;
    center[0] = model->position.components.x.parts.units;
    center[1] = model->position.components.y.parts.units - 32;
    center[2] = model->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = model->previousPosition.x.parts.units;
    data->hit.z = model->previousPosition.z.parts.units;
    AddHitSphere(center, &data->hit, ((uint32_t)model->index << 24) | (HIT_NO_LOCK_ON | 0x400030),
                 stats->contactDamage | (HIT_KNOCKDOWN | HIT_ARMOR | HIT_NO_DANGER_WARNING));
    AddShadow((struct EntityBody *)model, 160, 256, 0);
}
