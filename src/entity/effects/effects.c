#include "angles.h"
#include "buster_cannon_shot.h"
#include "buster_shot.h"
#include "callbacks_entity.h"
#include "collision_angles.h"
#include "collision_shape.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "crusher_shots.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "hunter_seeker_updates.h"
#include "hyper_shell_updates.h"
#include "main_resource_sound_dispatch.h"
#include "map_collision_work.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "reflector_arm_shot.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scaled_sprite.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "sine_cosine_table.h"
#include "smoke_ribbon_trail.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "vacuum_arm_work.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "weapon_shot_states.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800D08D8 */
uint32_t RemoveBusterShot(uint8_t *self)
{
    Player *player = &g_player;
    player->mainWeaponShotCount--;
    player->weaponFireFlags |= PLAYER_MAIN_WEAPON_READY;
    RemoveEffect(self);
    return 0xffffffff;
}

/* 0x800CFF2C */
void UpdateKickHit(Effect *self)
{
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    g_kickHitStates[(uint32_t)self->state](self);
}

/* 0x8010A7AC */
void BusterCannonShot_AddHitCapsule(Effect *self, PlayerWeaponData *data)
{
    struct {
        uint16_t position[4];
        uint16_t previous[4];
    } endpoints;
    int radius;
    endpoints.position[0] = self->position.components.x.parts.units;
    endpoints.position[1] = self->position.components.y.parts.units;
    endpoints.position[2] = self->position.components.z.parts.units;
    endpoints.previous[0] = self->previousPosition.x.parts.units;
    endpoints.previous[1] = self->previousPosition.y.parts.units;
    endpoints.previous[2] = self->previousPosition.z.parts.units;
    radius = (data->level + 5) << 1;
    AddHitCapsule(endpoints.position, radius, endpoints.previous, radius, &self->hit,
                  ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0x202000),
                  data->attack | (HIT_HEAVY | HIT_FROM_PLAYER));
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A3CC */
void CrusherShot_FlyInArc(Effect *self, CrusherShotData *data)
{
    int hit;
    uint16_t center[3];
    self->rotation.pitch += 256;
    if (self->entityCollision != 0 || (self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        goto remove;
    }
    self->velocity.y += 48;
    MovePositionAtHeading(&self->position.coordinates, data->heading, self->velocity.x, self->velocity.y,
                          self->velocity.z);
    ((Model *)data->link)->position.coordinates = self->position.coordinates;
    hit = TestEntityMapCollision((EntityBody *)self);
    if (hit < 0) {
        MoveEntityWithMapCollision((EntityBody *)self);
        goto remove;
    }
    if (self->position.components.y.parts.units > 8192) {
        RemoveEffect(self);
        RemoveModel(data->link);
        return;
    }
    QueueCollisionBody(self);
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    AddHitSphere(center, &self->hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200008),
                 (HIT_FROM_PLAYER | 0x80));
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    return;

remove:
    ((Model *)data->link)->spawn.settings.spawnSetting = 1;
    RemoveEffect(self);
}

/* 0x800D0168 */
void UpdateMegaBusterShot(Effect *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_megaBusterShotStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            MegaBusterShot_AddHitSphere(self, data);
            return;
        case 1:
            SpawnAnimatedSpriteAtEntity((struct EntityBody *)self, data, 0);
            self->state++;
            return;
        case 2:
            SpawnColorBurstAtEntity((EntityBody *)self, data, 0);
            MegaBusterShot_AddHitSphere(self, data);
            self->state++;
            return;
        case 3:
            SpawnColorBurstAtEntity((EntityBody *)self, data, 1);
            self->state++;
        default:
            return;
    }
}

