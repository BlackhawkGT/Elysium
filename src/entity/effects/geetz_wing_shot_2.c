#include "game_functions.h"
#include "scene_objects.h"
#include "entity_allocators.h"

/* 0x800F17E8 */
void GeetzWingShot_BurstAndRemove(SceneObject *self)
{
    if (!self->variant) {
        Unit *burst = CreateCommonUnit();
        if (burst) {
            burst->flags = 1;
            burst->type = 0;
            burst->variant = 0;
            burst->spawnFlags |= 2;
            burst->position.x = self->position.components.x.parts.units;
            burst->position.y = self->position.components.y.parts.units;
            burst->position.z = self->position.components.z.parts.units;
            burst->spawn.values.spawnValue = 256;
        }
    }
    RemoveObject(self);
}
