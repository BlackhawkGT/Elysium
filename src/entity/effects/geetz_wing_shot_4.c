#include "geetz_wing_shot.h"

/* 0x800F9A44 */
CollisionShape g_geetzWingShotCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x800F1638 */
void GeetzWingShot_Init(SceneObject *self)
{
    GeetzWingShotData *data = GEETZ_WING_SHOT_DATA(self);
    data->hit.flags = 0;
    data->attack = self->spawn.values.spawnValue;
    DrawGeetzWingShotSprites(self);
    data->lifetime = 100;
    self->collisionShape = &g_geetzWingShotCollisionShape;
    self->state = 1;
}
