#include "flag_names.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800EF208 */
void UpdateSulphurBottomCannon(Model *self)
{
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomCannonCollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->scale.z = 1088;
        self->scale.y = 1088;
        self->scale.x = 1088;
        ENTITY_START_STATE(self, 1);
    }
    switch (self->step) {
        case 0:
            self->velocity.y -= 8;
            self->position.components.y.parts.units += self->velocity.y;
            if (self->position.components.y.parts.units <= 16) {
                self->position.components.y.parts.units = 16;
                self->step++;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                SulphurBottomCannon_SpawnShell(self);
                self->spawn.settings.spawnSetting2 = 0;
            }
            break;
    }
}

/* 0x800EF30C */
void SulphurBottomCannon_SpawnShell(Model *self)
{
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = 3;
        object->type = 0x21;
        object->subtype = 0;
        object->variant = 0;
        object->spawn.settings.spawnSetting = 0;
        object->spawn.settings.spawnSetting2 = 0;
        object->spawn.settings.spawnSetting3 = 0;
        object->spawn.settings.spawnSetting4 = 0;
        object->position = self->position;
        if ((signed char)self->spawn.settings.spawnSetting2 == 1) {
            object->position.components.x.parts.units += 64;
        } else {
            object->position.components.x.parts.units -= 64;
        }
        object->position.components.y.parts.units -= 128;
        object->position.components.z.parts.units -= 128;
        object->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
        object->rotation.roll = 0;
        object->rotation.pitch = 0;
    }
}
