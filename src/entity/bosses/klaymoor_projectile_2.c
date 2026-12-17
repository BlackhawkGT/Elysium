#include "ps1_libc.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F3310 */
void KlaymoorProjectile_FlyWithAcceleration(SceneObject *self)
{
    PaddedShortVector target;
    int frames;
    KlaymoorProjectileData *data = (KlaymoorProjectileData *)&self->data;
    switch (self->phase) {
        case 0:
            self->phase++;
            data->timer = (rand() & 7) + 2;
            break;
        case 1:
            data->timer--;
            if (data->timer == 0) {
                self->velocity.x = 0;
                self->phase++;
                self->velocity.z = 0;
                target.x = g_playerEntity.position.components.x.parts.units + (short)((rand() & 0xff) - 128);
                target.y = g_playerEntity.position.components.y.parts.units - 100;
                target.z = g_playerEntity.position.components.z.parts.units + (short)((rand() & 0xff) - 128);
                frames = (rand() & 7) + 10;
                data->timer = (rand() & 3) + 12;
                self->acceleration.x = (target.x - self->position.components.x.parts.units) * 32 / frames / frames;
                self->acceleration.y =
                    ((target.y - self->position.components.y.parts.units) * 32 / frames - self->velocity.y) / frames;
                self->acceleration.z = (target.z - self->position.components.z.parts.units) * 32 / frames / frames;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                ENTITY_START_STATE(self, 2);
            }
            self->velocity.x += self->acceleration.x;
            self->velocity.y += self->acceleration.y;
            self->velocity.z += self->acceleration.z;
            self->position.components.x.value += self->velocity.x * 4096;
            self->position.components.y.value += self->velocity.y * 4096;
            self->position.components.z.value += self->velocity.z * 4096;
            break;
    }
}
