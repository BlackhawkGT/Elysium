#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "player_record.h"

/* 0x800E7440 */
void RaceHourglass_Init(Model *self)
{
    RaceHourglassData *data = RACE_HOURGLASS_DATA(self);
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->collisionShape = &g_raceHourglassCollisionShape;
    self->airborne = 1;
    self->onEntity = 0;
    self->touchedEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    data->baseY = self->position.components.y.value;
    ENTITY_START_STATE(self, 1);
}

/* 0x800E761C */
void RaceHourglass_ShrinkOverPlayer(Model *self)
{
    RaceHourglassData *data = RACE_HOURGLASS_DATA(self);
    unsigned brightness;
    if (data->size == 0) {
        RemoveModel(self);
        return;
    }
    self->scale.x = self->scale.y = self->scale.z = data->size << 8;
    brightness = (short)(data->size >> 1) + 1;
    self->tint = brightness | brightness << 5 | brightness << 10;
    data->drop += 4;
    data->size--;
    self->rotation.heading = self->rotation.heading + 0x80 & ANGLE_MASK;
    self->position.coordinates = g_player.position.coordinates;
    self->position.components.y.parts.units += -128 - data->drop;
}
