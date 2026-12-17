#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "harin_states.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "life_and_energy.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_views.h"
#include "puurian_harin_miroc.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x800F0590 */
void Harin_Init(Actor *self)
{
    HarinData *data = (HarinData *)&self->data;
    EntityStats *stats;
    int life;
    int result;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->spawn.settings.spawnSetting = 0;
    result = IsGameFlagSet(FLAG_HIGH_GRAVITY);
    if (result != 0) {
        self->spawn.settings.spawnSetting = 1;
    }
    self->spawn.settings.spawnSetting2 = 0;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->collisionShape = &g_harinCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->damageUntilRetreat = 800;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 0x301);
}

/* 0x800F1894 */
void Harin_Die(Actor *self)
{
    Model *deathEffect;
    HarinData *data = HARIN_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    switch (self->step) {
        case 0:
            data->status = 1;
            self->animation = 25;
            self->step++;
            break;
        case 1:
            self->step = 2;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->extra.timer = 40;
            deathEffect = CreateCommonModel();
            if (deathEffect != 0) {
                deathEffect->flags = 1;
                deathEffect->type = 8;
                deathEffect->variant = 0;
                deathEffect->spawnFlags |= 2;
                deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
                deathEffect->position.components.y.parts.units = self->position.components.y.parts.units - 256;
                deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
                deathEffect->spawn.values.spawnValue = 0x80;
                deathEffect->spawn.values.spawnValue2 = data->extra.timer;
            }
        case 2:
            if ((data->extra.timer & 1) != 0) {
                self->tint = 0x4214;
            }
            if (data->extra.timer == 20) {
                data->status |= HARIN_NO_LOCK_ON;
            }
            if (--data->extra.timer == 0) {
                CountEnemyDefeat();
                DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
                RemoveActor(self);
            }
            break;
    }
}
