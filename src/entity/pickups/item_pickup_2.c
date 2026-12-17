#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_pickup_states.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800ED384 */
void ItemPickup_Init(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = -768;
    self->velocity.z = -64;
    self->pitchSpeed = ANGLE_45;
    *(int16_t *)&self->pitchAcceleration = -16;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_scatteredPieceCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    switch (*(signed char *)&self->spawn.settings.spawnSetting3) {
        case 0:
            self->rotation.heading = ((int16_t)NEXT_RANDOM2() & 0x1f) << 7;
            break;
        case 1:
            self->rotation.heading = ((int16_t)NEXT_RANDOM2() & 0x1f) << 7;
            self->step = 1;
            break;
        case 2:
            self->rotation.roll = ANGLE_90;
            self->step = 1;
            break;
    }
}
