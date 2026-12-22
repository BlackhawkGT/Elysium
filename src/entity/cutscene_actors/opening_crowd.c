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

/* 0x800EE9F8 */
void UpdateOpeningCrowd_Stage03(Model *self)
{
    OpeningCrowdStage03Placement *definition;
    if (!self->state) {
        definition = g_openingCrowdStage03Placements[*(signed char *)&self->spawn.settings.spawnSetting] +
                     *(signed char *)&self->spawn.settings.spawnSetting2;
        self->variant = definition->variant;
        if (!AttachEntityModelVariant(self, &self->variant)) {
            RemoveModel(self);
            return;
        }
        self->position.components.x.parts.units = definition->x;
        self->position.components.y.parts.units = 0;
        self->position.components.z.parts.units = definition->z;
        self->rotation.pitch = 0;
        self->rotation.heading = (int16_t) * (signed char *)&self->spawn.settings.spawnSetting3 << 4;
        self->rotation.roll = 0;
        self->collisionShape = &g_openingCrowdStage03CollisionShape;
        ENTITY_START_STATE(self, 1);
    }
}
