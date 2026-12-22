#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "race_hourglass_states.h"
#include "race_state.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "struct_copies.h"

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

/* 0x800E73BC */
void UpdateRaceHourglass(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_raceHourglassStates[self->state](self);
}

/* 0x800E74F4 */
void RaceHourglass_FloatUntilTouched(Model *self)
{
    RaceHourglassData *data = RACE_HOURGLASS_DATA(self);
    EntityPosition *position;
    EntityPosition playerChest;
    Player *player;

    self->rotation.heading = self->rotation.heading + 0x20 & ANGLE_MASK;
    self->position.components.y.value = data->baseY + rcossin_tbl[(data->size * 32 & ANGLE_MASK) * 2] * 256;
    data->size++;
    position = &self->position.coordinates;
    player = &g_player;
    playerChest.x.value = player->position.components.x.value;
    playerChest.y.value = player->position.components.y.value - 0x800000;
    playerChest.z.value = player->position.components.z.value;
    if ((uint32_t)GetDistance3D(&playerChest, position) < 176) {
        SetSecondaryMotionModeBits(self, 1, 1);
        self->tint = ENTITY_TINT_HALF;
        *position = player->position.coordinates;
        self->position.components.y.parts.units -= 128;
        g_stageSharedValues.race.freezeFrames = 60;
        PlaySoundAt(SOUND_RACE_HOURGLASS_PICKUP, position);
        data->size = 16;
        ENTITY_START_STATE(self, 2);
    }
}
