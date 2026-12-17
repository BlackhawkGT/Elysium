#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "homing_orb_collision.h"
#include "player_record.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "world_units.h"

/* 0x800F6908 */
CollisionShape g_wojigaironHomingOrbCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800EDD04 */
void WojigaironHomingOrb_Init(SceneObject *self)
{
    EntityPosition target;
    HomingOrbData *data = (HomingOrbData *)&self->data;

    target.x.value = g_player.position.components.x.value;
    target.y.value = g_player.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_player.position.components.z.value;
    data->distance = GetDistanceXZ(&target, &self->position.coordinates);
    data->hit.flags = 0;
    data->timer = 400;
    data->frame = 0;
    data->speed = self->velocity.z;
    data->spin = 0;
    data->brightness = -128;
    data->fade = 128;
    self->collisionShape = &g_wojigaironHomingOrbCollisionShape;
    self->spawn.values.spawnValue2 = 0;
    QueueTintedQuadAtObject(self);
    self->state = 1;
    data->waveStep = NEXT_RANDOM2() & 0xbf;
}
