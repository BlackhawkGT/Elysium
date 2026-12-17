#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "inmii_steps.h"
#include "life_and_energy.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_event_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x800EF5DC */
void Inmii_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short deathTimer;
    Model *explosion;
    InmiiData *data = INMII_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->deathTimerData.deathTimer = 20;
        } else {
            data->deathTimerData.deathTimer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 2;
        CountEnemyDefeat();
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->deathTimerData.deathTimer;
        }
    }
    if ((data->deathTimerData.deathTimer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->deathTimerData.deathTimer < 5) {
        data->status |= INMII_NO_LOCK_ON;
    }
    deathTimer = data->deathTimerData.deathTimer - 1;
    data->deathTimerData.deathTimer = deathTimer;
    if (deathTimer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Inmii_TestCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}
