#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "hunter_seeker_updates.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "wrapped_weapon_updates.h"

/* 0x8010A634 */
void UpdateHunterSeekerShot(Model *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->matrix;
    result = (int)g_hunterSeekerShotStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            HunterSeekerShot_AddHitSphere(self, data);
            return;
        case 1:
            SpawnAnimatedSpriteAtEntity((struct EntityBody *)self, data, 0);
            self->state++;
            return;
        case 2:
            SpawnColorBurstAtEntity((struct EntityBody *)self, data, 0);
            HunterSeekerShot_AddHitSphere(self, data);
            self->state++;
            return;
        case 3:
            SpawnColorBurstAtEntity((struct EntityBody *)self, data, 1);
            self->state++;
    }
}

/* 0x8010AEF8 */
void HunterSeekerShot_AddHitSphere(Model *self, PlayerWeaponData *data)
{
    ShortVector center;
    int hitClass;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    hitClass = HIT_CLASS_PLAYER_ATTACK | HIT_RECORD_CONTACT_POINT;
    AddHitSphere(&center.x, &data->work.hit,
                 (uint32_t)self->index << 24 | ((int)((uint32_t)data->level * 8 + 0x20) >> 2 | hitClass),
                 data->attack | HIT_FROM_PLAYER);
    data->work.hit.flags = 0;
    data->work.hit.x = self->previousPosition.x.parts.units;
    data->work.hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010AED8 */
uint32_t HunterSeekerShot_Despawn(Model *self, PlayerWeaponData *unusedData)
{
    RemoveModel(self);
    return 0xffffffff;
}
