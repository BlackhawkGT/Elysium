#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "models_props.h"

/* 0x800F3380 */
void SetGanburiLimbHitSphere(Model *limb)
{
    ShortVector center;
    GanburiLimbData *data = GANBURI_LIMB_DATA(limb);
    data->hit.flags = 0;
    data->hit.x = limb->previousPosition.x.parts.units;
    data->hit.z = limb->previousPosition.z.parts.units;
    center.x = limb->position.components.x.parts.units;
    center.y = limb->position.components.y.parts.units;
    center.z = limb->position.components.z.parts.units;
    MoveShortPositionAtHeading(&center.x, (int)limb->rotation.heading, 0, 0, -1600);
    AddHitSphere(&center.x, &data->hit, (uint32_t)limb->index << 24 | 0x400e1b,
                 g_entityVariantStats[limb->type]->contactDamage | HIT_BODY);
}
