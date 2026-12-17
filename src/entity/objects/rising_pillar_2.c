#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "rising_pillar_states.h"
#include "scalar_types.h"

/* 0x800FC4D4 */
void UpdateRisingPillar(Model *self)
{
    void *data = &self->data;
    if (!self->state) {
        if (!AttachEntityModelVariant(self, &self->variant)) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(data, &self->data.words[3]);
        self->collisionShape = &g_risingPillarCollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
    g_risingPillarVariants[self->variant](self, data, (EventScene *)&g_eventSceneFlags);
}
