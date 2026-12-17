#include "bola_kon.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "snow_rabbit_collision.h"

/* 0x800ED698 */
void SnowRabbit_Init(Actor *self)
{
    SnowRabbitData *data;
    int oldEngineFlags;
    int type;
    EntityStats *stats;
    int life;
    data = (SnowRabbitData *)&self->data;
    self->flags |= ENTITY_VISIBLE;
    ORIGINAL_STACK(0x1F800360) = OriginalActorAddress(self); /* original stack */
    ORIGINAL_STACK(0x1F800368) = OriginalActorAddress(self) + 0x14C; /* original stack */
    ORIGINAL_STACK(0x1F800370) = ORIGINAL_EVENT_SCENE_ADDRESS; /* original stack */
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = g_entityStats[type];
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_snowRabbitCollisionShape;
    self->extraCollisionShapes = g_snowRabbitExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0F50 */
CollisionShape g_snowRabbitCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F0F5C */
CollisionCylinder g_snowRabbitExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};
