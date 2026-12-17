#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "model_animation.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F4108 */
void RushMammoo_SpawnIcefieldBeamAtPart(Actor *self)
{
    SceneObject *object;
    PaddedShortVector *spawnPoint;
    g_workPoint.parts.z = 0;
    g_workPoint.parts.x = 0;
    g_workPoint.parts.y = 256;
    TransformPointByModelPart(self, 0, &g_workPoint.parts, &g_workPoint2);
    object = CreateStageObject();
    if (object != 0) {
        spawnPoint = &g_workPoint2;
        object->flags = 1;
        object->type = 0x14;
        object->variant = 0;
        object->spawnFlags |= 2;
        object->position.components.x.parts.units = spawnPoint->x;
        object->position.components.y.parts.units = spawnPoint->y;
        object->position.components.z.parts.units = spawnPoint->z;
        object->rotation.heading = self->rotation.heading;
    }
    RushMammoo_SpawnFadingFlickerBurstAtPart(self);
}
