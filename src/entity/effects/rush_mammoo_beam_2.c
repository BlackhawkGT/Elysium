#include "effect_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "flag_names.h"
#include "hit_record.h"
#include "scene_objects.h"

/* 0x800F5D60 */
void RushMammooBeam_AddHitSphere(SceneObject *self)
{
    RushMammooBeamData *data = (RushMammooBeamData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.point.x, &data->hit, ((unsigned)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | 0x30,
                 g_entityStats[52][2].shotDamage | 0x1a0000);
}
