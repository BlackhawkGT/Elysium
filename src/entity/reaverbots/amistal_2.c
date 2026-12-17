#include "amistal_states.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "machines_small.h"
#include "scalar_types.h"
#include "game_globals.h"
#include "entity_allocators.h"

/* 0x800F3E7C */
void Amistal_RunStep(Actor *self)
{
    AmistalData *data = AMISTAL_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_amistalSteps[self->step](self);
    if ((data->status & 2) == 0) {
        Amistal_TakeDamage(self);
    }
}

/* 0x800F40AC */
void Amistal_Die(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AmistalData *data = AMISTAL_DATA(self);
    Model *model;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        self->animation = 2;
        data->deathTimerData.deathTimer = 20;
        self->velocity.x = 0;
        self->velocity.y = 0;
        self->velocity.z = 0;
        self->acceleration.y = 64;
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = self->position.components.x.parts.units;
            model->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            model->position.components.z.parts.units = self->position.components.z.parts.units;
            model->spawn.values.spawnValue = 0x30;
            model->spawn.values.spawnValue2 = (uint16_t)data->deathTimerData.deathTimer;
        }
    }
    if (((uint16_t)data->deathTimerData.deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->deathTimerData.deathTimer--;
    if (data->deathTimerData.deathTimer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}
