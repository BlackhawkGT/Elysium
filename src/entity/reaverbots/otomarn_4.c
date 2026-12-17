#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "map_sweep_runtime.h"
#include "menu_data.h"
#include "models_props.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"

/* 0x80104E1C */
void Otomarn_FallAfterDrop(Model *self)
{
    OtomarnData *data = (OtomarnData *)&self->data;
    HeadingVector pos;
    uint32_t collision;
    HitRecord *hits;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->position.components.y.parts.units < 32 - self->variant * 32) {
        if (TestEntityMapCollision(self) < 0) {
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((collision & COLLISION_WALL) != 0) {
                pos.angles.pitch = 0;
                pos.angles.heading = data->heading;
                pos.angles.roll = 0;
                ReflectAnglesOnCollision(&pos.angles, collision);
                data->heading = pos.angles.heading;
            }
            if ((collision & COLLISION_FLOOR) != 0) {
                data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
                self->state = 4;
                return;
            }
        }
        if ((data->hit.flags & HIT_ARMOR) != 0) {
            data->spawner->spawn.settings.spawnSetting &= ~(1 << (self->variant + 4));
            self->state = 4;
            return;
        }
    } else {
        self->position.components.y.parts.units = 32 - self->variant * 32;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = g_otomarnSpeeds[self->variant];
        self->acceleration.y = 0;
        self->spawn.settings.spawnSetting3 = self->variant * 16 + 64;
        self->spawn.settings.spawnSetting4 = 0;
        data->heading = self->rotation.heading;
        data->turnHeading = 0;
        self->state = 2;
        self->step = 0;
        self->spawn.values.spawnValue = self->variant * 16 + 60;
    }
    (hits = &data->hit)->flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    pos.point.x = self->position.components.x.parts.units;
    pos.point.y = self->position.components.y.parts.units;
    pos.point.z = self->position.components.z.parts.units;
    AddHitSphere(&pos.point.x, hits, (uint32_t)self->index << 24 | 0x280010, 0x40);
}