/* 0x8010A3D0 */
uint32_t HomingMissileShot_FlyTowardTarget(Effect *self, PlayerWeaponData *data)
{
    int i;
    int hit;
    if (self->entityCollision != 0 || (self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (--((WeaponShotCountdown *)data)->countdown.counter == 0)
        self->variant = 1;
    data->work.spread.spread += data->work.spread.spreadStep;
    if ((uint16_t)data->work.spread.spread > 64)
        data->work.spread.spread = 64;
    if (self->target != 0)
        SteerTowardTarget(self, (struct EntityBody *)self->target, (uint16_t)data->work.spread.spread >> 2, 3);
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            hit = TestEntityMapCollision((EntityBody *)self);
            if (hit < 0) {
                QueueMapPieceHit(hit, (uint16_t)data->attack);
                return 2;
            }
        }
        self->velocity.z -= 64;
        if (self->velocity.z < -1536)
            self->velocity.z = -1536;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 3;
}

/* 0x8010A530 */
int HyperShellShot_FlyTowardTarget(Effect *self, PlayerWeaponData *data)
{
    EntityBody *target;
    int i;
    int hit;
    EntityPosition targetPoint;
    if (self->entityCollision != 0 || (self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        if (self->entityCollision == 0) {
            return 1;
        }
        return 3;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (data->work.hyperShell.lockedOn != 0) {
        target = (EntityBody *)self->target;
        if (target != 0) {
            if (((WeaponShotCountdown *)data)->countdown.counter != 0) {
                ((WeaponShotCountdown *)data)->countdown.counter--;
            } else {
                SteerTowardTarget(self, target, 4, 3);
            }
            targetPoint.x.value =
                (uint32_t)target->position.components.x.value + ((uint32_t)(int32_t)self->aimOffset.x << 16);
            targetPoint.y.value =
                (uint32_t)target->position.components.y.value + ((uint32_t)(int32_t)self->aimOffset.y << 16);
            targetPoint.z.value =
                (uint32_t)target->position.components.z.value + ((uint32_t)(int32_t)self->aimOffset.z << 16);
            i = GetDistance3D(&self->position.coordinates, &targetPoint);
            if (data->work.hyperShell.targetDistance > (uint32_t)i) {
                data->work.hyperShell.targetDistance = i;
            } else if (((WeaponShotCountdown *)data)->countdown.counter == 0 &&
                       data->work.hyperShell.targetDistance < 1024) {
                return 1;
            }
        }
    }
    if (--data->range != 0) {
        for (i = 0; i < 3; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            hit = TestEntityMapCollision((EntityBody *)self);
            if (hit < 0) {
                QueueMapPieceHit(hit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        self->velocity.z -= 64;
        if (self->velocity.z < -2560) {
            self->velocity.z = -2560;
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    if (data->work.hyperShell.lockedOn != 0) {
        target = (EntityBody *)self->target;
        if (target != 0) {
            return 1;
        }
    }
    return 3;
}

/* 0x8010A004 */
void UpdateHyperShellShot(Effect *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_hyperShellShotStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            HyperShellShot_AddHitCapsule(self, data);
            return;
        case 1:
            self->state += 2;
            return;
        case 2:
            HyperShellShot_AddHitCapsule(self, data);
        case 3:
            self->state++;
        default:
            return;
    }
}

/* 0x8010A004 */
void UpdateCrusherShot(Effect *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_crusherShotStates[self->state](self, (CrusherShotData *)&self->data);
}

/* 0x8010A004 */
void UpdateHomingMissileShot(Effect *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_homingMissileShotStates[(uint32_t)self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            HomingMissileShot_AddHitCapsule(self, data);
            return;
        case 2:
            SpawnExplosionAtEntity(self, data);
            HomingMissileShot_AddHitCapsule(self, data);
            self->state++;
            return;
        case 1:
        case 3:
            SpawnExplosionAtEntity(self, data);
            self->state++;
            break;
    }
}

/* 0x8010A004 */
void UpdateGroundCrawlerShot(Effect *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_groundCrawlerShotStates[(uint32_t)self->state](self, data);
    switch (result) {
        case 0:
            AddShadow((EntityBody *)self, 48, 256, 0);
            QueueCollisionBody(self);
            GroundCrawlerShot_AddHitSphere(self, data);
            return;
        case 2:
            GroundCrawlerShot_SpawnExplosion(self, data);
            GroundCrawlerShot_AddHitSphere(self, data);
            self->state++;
            return;
        case 1:
        case 3:
            GroundCrawlerShot_SpawnExplosion(self, data);
            self->state++;
            break;
    }
}

/* 0x8010A778 */
void ReflectorArmShot_AddHitSphere(Effect *self, PlayerWeaponData *data)
{
    uint16_t position[4];
    HitRecord *work = &self->hit;
    int hitClass;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    hitClass = HIT_CLASS_PLAYER_ATTACK | HIT_RECORD_CONTACT_POINT;
    AddHitSphere(position, work, ((uint32_t)self->index << 24) | (((int)(data->level * 8 + 16) >> 2) | hitClass),
                 data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A004 */
void UpdateReflectorArmShot(Effect *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_reflectorArmShotStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            ReflectorArmShot_AddHitSphere(self, data);
            break;
        case 1:
            ReflectorArmShot_SpawnCommonUnit(self, data);
        case 2:
            RemoveEffect(self);
            break;
    }
}

/* 0x8010A5E0 */
void HomingMissileShot_AddHitCapsule(Effect *self, PlayerWeaponData *data)
{
    ShortVector position;
    ShortVector previous;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    previous.x = self->previousPosition.x.parts.units;
    previous.y = self->previousPosition.y.parts.units;
    previous.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&position.x, 12, &previous.x, 12, &self->hit,
                  (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x201000),
                  data->attack | (HIT_HEAVY | HIT_FROM_PLAYER));
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A328 */
void CrusherShot_HoldBeforeThrow(Effect *self, CrusherShotData *data)
{
    EntityBody *child;
    Player *player = &g_player;
    self->position.components.x.value = (uint32_t)player->partPositions[4].x << 16;
    self->position.components.y.value = (uint32_t)player->partPositions[4].y << 16;
    self->position.components.z.value = (uint32_t)player->partPositions[4].z << 16;
    child = (EntityBody *)data->link;
    child->position = self->position;
    data->timer = *(short *)data - 1;
    if ((short)data->timer == 0) {
        PlaySoundAtPlayer(SOUND_CRUSHER_FIRE);
        self->state++;
    }
}

/* 0x8010A498 */
uint32_t GroundCrawlerShot_CrawlAlongGround(Effect *self, PlayerWeaponData *data)
{
    EntityPosition *position;
    EntityRotation *rotation;
    EntityPosition savedPosition;
    int hit;
    uint32_t surface;
    uint32_t result;
    if (self->hit.flags & HIT_BODY) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    if (self->onEntity == 0 && (self->entityCollision & (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        return 2;
    }
    position = &self->position.coordinates;
    rotation = (EntityRotation *)&self->rotation;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    rotation->pitch = 0;
    data->counter += data->work.spread.spread;
    if ((uint16_t)data->counter > 48) {
        data->counter = 48;
    }
    if (self->target != 0) {
        SteerTowardTarget(self, (struct EntityBody *)self->target, (uint16_t)data->counter >> 1, 2);
    }
    switch (--data->range) {
        default:
            MovePositionByRotation(position, rotation, 0, self->velocity.y, self->velocity.z);
            if (self->onEntity == 0) {
                hit = TestEntityMapCollision((EntityBody *)self);
                if (hit < 0) {
                    surface = *(uint8_t *)&g_collisionHitShapeType & 0xff;
                    savedPosition = *position;
                    hit = MoveEntityWithMapCollision((EntityBody *)self);
                    *position = savedPosition;
                    if ((hit & COLLISION_FLOOR) == 0 &&
                        (surface < 0x10 || (surface > 0x1a && surface < 0x23) || (surface > 0x26 && surface < 0x33) ||
                         (surface > 0x36 && surface < 0x43) || (surface > 0x46 && surface < 0x53))) {
                        if (hit & COLLISION_WALL) {
                            self->position.components.x.value = self->previousPosition.x.value;
                            self->position.components.z.value = self->previousPosition.z.value;
                            self->velocity.y = -384;
                        }
                    } else if ((hit & COLLISION_FLOOR) && self->velocity.y > 0) {
                        if (self->velocity.y < 256) {
                            self->velocity.y = 0;
                        } else {
                            self->velocity.y = -(self->velocity.y >> 1);
                        }
                    }
                    self->previousPosition.y.value = self->position.components.y.value;
                } else {
                    if (hit & 0x60000000) {
                        return 3;
                    }
                    if (hit & 0x6000) {
                        return 2;
                    }
                    self->velocity.y += 48;
                }
            }
            if (MoveEntityWithMapCollision((EntityBody *)self) & COLLISION_CEILING) {
                self->rotation.pitch = (self->previousRotation.pitch + ANGLE_45) & ANGLE_MASK;
                return 2;
            }
            self->airborne = 1;
            self->onEntity = 0;
            self->groundEntity = 0;
            result = 0;
            break;
        case 0:
            result = 3;
            break;
    }
    self->rotation.pitch = (self->previousRotation.pitch + ANGLE_45) & ANGLE_MASK;
    return result;
}

/* 0x8010AB04 */
void HyperShellShot_AddHitCapsule(Effect *self, PlayerWeaponData *data)
{
    uint16_t position[4], previous[4];
    int radius;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    previous[0] = self->previousPosition.x.parts.units;
    previous[1] = self->previousPosition.y.parts.units;
    previous[2] = self->previousPosition.z.parts.units;
    radius = (data->level + 4) * 2;
    AddHitCapsule(position, radius, previous, radius, &self->hit,
                  ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0x201000),
                  data->attack | (HIT_HEAVY | HIT_FROM_PLAYER));
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A694 */
void SpawnExplosionAtEntity(Effect *source, PlayerWeaponData *data)
{
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->spawnFlags |= 1;
        explosion->position = source->position;
        explosion->spawn.values.spawnValue = data->level * 16 + 128;
        explosion->spawn.values.spawnValue2 = data->level * 2 + 4;
    }
}

/* 0x8010A004 */
void UpdateVacuumArmEffect(Effect *self)
{
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    g_vacuumArmEffectStates[self->state](self);
}

/* 0x8010A108 */
void DrainSpecialWeaponEnergy(Effect *self)
{
    Player *player = &g_player;
    int cost;
    if (((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) &&
        ((uint16_t)(player->buttonsHeld & player->specialWeaponButton) != 0)) {
        if ((signed char)player->weaponLevels[player->currentSpecialWeapon][1] < 3) {
            cost = player->specialWeaponShotCost;
            player->specialWeaponEnergy -= cost;
            if (player->specialWeaponEnergy < cost) {
                player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
                RemoveEffect(self);
                return;
            }
        }
        player->specialWeaponInUse = 3;
        return;
    }
    RemoveEffect(self);
}

/* 0x8010A86C */
void BusterCannonShot_SpawnCommonModel(Effect *self, PlayerWeaponData *data, uint8_t variant)
{
    Model *model;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0xb;
        model->variant = variant;
        model->spawnFlags |= 5;
        model->position = self->position;
        model->spawn.values.spawnValue = data->level * 16 + 128;
    }
}

/* 0x8010A7B8 */
int HyperShellShot_Explode(Effect *self, PlayerWeaponData *data)
{
    Model *explosion;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 1;
        explosion->spawnFlags |= 1;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = data->level * 32 + 192;
        explosion->spawn.values.spawnValue2 = data->level * 8 + 8;
    }
    if (self->state == 3) {
        self->state++;
        RemoveModel(*(void **)&data->work.hyperShell.child);
    } else {
        RemoveEffect(self);
    }
    return -1;
}

/* 0x8010A78C */
uint32_t DespawnEffect(Effect *self, PlayerWeaponData *unusedData)
{
    RemoveEffect(self);
    return 0xffffffff;
}

void (*g_vacuumArmEffectStates[2])(Effect *) = {
    VacuumArmEffect_Init,
    DrainSpecialWeaponEnergy,
};

/* 0x800D005C */
void KickHit_TrackFootAndHit(Effect *self)
{
    Player *player;
    WorldPoint *position;
    short center[3];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int nextSetting;
    position = (WorldPoint *)&self->position;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    nextSetting = self->spawn.settings.spawnSetting - 1;
    self->spawn.settings.spawnSetting = nextSetting;
    if ((signed char)nextSetting != 0) {
        player = &g_player;
        position->x = (uint32_t)player->partPositions[14].x << 16;
        self->position.components.y.value = (uint32_t)player->partPositions[14].y << 16;
        self->position.components.z.value = (uint32_t)player->partPositions[14].z << 16;
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        AddHitSphere(center, &self->hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x20000c),
                     (int)self->spawn.settings.spawnSetting2 | HIT_KNOCKDOWN);
        self->hit.flags = 0;
        self->hit.x = self->previousPosition.x.parts.units;
        self->hit.z = self->previousPosition.z.parts.units;
        QueueCollisionBody(self);
        return;
    }
    RemoveEffect(self);
}

/* 0x8010A104 */
int HyperShellShot_Init(Effect *self, PlayerWeaponData *data)
{
    Model *child;
    EntityPosition *groundPosition;
    EntityPosition *groundPrevious;
    EntityBody *target;
    int hit;
    int cost;
    struct {
        short vx, vy, vz, pad;
    } drift;
    short size;
    EntityPosition targetPosition;
    Player *player = &g_player;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->engineFlags |= (ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveEffect(self);
        return -1;
    }
    groundPosition = (player->groundEntity != 0 ? &player->groundEntity->position.components : &g_emptyEntity.position.components);
    groundPrevious = (player->groundEntity != 0 ? &player->groundEntity->previousPosition : &g_emptyEntity.previousPosition);
    drift.vx = ((((groundPosition->x.value - groundPrevious->x.value) >> 12) *
                     *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                 12) -
                (((groundPosition->z.value - groundPrevious->z.value) >> 12) *
                     rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                 12));
    drift.vz = ((((groundPosition->x.value - groundPrevious->x.value) >> 12) *
                     rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                 12) -
                (((groundPosition->z.value - groundPrevious->z.value) >> 12) *
                     *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                 12));
    child = CreateCommonModel();
    if (child == 0) {
        RemoveEffect(self);
        return -1;
    }
    child->flags = 1;
    child->type = 5;
    child->variant = 0;
    child->spawnFlags |= 5;
    child->velocity.x = drift.vx;
    child->velocity.z = drift.vz;
    child->spawn.owner = (EntityBody *)self;
    data->work.hyperShell.child = (uint8_t *)child;
    self->hit.flags = 0;
    if ((signed char)player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = -384;
    } else {
        self->velocity.x = drift.vx / 3;
        self->velocity.z = drift.vz / 3 - 384;
    }
    self->velocity.y = 0;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)(int32_t)player->partPositions[4].x
                                                                         << (16 - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)(int32_t)player->partPositions[4].y
                                                                         << (16 - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)(int32_t)player->partPositions[4].z
                                                                         << (16 - g_mapScaleShift);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z);
    target = (EntityBody *)self->target;
    if (target != 0) {
        self->aimOffset.x = self->aimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - target->position.components.z.parts.units;
        targetPosition.x.value =
            (uint32_t)target->position.components.x.value + ((uint32_t)(int32_t)self->aimOffset.x << 16);
        targetPosition.y.value =
            (uint32_t)target->position.components.y.value + ((uint32_t)(int32_t)self->aimOffset.y << 16);
        targetPosition.z.value =
            (uint32_t)target->position.components.z.value + ((uint32_t)(int32_t)self->aimOffset.z << 16);
        data->work.hyperShell.targetDistance = GetDistance3D(&self->position.coordinates, &targetPosition);
    }
    self->scale.x = 1024;
    self->scale.y = 1024;
    self->scale.z = 1024;
    self->collisionShape = &g_hyperShellShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_HYPER_SHELL_FIRE, &self->position.coordinates);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    data->counter = 8;
    data->work.hyperShell.lockedOn = player->lockOnIndex;
    size = ((int32_t)((uint32_t)player->weaponLevels[player->currentSpecialWeapon][4] << 24) >> 22) + 4;
    data->work.hyperShell.timeLeft = size;
    data->work.hyperShell.ringSize = (uint16_t)size >> 1;
    self->state++;
    hit = TestEntityMapCollision((EntityBody *)self);
    if (hit < 0) {
        QueueMapPieceHit(hit, data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    return 0;
}

/* 0x800D05E8 */
uint32_t MegaBusterShot_Fly(Effect *self, PlayerWeaponData *data)
{
    uint8_t *packet;
    int i;
    int hit;
    uint32_t xy;
    int dx;
    int dz;
    int ang;
    int z;
    if (self->hit.flags & HIT_BODY) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    if (self->entityCollision != 0) {
        return 2;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (data->counter == 0) {
        if (self->hit.flags & HIT_ARMOR) {
            dx = self->position.components.x.parts.units - self->hitPoint.x;
            dz = self->position.components.z.parts.units - self->hitPoint.z;
            ang = ratan2(dx, -dz);
            self->rotation.heading = -ang & ANGLE_MASK;
            data->counter = 2;
            PlaySoundAt(SOUND_SHOT_DEFLECTED, &self->position.coordinates);
        }
    } else {
        data->counter--;
    }
    if (data->work.hyperShell.lockedOn != 0 && self->target != 0) {
        SteerTowardTarget(self, (struct EntityBody *)self->target, 2, 0);
    }
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            hit = TestEntityMapCollision((EntityBody *)self);
            if (hit < 0) {
                QueueMapPieceHit(hit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        packet = (uint8_t *)g_nextEffectPacket;
        ((EffectSprite *)packet)->colorCode = 0x2e000000 | g_scaledSpriteColors[data->level >> 1];
        ((EffectSprite *)packet)[1].colorCode = 0x2e808080;
        xy = (uint16_t)self->position.components.x.parts.units |
             ((uint32_t)self->position.components.y.parts.units << 16);
        ((EffectSprite *)packet)[1].xy = xy;
        ((EffectSprite *)packet)->xy = xy;
        z = self->position.components.z.parts.units;
        ((EffectSprite *)packet)[1].z = z;
        ((EffectSprite *)packet)->z = z;
        ((EffectSprite *)packet)[1].uv0Clut = 0x7c922000;
        ((EffectSprite *)packet)->uv0Clut = 0x7c922000;
        ((EffectSprite *)packet)->uv1Tpage = 0x2f201f;
        ((EffectSprite *)packet)[1].uv1Tpage = 0xf201f;
        ((EffectSprite *)packet)[1].uv2 = 0x3f00;
        ((EffectSprite *)packet)->uv2 = 0x3f00;
        ((EffectSprite *)packet)[1].uv3 = 0x3f1f;
        ((EffectSprite *)packet)->uv3 = 0x3f1f;
        ((EffectSprite *)packet)->sizeAngle = ((EffectSprite *)packet)[1].sizeAngle =
            ((data->range * 128 & ANGLE_MASK) << 16) | (data->level * 8 + 32);
        ((EffectSprite *)packet)[1].x3y3 = 0;
        ((EffectSprite *)packet)->x3y3 = 0;
        *(uint8_t **)&g_nextEffectPacket += 0x50;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        QueueScaledEffectSprite((EntityBody *)self, data, 0);
        return 0;
    }
    return 3;
}

/* 0x8010A460 */
uint32_t BusterCannonShot_Fly(Effect *self, PlayerWeaponData *data)
{
    int i;
    int hit;
    int k;
    int size;
    uint32_t texture;
    EffectPacket *packet;
    if (self->entityCollision != 0 || (self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->target != 0) {
        SteerTowardTarget(self, (struct EntityBody *)self->target, 16, 0);
    }
    if (--data->range != 0) {
        for (i = 0; i < 8; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            hit = TestEntityMapCollision((EntityBody *)self);
            if (hit < 0) {
                QueueMapPieceHit(hit, data->attack);
                MoveEntityWithMapCollision((struct EntityBody *)self);
                return 2;
            }
        }
        packet = (EffectPacket *)g_nextEffectPacket;
        packet[0].c = 0xf0ffffff;
        packet[0].mode = 0x22000000;
        packet[0].xy =
            (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
        packet[0].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
        packet[0].tex = (data->level + 4) << 19;
        packet[0].tag = 0x4000;
        packet[1].c = 0xf07f7f00;
        packet[1].mode = 0x22000000;
        packet[1].xy =
            (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
        packet[1].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
        packet[1].tex = (data->level + 4) << 20;
        packet[1].tag = 0x4000;
        packet += 2;
        i = 0;
        do {
            k = (NEXT_RANDOM2() & 7) + 1;
            k <<= 1;
            size = (data->level + 4) * 16 + (16 - k) * 2;
            packet[0].c = 0xf0ff4000;
            packet[0].mode = 0x22ff0000;
            packet[0].xy =
                (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
            packet[0].z = (uint16_t)self->position.components.z.parts.units | 0x10000;
            packet[0].tex = (size >> 1) << 16;
            k += i;
            texture = i | (k << 8);
            packet[0].tag = texture;
            packet[1].c = 0xf0ff0000;
            packet[1].mode = 0x22000000;
            packet[1].xy =
                (uint16_t)self->position.components.x.parts.units | (self->position.components.y.parts.units << 16);
            packet[1].z = (uint16_t)self->position.components.z.parts.units | 0x10000;
            packet[1].tex = (size << 16) | (size >> 1);
            packet[1].tag = texture;
            i = k - 2;
            FIEffectsCarried(packet, packet + 2); /* frame interpolation */
            packet += 2;
        } while (i < 64);
        g_nextEffectPacket = (uint32_t *)packet;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 3;
}

/* 0x8010A124 */
uint32_t GroundCrawlerShot_Init(Effect *self, PlayerWeaponData *data)
{
    EntityBody *target;
    int cost;
    EntityBody *ground;
    Player *player = &g_player;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->engineFlags |= (ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveEffect(self);
        return -1;
    }
    target = (EntityBody *)self->target;
    if (target != 0) {
        self->aimOffset.x = self->aimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = self->aimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = self->aimPoint.z - target->position.components.z.parts.units;
    }
    self->hit.flags = 0;
    if (player->onEntity == 0) {
        self->velocity.z = -((rcossin_tbl + 1)[(player->rotation.pitch & ANGLE_MASK) * 2] * 0x400 >> 12);
    } else {
        ground = player->groundEntity;
        self->velocity.z = -((rcossin_tbl + 1)[(player->rotation.pitch & ANGLE_MASK) * 2] * 0x400 >> 12) +
                           (((ground->position.components.x.value - ground->previousPosition.x.value >> 12) *
                                 rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                             12) -
                            ((ground->position.components.z.value - ground->previousPosition.z.value >> 12) *
                                 (rcossin_tbl + 1)[(player->rotation.heading & ANGLE_MASK) * 2] >>
                             12));
    }
    self->velocity.x = 0;
    self->velocity.y = rcossin_tbl[(player->rotation.pitch & ANGLE_MASK) * 2] * 0x400 >> 12;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)player->partPositions[4].x
                                                                         << (16U - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)player->partPositions[4].y
                                                                         << (16U - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16U - g_mapScaleShift);
    self->rotation.pitch = 0;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    self->scale.x = 768;
    self->scale.y = 768;
    self->scale.z = 768;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, -self->velocity.y * 2, -self->velocity.z * 2);
    self->collisionShape = &g_groundCrawlerShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_GROUND_CRAWLER_FIRE, &self->position.coordinates);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    data->counter = 0;
    data->work.spread.spread = (signed char)player->weaponLevels[player->currentSpecialWeapon][4] + 1;
    self->state++;
    if (self->onEntity == 0) {
        if (TestEntityMapCollision((EntityBody *)self) != 0) {
            self->position.coordinates = self->previousPosition;
            self->velocity.y = 0;
        } else {
            self->velocity.y += 48;
        }
    }
    return (MoveEntityWithMapCollision((EntityBody *)self) & COLLISION_CEILING) ? 2 : 0;
}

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

/* 0x8010A808 */
void ReflectorArmShot_SpawnCommonUnit(Effect *self, PlayerWeaponData *data)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = 0;
        unit->spawnFlags |= 5;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = data->level * 8 + 128;
        unit->spawn.settings.spawnSetting3 = 1;
    }
}

/* 0x8010A898 */
void AddGraySprite(Effect *self, PlayerWeaponData *data)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = 0xf0808080;
    packet[3] = 0x22000000;
    packet[2] = (uint16_t)self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units
                                                                        << 16;
    packet[4] = 0x20000 | (uint16_t)self->position.components.z.parts.units;
    packet[5] = (data->level * 8 + 0x10) * 0x10000u;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x8010A078 */
void CrusherShot_Init(Effect *self, CrusherShotData *data)
{
    LongVector launch;
    Model *model;
    WorldPoint *groundPosition;
    WorldPoint *groundPreviousPosition;
    int cost;
    Player *player = &g_player;
    self->flags |= (ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED);
    self->engineFlags |= (ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE);
    if (AttachEntityModelDefault(self) != 0 && (model = CreateCommonModel()) != 0) {
        model->flags = 1;
        model->type = 0x10;
        model->spawnFlags |= 5;
        model->variant = 0;
        model->spawn.spawnSettings = 0;
        data->link = (uint8_t *)model;
    } else {
        RemoveEffect(self);
        return;
    }
    self->hit.flags = 0;
    self->position.components.x.value = player->partPositions[4].x * 65536;
    self->position.components.y.value = player->partPositions[4].y * 65536;
    self->position.components.z.value = player->partPositions[4].z * 65536;
    self->rotation.pitch = 0;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    data->heading = player->rotation.heading;
    BuildOrientationFromVector(&launch, 0, -256, -1536);
    if ((signed char)player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = launch.z;
    } else {
        groundPosition = (WorldPoint *)&player->groundEntity->position;
        groundPreviousPosition = (WorldPoint *)&player->groundEntity->previousPosition;
        self->velocity.x = (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12);
        self->velocity.z = launch.z +
                           (((groundPosition->x - groundPreviousPosition->x) >> 12) *
                                rcossin_tbl[(player->rotation.heading & ANGLE_MASK) * 2] >>
                            12) -
                           (((groundPosition->z - groundPreviousPosition->z) >> 12) *
                                *(rcossin_tbl + (player->rotation.heading & ANGLE_MASK) * 2 + 1) >>
                            12);
    }
    self->velocity.y = launch.y;
    MovePositionAtHeading(&self->previousPosition, data->heading, 0, 0, -self->velocity.z * 2);
    *(WorldPoint *)&((Model *)data->link)->position.coordinates = *(WorldPoint *)&self->position;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_crusherShotCollisionShape;
    self->entityCollision = 0;
    MoveEntityWithMapCollision((EntityBody *)self);
    cost = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= cost;
    if (player->specialWeaponEnergy < cost) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    data->timer = 4;
    self->state++;
}

/* 0x8010A3D4 */
int ReflectorArmShot_FlyAndBounce(Effect *self, PlayerWeaponData *data)
{
    EntityRotation *angles;
    Model *model;
    uint32_t collision;
    uint32_t initialCollision;
    EffectSprite *packet;
    int32_t z;
    uint32_t level;
    if ((self->hit.flags & HIT_BODY) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    initialCollision = self->entityCollision;
    if (initialCollision != 0) {
        if ((initialCollision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->entityCollision = initialCollision & 0xf0ff;
        }
        /* Japanese shots reflect both angles; US shots reverse their heading. */
#if MML2_REGION_JP
        ReflectAnglesBySideFlags(&self->rotation, self->entityCollision);
#else
        self->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
#endif
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0xf;
            model->spawnFlags |= 5;
            model->variant = 0;
            *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
            model->spawn.values.spawnValue = *(uint16_t *)&self->rotation.pitch;
            model->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
        }
        PlaySoundAt(SOUND_REFLECTOR_ARM_SHOT_BOUNCE, &self->position.coordinates);
    }
    self->previousPosition = self->position.coordinates;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    if (data->counter == 0) {
        if ((self->hit.flags & HIT_ARMOR) != 0) {
            int dx;
            int dz;
            dx = self->position.components.x.parts.units - self->hitPoint.x;
            dz = self->position.components.z.parts.units - self->hitPoint.z;
            self->rotation.heading = -ratan2(dx, -dz) & ANGLE_MASK;
            data->counter = 2;
            PlaySoundAt(SOUND_SHOT_DEFLECTED, &self->position.coordinates);
        }
    } else {
        data->counter--;
    }
    if (self->target != 0) {
        SteerTowardTarget(self, (struct EntityBody *)self->target, 2, 0);
    }
    --data->range;
    if (data->range != 0) {
        angles = &self->rotation;
        MovePositionByRotation(&self->position.coordinates, angles, self->velocity.x, 0, self->velocity.z);
        if (TestEntityMapCollision((EntityBody *)self) < 0) {
            collision = MoveEntityWithMapCollision((EntityBody *)self);
            ReflectHeadingOnCollision(angles, collision);
            if (data->work.trail.trailLength == 0 || (collision & (COLLISION_FLOOR | COLLISION_CEILING)) == 0 ||
                (collision & COLLISION_WALL) != 0) {
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0 && (collision & COLLISION_WALL) == 0) {
                    data->work.trail.trailLength = 4;
                }
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0xf;
                    model->spawnFlags |= 5;
                    model->variant = 0;
                    *(WorldPoint *)&model->position = *(WorldPoint *)&self->position;
                    model->spawn.values.spawnValue = *(uint16_t *)&self->rotation.pitch;
                    model->spawn.values.spawnValue2 = *(uint16_t *)&self->rotation.heading;
                }
                PlaySoundAt(SOUND_REFLECTOR_ARM_SHOT_BOUNCE, &self->position.coordinates);
            }
        }
        if (data->work.trail.trailLength != 0) {
            data->work.trail.trailLength--;
        }
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = 0x2c808080;
        packet->xy = (uint32_t) * (uint16_t *)&self->position.components.x.parts.units |
                     ((uint32_t)(int32_t)self->position.components.y.parts.units << 16);
        z = self->position.components.z.parts.units;
        packet->uv2 = 0x9fe0;
        packet->uv0Clut = 0x7d5080e0;
        packet->uv1Tpage = 0xf80ff;
        packet->uv3 = 0x9fff;
        packet->z = z;
        level = data->level;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
        packet->x3y3 = 0;
        packet->sizeAngle = level * 4 + 16;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        AddGraySprite(self, data);
        return 0;
    }
    return 2;
}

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
