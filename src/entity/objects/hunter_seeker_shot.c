#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "scaled_sprite.h"
#include "sound_names.h"

/* 0x8010A73C */
uint32_t HunterSeekerShot_Launch(Model *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int weaponAttack;
    uint32_t mapHit;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->work.hit.flags = 0;
    self->previousPosition.x.value = self->position.components.x.value;
    self->previousPosition.y.value = self->position.components.y.value;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    self->previousPosition.z.value = self->position.components.z.value;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    data->range = 0x20;
    weaponAttack = GetWeaponAttack(player, player->equippedSpecialWeapon);
    data->attack = weaponAttack;
    data->level = (signed char)player->weaponLevels[player->equippedSpecialWeapon][0];
    self->collisionShape = &g_hunterSeekerShotCollisionShape;
    self->entityCollision = 0;
    AddScaledSprite((EntityBody *)self, data, 1);
    PlaySoundAt(SOUND_BUSTER_SHOT, &self->position.coordinates);
    self->state++;
    mapHit = TestEntityMapCollision(self);
    if ((int)mapHit < 0) {
        QueueMapPieceHit(mapHit, data->attack);
        MoveEntityWithMapCollision((struct EntityBody *)self);
        return 2;
    }
    return 0;
}

/* 0x8010B1B8 */
CollisionShape g_hunterSeekerShotCollisionShape = { -16, 16, -8, 8, -16, 16 };
