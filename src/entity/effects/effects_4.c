#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "position_math_functions.h"

/* 0x8010A73C */
CollisionShape g_homingMissileShotCollisionShape = { -32, 32, -8, 8, -32, 32 };

/* 0x8010A114 */
uint32_t HomingMissileShot_Init(Effect *self, PlayerWeaponData *data)
{
    EntityPosition *position;
    EntityRotation *rotation;
    int specialLevel;
    int spread;
    EntityBody *target;
    Model *child;
    int hit;
    int cost;
    int zPosition;
    Player *player = &g_player;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->engineFlags |= (ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveEffect(self);
        return 0xffffffff;
    }
    child = CreateCommonModel();
    if (child == 0) {
        RemoveEffect(self);
        return 0xffffffff;
    }
    child->flags = 1;
    child->type = 6;
    child->variant = 0;
    child->spawnFlags |= 5;
    child->spawn.owner = (EntityBody *)self;
    target = (EntityBody *)self->target;
    if (target != 0) {
        self->aimOffset.x = self->aimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - target->position.components.z.parts.units;
    }
    self->hit.flags = 0;
    EFFECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -256;
    position = &self->position.coordinates;
    cost = (uint32_t)(int32_t)player->partPositions[4].x << (16U - g_mapScaleShift);
    rotation = &self->rotation;
    self->previousPosition.x.value = cost;
    position->x.value = cost;
    cost = (uint32_t)(int32_t)player->partPositions[4].y << (16U - g_mapScaleShift);
    self->previousPosition.y.value = cost;
    self->position.components.y.value = cost;
    zPosition = (uint32_t)(int32_t)player->partPositions[4].z << (16U - g_mapScaleShift);
    self->previousPosition.z.value = zPosition;
    self->position.components.z.value = zPosition;
    rotation->pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(position, rotation, 0, 0, self->velocity.z);
    MovePositionByRotation(&self->previousPosition, rotation, 0, 0, -self->velocity.z * 2);
    self->collisionShape = &g_homingMissileShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_HOMING_MISSILE_FIRE, position);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (short)(signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    specialLevel = (signed char)player->weaponLevels[player->currentSpecialWeapon][4];
    spread = 4 - specialLevel;
    data->counter = spread;
    data->work.spread.spread = 0;
    spread = specialLevel + 1;
    data->work.spread.spreadStep = spread;
    self->state++;
    hit = TestEntityMapCollision((EntityBody *)self);
    if (hit < 0) {
        QueueMapPieceHit(hit, (uint16_t)data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    return 0;
}
