#include "angles.h"
#include "collision_functions.h"
#include "collision_shape.h"
#include "flag_names.h"
#include "game_functions.h"
#include "models_props.h"
#include "scalar_types.h"

/* 0x800D46CC */
int RubbleChunk_MoveAndBounce(Model *self)
{
    EntityRotation angles;
    unsigned status = 0;
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    uint32_t result =
        TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    int height;
    if (result & 0x20000000U) {
        status = 8;
    }
    if ((int32_t)result < 0) {
        uint32_t wallResult = ResolveEntityMapCollision((struct EntityBody *)self, 2);
        if ((int32_t)wallResult < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if (wallResult & 0xf00) {
            status |= 1;
        }
        angles.heading = data->heading;
        if (ReflectAnglesOnCollision(&angles, wallResult)) {
            status |= 2;
        }
        data->heading = angles.heading;
    }
    height = FindFloorHeightAt(&self->position.coordinates, self->collisionShape,
                               self->position.components.y.parts.units - self->previousPosition.y.parts.units, 2);
    if ((signed char)self->airborne == 0) {
        CollisionShape *shape = self->collisionShape;
        if (height - self->position.components.y.parts.units > shape->maxY + 16) {
            status |= 4;
            data->flags = status;
            return 1;
        }
        self->position.components.y.parts.units = height - shape->maxY;
    }
    data->flags = status;
    return 0;
}

/* 0x800D44DC */
void RubbleChunk_FlyAfterThrow(Model *self)
{
    uint16_t center[4];
    RubbleChunkData *data = (RubbleChunkData *)&self->data;
    if (data->hit.flags & HIT_BODY) {
        data->heading += ANGLE_180;
        self->life = 65535;
        self->velocity.z >>= 1;
    }
    self->rotation.pitch += self->pitchSpeed;
    if (MoveAndBounceRubbleChunk(self, data->heading)) {
        if (!self->phase) {
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, self->velocity.y, self->velocity.z);
            ENTITY_START_PHASE(self, 1);
        } else {
            self->airborne = 0;
            self->state = 1;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            self->life = 65535;
        }
    }
    RubbleChunk_MoveAndBounce(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if (self->life >= 0) {
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        AddHitSphere(center, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x200010),
                     HIT_FROM_PLAYER | 8);
    }
}
