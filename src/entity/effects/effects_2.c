#include "angles.h"
#include "callbacks_entity.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "vacuum_arm_work.h"
#include "weapon_functions.h"
#include "buster_shot.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_position_words.h"
#include "weapon_shot_states.h"
#include "scaled_sprite.h"
#include "menu_data.h"
#include "wrapped_weapon_updates.h"
#include "sine_cosine_table.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "position_math_functions.h"
void BusterCannonShot_AddHitCapsule();


/* 0x800DCB18 */
CollisionShape g_busterShotCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x8010A064 */
void VacuumArmEffect_Init(Effect *self)
{
    Unit *unit;
    Player *player = &g_player;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 4;
        unit->spawnFlags |= 5;
        unit->variant = 0;
        unit->spawn.settings.spawnSetting = player->weaponLevels[player->currentSpecialWeapon][2];
        WEAPON_UNIT_DATA(unit)->vortex = (ParticleSet *)&self->matrix;
        self->state++;
    }
}

/* 0x800D0294 */
uint32_t MegaBusterShot_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    EntityBody *target;
    EntityPosition *groundPosition;
    EntityPosition *groundPrevious;
    int coordinate;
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
        groundPosition = &player->groundEntity->position.components;
        groundPrevious = &player->groundEntity->previousPosition;
        sideSpeed = ((((groundPosition->x.value - groundPrevious->x.value) >> 12) *
                          *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                      12) -
                     (((groundPosition->z.value - groundPrevious->z.value) >> 12) *
                          rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                      12));
        self->velocity.x = sideSpeed / 2;
        forwardSpeed = ((((groundPosition->x.value - groundPrevious->x.value) >> 12) *
                             rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                         12) -
                        (((groundPosition->z.value - groundPrevious->z.value) >> 12) *
                             *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                         12));
        self->velocity.z = forwardSpeed / 2 - 1024;
    }
    self->velocity.y = 0;
    coordinate = player->partPositions[7].x << (16 - g_mapScaleShift);
    self->previousPosition.x.value = coordinate;
    self->position.components.x.value = coordinate;
    coordinate = player->partPositions[7].y << (16 - g_mapScaleShift);
    self->previousPosition.y.value = coordinate;
    self->position.components.y.value = coordinate;
    self->position.components.z.value = self->previousPosition.z.value = player->partPositions[7].z
                                                                         << (16 - g_mapScaleShift);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    if (player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) {
        data->range = 2;
    } else {
        data->range = GetWeaponRange(player, player->currentMainWeapon);
    }
    data->attack = GetWeaponAttack(player, player->currentMainWeapon);
    data->level = (signed char)player->weaponLevels[player->currentMainWeapon][0];
    data->counter = 0;
    player->mainWeaponShotCount++;
    if (player->mainWeaponShotCount >= GetWeaponEnergy(player, player->currentMainWeapon)) {
        player->weaponFireFlags &= ~(PLAYER_MAIN_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    self->collisionShape = &g_busterShotCollisionShape;
    self->entityCollision = 0;
    QueueScaledEffectSprite((EntityBody *)self, data, 1);
    if ((player->status & (PLAYER_BUSTER_WEAKENED | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
        PlaySoundAt(SOUND_BUSTER_SHOT, &self->position.coordinates);
    } else {
        PlaySoundAt(SOUND_WEAK_BUSTER_SHOT, &self->position.coordinates);
    }
    data->work.hyperShell.lockedOn = player->lockOnIndex;
    self->state++;
    hit = TestEntityMapCollision(self);
    if (hit < 0) {
        QueueMapPieceHit(hit, data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    return 0;
}

/* 0x8010A004 */
void UpdateBusterCannonShot(Effect *self)
{
    PlayerWeaponData *data;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    switch ((int)g_busterCannonShotStates[self->state](self, data)) {
        case 0:
            QueueCollisionBody(self);
            BusterCannonShot_AddHitCapsule(self, data);
            return;
        case 1:
            BusterCannonShot_SpawnCommonModel(self, data, 0);
            self->state++;
            return;
        case 2:
            BusterCannonShot_SpawnCommonModel(self, data, 0);
            BusterCannonShot_AddHitCapsule(self, data);
            self->state++;
            return;
        case 3:
            BusterCannonShot_SpawnCommonModel(self, data, 1);
            self->state++;
            return;
    }
}

/* 0x8010A884 */
int HyperShellShot_SpreadExplosionRing(Effect *self, PlayerWeaponData *data)
{
    EntityBody *target;
    Model *explosion;
    short heading;
    int ring;
    int i;
    uint16_t angle;
    int timeLeft;
    EntityPosition targetPoint;

    self->flags &= ~ENTITY_VISIBLE;
    if (data->work.hyperShell.lockedOn != 0 && (target = (EntityBody *)self->target) != 0) {
        targetPoint.x.value = target->position.components.x.value + (self->aimOffset.x << 16);
        targetPoint.y.value = target->position.components.y.value + (self->aimOffset.y << 16);
        targetPoint.z.value = target->position.components.z.value + (self->aimOffset.z << 16);
        heading = GetHeadingTo(&self->position.coordinates, &targetPoint) - ANGLE_90;
    } else {
        heading = self->rotation.heading;
    }
    timeLeft = --data->work.hyperShell.timeLeft;
    if (timeLeft != 0) {
        if ((timeLeft & 1) != 0) {
            timeLeft >>= 1;
            ring = data->work.hyperShell.ringSize - timeLeft;
            for (i = 0; i < 2; i++) {
                angle = (NEXT_RANDOM2() & 0x1ff) + heading + (i << 11) - 1280;
                explosion = CreateCommonModel();
                if (explosion == 0) {
                    break;
                }
                explosion->flags = 1;
                explosion->type = 7;
                explosion->variant = 0;
                explosion->spawnFlags |= 1;
                explosion->position.components.x.value =
                    self->position.components.x.value + ((ring + 1) * rcossin_tbl[(angle & ANGLE_MASK) * 2] << 12);
                explosion->position.components.y.value =
                    self->position.components.y.value + (((NEXT_RANDOM2() & 0x1ff) - 256) << 16);
                explosion->position.components.z.value =
                    self->position.components.z.value +
                    ((ring + 1) * (rcossin_tbl + 1)[(angle & ANGLE_MASK) * 2] << 12);
                *(int16_t *)&explosion->spawn.settings.spawnSetting = ((data->level * 16 + 128) * (12 - ring)) >> 3;
                *(int16_t *)&explosion->spawn.settings.spawnSetting3 = ((data->level * 2 + 4) * (12 - ring)) >> 3;
            }
        }
    } else {
        RemoveEffect(self);
    }
    return -1;
}
