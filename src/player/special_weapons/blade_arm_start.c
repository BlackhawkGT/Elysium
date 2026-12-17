#include "angles.h"
#include "blade_arm_beam.h"
#include "common_unit_work.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x8010B464 */
CollisionShape g_laserCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x8010A040 */
void BladeArmEffect_Start(Effect *self, LaserTrail *trail)
{
    Player *player = &g_player;
    Unit *unit;
    LongVector reach;
    EntityRotation aim;
    uint32_t i;

    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    unit = CreateCommonUnit();
    if (unit == 0) {
        RemoveEffect(self);
        return;
    }
    unit->flags = 1;
    unit->type = 5;
    unit->variant = 0;
    WEAPON_UNIT_DATA(unit)->trail = (LaserTrail *)&self->matrix;
    unit->spawnFlags |= 5;
    self->hit.flags = 0;
    trail->len = GetWeaponRange(player, player->currentSpecialWeapon);
    trail->f2 = GetWeaponAttack(player, player->currentSpecialWeapon);
    trail->f4 = (signed char)player->weaponLevels[player->currentSpecialWeapon][STAT_ATTACK];
    trail->idx = 0;
    if ((signed char)player->weaponLevels[player->currentSpecialWeapon][STAT_ENERGY] < 3) {
        i = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= i;
        if (player->specialWeaponEnergy < i) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
        }
    }
    aim.pitch = GetPitchToShort(&player->partPositions[4].x, &player->partPositions[3].x);
    aim.heading = GetHeadingToShort(&player->partPositions[4].x, &player->partPositions[3].x) + ANGLE_180;
    aim.roll = 0;
    reach = RotateVectorYXZ(&aim, 0, 0, -352);
    for (i = 0; i < 8; i++) {
        trail->a[i] = aim.pitch;
        trail->b[i] = aim.heading;
        trail->pts[i].x = (player->partPositions[4].x + (reach.x >> 16)) >> g_mapScaleShift;
        trail->pts[i].y = (player->partPositions[4].y + (reach.y >> 16)) >> g_mapScaleShift;
        trail->pts[i].z = (player->partPositions[4].z + (reach.z >> 16)) >> g_mapScaleShift;
    }
    self->collisionShape = &g_laserCollisionShape;
    self->entityCollision = 0;
    PlaySoundAtPlayer(SOUND_BLADE_ARM_SWING);
    self->state++;
}
