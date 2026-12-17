#include "collision_shape.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "harin_shot.h"
#include "boss_functions.h"
#include "game_macros.h"
#include "klaymoor_ring_points.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "weapon_functions.h"

/* 0x800F60C4 */
void HarinShot_Init(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    HarinShotData *data = HARIN_SHOT_DATA(self);
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = &g_harinShotCollisionShapes[self->variant];
    self->velocity.y = 0;
    ZeroWordRange(&self->data.words[1], &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    ENTITY_START_STATE(self, 1);
}

extern SceneObjectFunc g_harinShotVariants[];

/* 0x800F614C */
void HarinShot_RunVariant(SceneObject *self)
{
    HarinShotData *data = HARIN_SHOT_DATA(self);
    g_harinShotVariants[self->variant](self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
}
