#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "struct_copies.h"

/* 0x800F6774 */
void UpdateNinoRoofFloorGrate(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t variant = 0;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->state == 0) {
        if (AttachEntityModelVariant(self, &variant) == 0) {
            RemoveModel(self);
            return;
        }
        self->maxLife = 1;
        self->life = 1;
        *(int *)&self->velocity = 0;
        *(int *)&self->velocity.z = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->airborne = 0;
        self->onEntity = 0;
        self->collisionShape = 0;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        ZeroWordRange(&self->data, &self->data.words[3]);
        ENTITY_START_STATE(self, 1);
    }
}
