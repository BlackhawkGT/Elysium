#include "collision_functions.h"
#include "collision_shape.h"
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
