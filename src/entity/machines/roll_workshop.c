#include "entity.h"
#include "game_functions.h"
#include "roll_workshop.h"
#include "entity_views.h"
#include "player.h"

/* 0x800ED4B0 */
void RollWorkshop_Init(Model *self)
{
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->life = 1;
    self->maxLife = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_rollWorkshopCollisionShape;
    self->extraCollisionShapes = g_rollWorkshopExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED3EC */
void UpdateRollWorkshop(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rollWorkshopStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        QueueCollisionProbe(self, 1, -1, 0);
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

CollisionShape g_rollWorkshopCollisionShape = { -16, 16, -16, 0, -16, 16 };
