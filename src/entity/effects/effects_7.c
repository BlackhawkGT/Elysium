#include "angles.h"
#include "collision_angles.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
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
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "reflector_arm_shot.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "sera.h"
#include "smoke_ribbon_trail.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x8010A0E4 */
uint32_t ReflectorArmShot_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    EntityBody *lockTarget;
    WorldPoint *groundPosition;
    WorldPoint *groundPreviousPosition;
    EntityPosition *oldPosition;
    EntityRotation *rot;
    int cost;

    lockTarget = (EntityBody *)self->target;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (lockTarget != 0) {
        self->aimOffset.x = self->aimPoint.x - lockTarget->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - lockTarget->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - lockTarget->position.components.z.parts.units;
    }
    self->hit.flags = 0;
    if ((signed char)player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = -1536;
    } else {
        groundPosition = (WorldPoint *)&player->groundEntity->position;
        groundPreviousPosition = (WorldPoint *)&player->groundEntity->previousPosition;
        self->velocity.x = (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12);
        self->velocity.z = (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12) -
                           1536;
    }
    self->velocity.y = 0;
    oldPosition = &self->previousPosition;
    rot = &self->rotation;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)player->partPositions[4].x
                                                                         << (16 - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)player->partPositions[4].y
                                                                         << (16 - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16 - g_mapScaleShift);
    rot->pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(oldPosition, rot, 0, 0, -self->velocity.z * 2);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    data->counter = 0;
    data->work.trail.trailLength = 0;
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    self->collisionShape = &g_reflectorArmShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_REFLECTOR_ARM_FIRE, &self->position.coordinates);
    self->state++;
    if (TestEntityMapCollision(self) < 0) {
        ReflectHeadingOnCollision(rot, MoveEntityWithMapCollision((EntityBody *)self));
    }
    return 0;
}
