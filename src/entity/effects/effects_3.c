#include "angles.h"
#include "buster_cannon_shot.h"
#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "sound_names.h"

/* 0x8010A12C */
uint32_t BusterCannonShot_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    EntityBody *target;
    int *groundPosition;
    int *groundPrevious;
    int amount;
    int hit;
    target = (EntityBody *)self->target;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (target != 0) {
        self->aimOffset.x = self->aimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - target->position.components.z.parts.units;
    }
    self->hit.flags = 0;
    if ((signed char)player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = -1024;
    } else {
        int sideSpeed;
        int forwardSpeed;
        groundPosition = (int *)&player->groundEntity->position;
        groundPrevious = (int *)&player->groundEntity->previousPosition;
        sideSpeed = ((((groundPosition[0] - groundPrevious[0]) >> 12) *
                          *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                      12) -
                     (((groundPosition[2] - groundPrevious[2]) >> 12) *
                          rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                      12));
        self->velocity.x = sideSpeed / 8;
        forwardSpeed = ((((groundPosition[0] - groundPrevious[0]) >> 12) *
                             rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                         12) -
                        (((groundPosition[2] - groundPrevious[2]) >> 12) *
                             *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                         12));
        self->velocity.z = forwardSpeed / 8 - 1024;
    }
    self->velocity.y = 0;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)player->partPositions[4].x
                                                                         << (16 - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)(player->partPositions[4].y - 32)
                                                                         << (16 - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16 - g_mapScaleShift);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 4);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (short)(signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    amount = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= amount;
    if (player->specialWeaponEnergy < amount) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    amount = data->level * 2 + 10;
    g_busterCannonBox.minZ = -amount;
    g_busterCannonBox.minY = -amount;
    g_busterCannonBox.minX = -amount;
    g_busterCannonBox.maxZ = amount;
    g_busterCannonBox.maxY = amount;
    g_busterCannonBox.maxX = amount;
    self->collisionShape = &g_busterCannonBox;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_BUSTER_CANNON_FIRE, &self->position.coordinates);
    self->state++;
    hit = TestEntityMapCollision(self);
    if (hit < 0) {
        QueueMapPieceHit(hit, data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    return 0;
}
