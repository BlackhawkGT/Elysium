#include "angles.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_gun_arm_shot_work.h"
#include "player.h"
#include "player_struct.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "position_math_functions.h"

/* 0x8010A118 */
int MachineGunArmShot_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    EntityBody *entity;
    Model *model;
    Unit *unit;
    int dx, dz, i, mapHit;
    PaddedShortVector playerDrift;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    unit = CreateCommonUnit();
    if (unit == 0) {
        RemoveEffect(self);
        return -1;
    }
    unit->flags = ENTITY_ACTIVE;
    unit->type = 0xa;
    unit->spawnFlags |= 5;
    unit->variant = 0;
    ((MachineGunArmTrailUnit *)unit)->position.xy = 0;
    ((MachineGunArmTrailUnit *)unit)->position.zAndExtra = 0;
    WEAPON_UNIT_DATA(unit)->shot = self;
    data->work.link = unit;
    dx = (player->position.components.x.value - player->previousPosition.x.value) >> 12;
    i = (player->rotation.heading & ANGLE_MASK) * 2;
    dz = (player->position.components.z.value - player->previousPosition.z.value) >> 12;
    playerDrift.x = (dx * *(rcossin_tbl + 1 + i) >> 12) - (dz * rcossin_tbl[i] >> 12);
    playerDrift.z = (dx * rcossin_tbl[i] >> 12) - (dz * *(rcossin_tbl + 1 + i) >> 12);
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 0x11;
        model->spawnFlags |= 5;
        model->variant = 0;
        model->velocity.x = playerDrift.x - 192;
        model->velocity.y = -256;
        model->velocity.z = playerDrift.z;
    }
    entity = (EntityBody *)self->target;
    if (entity != 0) {
        self->aimOffset.x = self->aimPoint.x - entity->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - entity->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - entity->position.components.z.parts.units;
    }
    self->hit.flags = 0;
    if (player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = -1536;
    } else {
        self->velocity.x = playerDrift.x / 3;
        self->velocity.z = playerDrift.z / 3 - 1536;
    }
    self->velocity.y = 0;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)player->partPositions[4].x
                                                                         << (16 - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)player->partPositions[4].y
                                                                         << (16 - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16 - g_mapScaleShift);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    i = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= i;
    if (player->specialWeaponEnergy < i) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    self->collisionShape = &g_machineGunArmShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAtPlayer(SOUND_MACHINE_GUN_ARM_FIRE);
    self->state++;
    mapHit = TestEntityMapCollision((EntityBody *)self);
    if (mapHit < 0) {
        QueueMapPieceHit(mapHit, data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    return 0;
}
