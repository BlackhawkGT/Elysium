#include "actor_linked_model.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player.h"
#include "struct_copies.h"

/* 0x800F7D20 */
void UpdateActorLinkedModel(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    ActorLinkedModelData *data = (ActorLinkedModelData *)&self->data;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveModel(self);
            return;
        }
        self->maxLife = 1;
        self->life = 1;
        *(uint32_t *)&self->velocity = 0;
        self->rotation.roll = 0;
        self->airborne = 0;
        self->onEntity = 0;
        self->collisionShape = &g_actorLinkedModelCollisionShape;
        self->extraCollisionShapes = 0;
        self->extraCollisionShapeCount = 0;
        self->flags |= ENTITY_VISIBLE;
        ZeroWordRange(data, &self->data.words[3]);
        ENTITY_START_STATE(self, 1);
        data->owner = &g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    }
}
