#include "entity.h"
#include "game_functions.h"
#include "player.h"
#include "bouncing_debris_functions.h"
#include "struct_copies.h"
#include "entity_animation_functions.h"

/* 0x80107EB4 */
CollisionShape g_bouncingDebrisCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F706C */
void BouncingDebris_Init(Model *self)
{
    int attached;
    BouncingDebrisData *data = BOUNCING_DEBRIS_DATA(self);
    ENTITY_START_STATE(self, 1);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    self->velocity.x = 0;
    self->velocity.y = -896;
    self->velocity.z = -256;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_bouncingDebrisCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(data, &self->data.words[3]);
    data->heading = self->spawn.values.spawnValue;
}

/* 0x800F7120 */
void BouncingDebris_TumbleAndFade(Model *self)
{
    uint32_t collision;
    BouncingDebrisData *data = BOUNCING_DEBRIS_DATA(self);
    self->rotation.pitch += 128;
    self->rotation.heading -= 256;
    MovePositionAtHeading(&self->position.coordinates, data->heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += 64;
    switch (self->step) {
        case 0:
            if (data->bounced != 0) {
                self->step = 1;
                data->fade = 16;
                SetSecondaryMotionModeBits(self, 1, 1);
            }
            break;
        case 1:
            self->tint = data->fade | data->fade << 5 | data->fade << 10;
            if (--data->fade == 0) {
                RemoveModel(self);
                return;
            }
            break;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->bounced = 0;
        if (TestEntityMapCollision((EntityBody *)self) < 0) {
            collision = MoveEntityWithMapCollision((EntityBody *)self);
            if ((int)collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            if ((collision & COLLISION_WALL) != 0) {
                self->velocity.z = 0;
            }
            if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                self->velocity.y = -(int)self->velocity.y >> 1;
                self->velocity.z >>= 1;
                data->bounced = 1;
            }
        }
    }
}

extern void (*g_bouncingDebrisStates[])(Model *self);

/* 0x800F9D78 */
void UpdateBouncingDebris(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bouncingDebrisStates[self->state](self);
}
