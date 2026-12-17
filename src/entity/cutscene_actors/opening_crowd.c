#include "collision_shape.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"

/* 0x800EDD64 */
void UpdateOpeningCrowd_Stage02(Model *self)
{
    if (self->state == 0) {
        if (!AttachEntityModelVariant(self, &self->variant)) {
            RemoveModel(self);
            return;
        }
        ZeroWordRange(&self->data, &self->data.words[3]);
        self->collisionShape = &g_openingCrowdStage02CollisionShape;
        self->airborne = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
}
