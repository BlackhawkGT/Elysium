#include "angles.h"
#include "aqua_blaster_spray.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "hunter_seeker_missile.h"
#include "machine_gun_arm_shot_work.h"
#include "machine_gun_arm_updates.h"
#include "main_resource_sound_dispatch.h"
#include "main_tables.h"
#include "mammoo.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "sera.h"
#include "sine_cosine_table.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "spread_buster_shot.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "wrapped_weapon_updates.h"

/* 0x8010BEA4 */
CollisionShape g_shiningLaserCollisionShape = { -48, 48, -8, 8, -48, 48 };

/* 0x8010B27C */
CollisionShape g_aquaBlasterSprayCollisionShape = { -4, 4, -4, 4, -4, 4 };

/* 0x8010B188 */
CollisionShape g_hunterSeekerMissileCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x8010B194 */
uint16_t g_hunterSeekerMissileRanges[4] = { 128, 192, 256, 384 };

/* 0x8010ABDC */
CollisionShape g_drillArmShotCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x8010A3B8 */
void AquaBlasterSpray_FinishTrail(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *trail)
{
    if (data->age++ >= data->trailLength) {
        RemoveEffect(self);
        RemoveEffect(data->trail);
        return;
    }
    if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
        trail->origin.x += self->position.components.x.parts.units;
        trail->origin.y += self->position.components.y.parts.units;
        trail->origin.z += self->position.components.z.parts.units;
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = 0;
        self->position.components.y.value = 0;
        self->position.components.z.value = 0;
    }
    UpdatePlayerWeaponTrailHits(self, data, trail);
}

/* 0x8010A7F4 */
void SpawnMachineGunArmHitBurstAtLinkOffset(Effect *self, PlayerWeaponData *data, int unused)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0xb;
        unit->spawnFlags |= 5;
        unit->variant = 0;
        unit->position.x = self->position.components.x.parts.units + data->work.link->position.x;
        unit->position.y = self->position.components.y.parts.units + data->work.link->position.y;
        unit->position.z = self->position.components.z.parts.units + data->work.link->position.z;
    }
}

/* 0x8010A040 */
void LaunchDrillArm(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    Model *model;
    int weaponStat;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 0x19;
        model->spawnFlags |= 5;
        model->variant = 0;
        model->spawn.owner = (EntityBody *)self;
        self->hit.flags = 0;
        self->rotation.pitch = GetPitchToShort(&player->partPositions[4].x, &player->partPositions[3].x);
        self->rotation.heading = player->rotation.heading + ANGLE_180;
        self->rotation.roll = 0;
        weaponStat = GetWeaponRange(player, player->currentSpecialWeapon);
        data->range = weaponStat;
        weaponStat = GetWeaponAttack(player, player->currentSpecialWeapon);
        data->attack = weaponStat;
        data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
        data->counter = 0;
        data->work.drillArm.spinSoundTimer = 17;
        data->work.drillArm.unusedLaunchValue = 0;
        self->collisionShape = &g_drillArmShotCollisionShape;
        self->entityCollision = 0;
        PlaySoundAtPlayer(SOUND_DRILL_ARM_START);
        self->state++;
    }
}

/* 0x8010A660 */
void AddDoubleGlowSprites(Effect *self, PlayerWeaponData *unusedData)
{
    EffectSprite *packet;

    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2ec0c0c0;
    packet->xy =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet->z = *(uint16_t *)&self->position.components.z.parts.units;
    packet->uv0Clut = 0x7c12a0e0;
    packet->uv1Tpage = 0x2fa0ff;
    packet->uv2 = 0xbfe0;
    packet->uv3 = 0xbfff;
    packet->sizeAngle = (g_frameCounter & 7) << 24 | 0x40;
    packet->x3y3 = 0;
    packet++;
    packet->colorCode = 0x2e606060;
    packet->xy =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet->z = *(uint16_t *)&self->position.components.z.parts.units;
    packet->uv0Clut = 0x7c12a0e0;
    packet->uv1Tpage = 0x4fa0ff;
    packet->uv2 = 0xbfe0;
    packet->uv3 = 0xbfff;
    packet->sizeAngle = (g_frameCounter & 7) << 24 | 0x40;
    packet->x3y3 = 0;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x8010A048 */
void AquaBlasterSpray_Init(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *unusedTrail)
{
    /* The state table also supplies the unused trail pointer. */
    Effect *trail;
    struct AquaBlasterTrailData *trailData;
    Player *player = &g_player;
    Model *model;
    int count;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        trail = CreateEffect();
        if (trail != 0) {
            trail->flags = 1;
            trail->type = 0xe;
            trail->spawnFlags |= 1;
            trail->spawn.settings.spawnSetting = 1;
            trailData = &EFFECT_DATA(trail)->aquaTrail.work;
            data->trail = trail;
            count = 15;
            do {
                trailData->hits[count].flags = 0;
                count--;
            } while (count >= 0);
            self->position.components.x.value = 0;
            self->position.components.y.value = 0;
            self->position.components.z.value = 0;
            self->rotation.pitch = player->rotation.pitch;
            self->rotation.heading = player->rotation.heading;
            self->rotation.roll = 0;
            data->range = GetWeaponRange(player, player->currentSpecialWeapon);
            data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
            data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
            data->counter = 0;
            self->collisionShape = &g_aquaBlasterSprayCollisionShape;
            data->trailLength = 0;
            data->age = 0;
            data->trailTimer = 20;
            player->specialWeaponFiring = 1;
            if ((signed char)player->underwater == 0) {
                count = 0;
                do {
                    model = CreateCommonModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 0x16;
                        model->spawnFlags |= 5;
                        *(PaddedShortVector *)&model->velocity = *(PaddedShortVector *)&self->velocity;
                    }
                    count++;
                } while (count < 3);
                trailData->origin.x = (short)player->partPositions[4].x >> g_mapScaleShift;
                trailData->origin.y = player->partPositions[4].y >> g_mapScaleShift;
                trailData->origin.z = (short)player->partPositions[4].z >> g_mapScaleShift;
                UpdatePlayerWeaponTrailHits(self, data, trailData);
                PlaySoundAtPlayer(SOUND_AQUA_BLASTER_SPRAY);
                self->state++;
                return;
            }
            self->state += 3;
        }
    }
}

/* 0x8010A064 */
void ShiningLaserEffect_Init(Effect *self, BladeArmBeamData *data)
{
    Player *player = &g_player;
    Unit *unit;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 8;
        unit->spawnFlags |= 5;
        unit->variant = 0;
        WEAPON_UNIT_DATA(unit)->laser = (ShiningLaserWork *)&self->matrix;
        self->hit.flags = 0;
        data->count = GetWeaponRange(player, player->currentSpecialWeapon);
        data->damageFlags = GetWeaponAttack(player, player->currentSpecialWeapon);
        data->size = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
        data->segments = 0;
        data->enabled = 0;
        self->collisionShape = &g_shiningLaserCollisionShape;
        self->entityCollision = 0;
        UpdatePlayerWeaponHitCapsule(self, data);
        self->state++;
    }
}

/* 0x8010A894 */
void RemoveEffectAndUnit(Effect *self, PlayerWeaponData *data)
{
    RemoveEffect(self);
    RemoveUnit(data->work.link);
}

/* 0x8010A844 */
void SpawnSpreadBusterSparkAtEntity(Effect *source, PlayerWeaponData *data, uint8_t variant)
{
    Model *model;
    model = CreateCommonModel();
    if (model != 0) {
        model->spawnFlags |= 5;
        model->flags = 1;
        model->type = 0x15;
        model->variant = variant;
        model->position = source->position;
    }
}

/* 0x8010A004 */
void UpdateShiningLaserEffect(Effect *self)
{
    BladeArmBeamData *data = (BladeArmBeamData *)&self->matrix;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    g_shiningLaserEffectStates[self->state](self, data);
}

/* 0x8010A004 */
void UpdateAquaBlasterSpray(Effect *self)
{
    struct AquaBlasterSprayData *data = &EFFECT_DATA(self)->aquaSpray.work;
    g_aquaBlasterSprayStates[self->state](self, data, &EFFECT_DATA(data->trail)->aquaTrail.work);
}

/* 0x8010A004 */
void UpdateHunterSeekerMissile(Effect *self)
{
    PlayerWeaponData *data;
    uint32_t result;
    data = (PlayerWeaponData *)&self->data;
    result = g_hunterSeekerMissileStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            AddUnitHitSphereScaled(self, data);
            break;
        case 1:
            SpawnExplosionAtEntity(self, data);
            RemoveEffect(self);
            return;
    }
}

/* 0x8010A4B4 */
int MachineGunArmShot_Fly(Effect *self, PlayerWeaponData *data)
{
    int mapHit;
    int i;
    if ((self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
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
    EFFECT_DATA(self)->facing.previous = EFFECT_DATA(self)->facing.current;
    if (self->target != 0) {
        SteerTowardTarget(self, (EntityBody *)self->target, 2, 0);
    }
    if (--data->range != 0) {
        for (i = 0; i < 3; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            mapHit = TestEntityMapCollision((void *)self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 3;
}

/* 0x8010A004 */
void UpdateSpreadBusterShot(Effect *self)
{
    PlayerWeaponData *weaponData;
    int result;
    weaponData = (PlayerWeaponData *)&self->data;
    result = g_spreadBusterShotStates[self->state](self, weaponData);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            AddEffectHitSphere(self, weaponData);
            return;
        case 1:
            SpawnAnimatedSpriteAtEntity((EntityBody *)self, weaponData, 0);
            DestroyUnitEffect(self, weaponData);
            return;
        case 2:
            AddEffectHitSphere(self, weaponData);
            SpawnSpreadBusterSparkAtEntity(self, weaponData, 0);
            DestroyUnitEffect(self, weaponData);
            return;
        case 3:
            SpawnSpreadBusterSparkAtEntity(self, weaponData, 1);
            DestroyUnitEffect(self, weaponData);
    }
}

/* 0x8010A104 */
int SpreadBusterShot_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int upgraded;
    int number;
    Effect *shot;
    EntityPosition *groundPosition;
    EntityPosition *groundPreviousPosition;
    int mapHit;
    short spread;
    signed char shotNumber;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    upgraded = (signed char)player->weaponLevels[player->currentSpecialWeapon][4] > 0;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        for (number = 0; number < upgraded * 2 + 2; number++) {
            shot = CreateEffect();
            if (shot == 0) {
                break;
            }
            shot->flags = 1;
            shot->type = 0xd;
            shot->spawnFlags |= 1;
            shot->spawn.spawnSettings = number + 1;
        }
        number = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= number;
        if (player->specialWeaponEnergy < number) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
        }
    }
    self->hit.flags = 0;
    if (player->onEntity == 0) {
        self->velocity.x = 0;
        self->velocity.z = -1536;
    } else {
        groundPosition = &player->groundEntity->position.coordinates;
        groundPreviousPosition = &player->groundEntity->previousPosition;
        self->velocity.x = ((((groundPosition->x.value - groundPreviousPosition->x.value) >> 12) *
                                 g_sinCosPairs[player->rotation.heading & ANGLE_MASK][1] >>
                             12) -
                            (((groundPosition->z.value - groundPreviousPosition->z.value) >> 12) *
                                 g_sinCosPairs[player->rotation.heading & ANGLE_MASK][0] >>
                             12)) /
                           2;
        self->velocity.z = ((((groundPosition->x.value - groundPreviousPosition->x.value) >> 12) *
                                 g_sinCosPairs[player->rotation.heading & ANGLE_MASK][0] >>
                             12) -
                            (((groundPosition->z.value - groundPreviousPosition->z.value) >> 12) *
                                 g_sinCosPairs[player->rotation.heading & ANGLE_MASK][1] >>
                             12)) /
                               2 -
                           1536;
    }
    self->velocity.y = 0;
    self->position.components.x.value = self->previousPosition.x.value = (uint32_t)player->partPositions[4].x
                                                                         << (16 - g_mapScaleShift);
    self->position.components.y.value = self->previousPosition.y.value = (uint32_t)player->partPositions[4].y
                                                                         << (16 - g_mapScaleShift);
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16 - g_mapScaleShift);
    shotNumber = self->spawn.settings.spawnSetting;
    spread = shotNumber - (upgraded + 1);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading + (spread << 7);
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    data->range = GetWeaponRange(player, player->currentSpecialWeapon);
    data->attack = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    self->collisionShape = &g_spreadBusterShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAtPlayer(SOUND_SPREAD_BUSTER_FIRE);
    self->state++;
    mapHit = TestEntityMapCollision((EntityBody *)self);
    if (mapHit < 0) {
        QueueMapPieceHit(mapHit, data->attack);
        MoveEntityWithMapCollision((EntityBody *)self);
        return 2;
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        AddOrangeSprite(self, data);
    }
    return 0;
}

/* 0x8010A7A8 */
void SpawnAnimatedSpriteAtEntity(EntityBody *source, PlayerWeaponData *data, uint8_t variant)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = variant;
        unit->spawnFlags |= 5;
        unit->position.x = source->position.components.x.parts.units;
        unit->position.y = source->position.components.y.parts.units;
        unit->position.z = source->position.components.z.parts.units;
        unit->spawn.values.spawnValue = data->level * 8 + 128;
        unit->spawn.settings.spawnSetting3 = 1;
    }
}

/* 0x8010A734 */
void SpawnAnimatedSpriteAtLinkOffset(Effect *self, PlayerWeaponData *data, int variant)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = variant;
        unit->spawnFlags |= 5;
        unit->position.x = self->position.components.x.parts.units + data->work.link->position.x;
        unit->position.y = self->position.components.y.parts.units + data->work.link->position.y;
        unit->position.z = self->position.components.z.parts.units + data->work.link->position.z;
        unit->spawn.values.spawnValue = data->level * 8 + 128;
        unit->spawn.settings.spawnSetting3 = 1;
    }
}

/* 0x8010A09C */
uint32_t HunterSeekerMissile_Init(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int number;
    self->flags |= ENTITY_VISIBLE | ENTITY_MODEL_ATTACHED;
    self->engineFlags |= ENGINE_DRAW | 0x04 | ENGINE_KEEP_ON_AREA_CHANGE;
    number = AttachEntityModelDefault(self);
    if (number == 0) {
        RemoveEffect(self);
        return 0xffffffff;
    }
    self->hit.flags = 0;
    EFFECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -768;
    number = (uint32_t)player->partPositions[4].x << (16U - g_mapScaleShift);
    self->previousPosition.x.value = number;
    self->position.components.x.value = number;
    number = (uint32_t)player->partPositions[4].y << (16U - g_mapScaleShift);
    self->previousPosition.y.value = number;
    self->position.components.y.value = number;
    self->position.components.z.value = self->previousPosition.z.value = (uint32_t)player->partPositions[4].z
                                                                         << (16U - g_mapScaleShift);
    self->rotation.pitch = player->rotation.pitch;
    self->rotation.heading = player->rotation.heading;
    self->rotation.roll = 0;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -256);
    data->range = g_hunterSeekerMissileRanges[(signed char)player->weaponLevels[player->currentSpecialWeapon][4]];
    number = GetWeaponAttack(player, player->currentSpecialWeapon);
    data->attack = number;
    data->level = (signed char)player->weaponLevels[player->currentSpecialWeapon][0];
    data->counter = 0;
    number = player->specialWeaponShotCost;
    player->specialWeaponEnergy -= number;
    if (player->specialWeaponEnergy < number) {
        player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
    }
    self->collisionShape = &g_hunterSeekerMissileCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_HUNTER_SEEKER_FIRE, &self->position.coordinates);
    number = TestEntityMapCollision(self);
    if (number < 0) {
        MoveEntityWithMapCollision((EntityBody *)self);
    }
    self->state++;
    return 0;
}

/* 0x8010A488 */
void AquaBlasterSpray_SprayUnderwater(Effect *self, struct AquaBlasterSprayData *data,
                                      struct AquaBlasterTrailData *unusedTrail)
{
    int cost;
    Model *model;
    Player *player = &g_player;
    if ((uint16_t)(player->buttonsHeld & player->specialWeaponButton) != 0 &&
        (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
        cost = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= cost;
        if (player->specialWeaponEnergy < cost) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
        } else {
            player->specialWeaponFiring = 1;
            model = CreateStageModel();
            if (model == 0) {
                return;
            }
            model->flags = 1;
            model->type = 0x48;
            model->spawnFlags |= 5;
            model->variant = 0;
            model->position.components.x.value = (int)(short)player->partPositions[4].x << (16U - g_mapScaleShift);
            model->position.components.y.value = (int)player->partPositions[4].y << (16U - g_mapScaleShift);
            model->position.components.z.value = (int)(short)player->partPositions[4].z << (16U - g_mapScaleShift);
            COPY_FACING(model->rotation, player->rotation);
            model->velocity.z = 512;
            model->spawn.settings.spawnSetting = 7;
            model->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 7) + 20;
            model->spawn.settings.spawnSetting3 = 8;
            return;
        }
    }
    RemoveEffect(self);
    RemoveEffect(data->trail);
}

/* 0x8010A15C */
void SpinDrillArm(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int hit;
    int cost;
    int16_t countdown;
    uint16_t fireFlags = player->weaponFireFlags;
    if ((fireFlags & PLAYER_FIRING_SPECIAL) != 0 &&
        (player->buttonsHeld & (uint16_t)player->specialWeaponButton) != 0) {
        cost = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= cost;
        if (player->specialWeaponEnergy < cost) {
            player->weaponFireFlags = fireFlags & ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
            PlaySoundAtPlayer(SOUND_DRILL_ARM_STOP);
            RemoveEffect(self);
            return;
        }
        player->specialWeaponFiring = 1;
        hit = FirePlayerBeamRay(self, data);
        countdown = data->work.drillArm.spinSoundTimer - 1;
        data->work.drillArm.spinSoundTimer = countdown;
        if (countdown == 0) {
            data->work.drillArm.spinSoundTimer = 7;
            PlaySoundAtPlayer(SOUND_DRILL_ARM_SPIN);
            if (hit != 0) {
                PlaySoundAtPlayer(SOUND_DRILL_ARM_HIT);
            }
        }
        return;
    }
    PlaySoundAtPlayer(SOUND_DRILL_ARM_STOP);
    RemoveEffect(self);
}

/* 0x8010A604 */
void AddOrangeSprite(struct Effect *unusedSelf, struct PlayerWeaponData *unusedData)
{
    uint32_t *packet = g_nextEffectPacket;
    uint32_t xy = *(uint32_t *)&g_playerBodyPoints[4];
    uint32_t z;
    packet[1] = 0xf0ff60e0;
    packet[3] = 0x22000000;
    packet[2] = xy;
    z = 0xffff & g_playerHandPositionZ;
    packet[5] = 0x200000;
    packet[0] = 0x4000;
    packet[4] = 0x20000 | z;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x8010A278 */
void AquaBlasterSpray_SprayWhileHeld(Effect *self, struct AquaBlasterSprayData *data,
                                     struct AquaBlasterTrailData *trail)
{
    Player *player = &g_player;
    int cost;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    if ((player->buttonsHeld & player->specialWeaponButton) != 0 &&
        (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
        cost = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= cost;
        if (player->specialWeaponEnergy < cost) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
        } else {
            trail->origin.x = player->partPositions[4].x >> g_mapScaleShift;
            trail->origin.y = player->partPositions[4].y >> g_mapScaleShift;
            trail->origin.z = player->partPositions[4].z >> g_mapScaleShift;
            player->specialWeaponFiring = 1;
            UpdatePlayerWeaponTrailHits(self, data, trail);
            if (--data->trailTimer == 0) {
                PlaySoundAtPlayer(SOUND_AQUA_BLASTER_SPRAY);
                data->trailTimer = 20;
            }
            return;
        }
    }
    UpdatePlayerWeaponTrailHits(self, data, trail);
    PlaySoundAtPlayer(SOUND_AQUA_BLASTER_STOP);
    self->state++;
}

/* 0x8010A520 */
void AddUnitHitSphereScaled(Effect *self, PlayerWeaponData *data)
{
    ShortVector center;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &self->hit, (uint32_t)self->index << 24 | HIT_RECORD_CONTACT_POINT | 0x200008,
                 (data->attack << 2) | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A490 */
int SpreadBusterShot_Fly(Effect *self, PlayerWeaponData *data)
{
    int mapHit;
    int i;
    if ((self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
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
    EFFECT_DATA(self)->facing.previous = EFFECT_DATA(self)->facing.current;
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            mapHit = TestEntityMapCollision(self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        AddDoubleGlowSprites(self, data);
        return 0;
    }
    return 3;
}

/* 0x8010A608 */
void UpdatePlayerWeaponTrailHits(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *trail)
{
    Player *player = &g_player;
    uint32_t *packet;
    EntityPosition pointPosition;
    EntityPosition hand;
    PaddedShortVector point;
    EntityRotation nextAngles;
    EntityRotation angles;
    int collisionGroup;
    int i;
    int j;
    uint32_t hit;
    Unit *spark;
    uint16_t texU;
    uint16_t texRight;
    EffectSprite *flame;
    EffectPacket *glow;

    packet = g_nextEffectPacket;
    if (data->trailLength < 16) {
        data->trailLength++;
    }
    hand.x.value = player->partPositions[4].x * 0x10000;
    nextAngles.roll = 0;
    angles.roll = 0;
    hand.y.value = player->partPositions[4].y * 0x10000;
    hand.z.value = player->partPositions[4].z * 0x10000;
    collisionGroup = GetEntityCollisionGroup(self->index);
    for (i = 0; i < data->trailLength; i++) {
        if (i != 0) {
            nextAngles.pitch = trail->pitch[i];
            nextAngles.heading = trail->heading[i];
            self->velocity.y += i << 2;
            self->velocity.z -= i << 4;
            MoveShortPositionByRotation(&point.x, &angles, 0, 0, self->velocity.z);
            point.y += self->velocity.y >> 4;
            data->points[i] = point;
            trail->pitch[i] = angles.pitch;
            trail->heading[i] = angles.heading;
            pointPosition.x.value = data->points[i].x * 0x10000;
            pointPosition.y.value = data->points[i].y * 0x10000;
            pointPosition.z.value = data->points[i].z * 0x10000;
            *(uint32_t *)&angles = *(uint32_t *)&nextAngles;
            hit = trail->hits[i].flags & (HIT_BODY | HIT_ARMOR);
            if (hit != 0 || TestLineMapCollision(&pointPosition, &hand, self->collisionShape, collisionGroup) < 0) {
                spark = CreateCommonUnit();
                if (spark != 0) {
                    spark->flags = 3;
                    spark->type = 0;
                    spark->variant = 9;
                    spark->position.x = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].x;
                    spark->position.y = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].y;
                    spark->position.z = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].z;
                    spark->spawn.values.spawnValue = i * 6 + 12;
                }
                if (hit != 0) {
                    data->trailLength = i;
                } else {
                    data->trailLength = i - 1;
                }
                for (j = i; j < 16; j++) {
                    trail->hits[j].flags = 0;
                }
                break;
            }
        } else {
            point = trail->origin;
            memcpy(&angles, &player->rotation, sizeof(uint32_t));
            self->velocity.y = -64;
            self->velocity.z = -288;
            MoveShortPositionByRotation(&point.x, &angles, 0, 0, -288);
            point.y += self->velocity.y >> 4;
            data->points[0] = point;
            trail->pitch[0] = angles.pitch;
            trail->heading[0] = angles.heading;
        }
        if (i >= data->age) {
            flame = (EffectSprite *)packet;
            FIEffectPlace(flame, i, 0); /* frame interpolation */
            flame->colorCode = 0x2e404030 - i * 0x40403;
            flame->sizeAngle = i * 10;
            texU = ((g_frameCounter + i) & 3) << 5;
            flame->xy = *(uint32_t *)&point;
            flame->z = *(uint16_t *)&point.z;
            texRight = texU + 0x1f;
            flame->uv0Clut = texU | 0x7c12e000;
            flame->x3y3 = 0;
            flame->uv1Tpage = texRight | 0x2fe000;
            flame->uv2 = texU | 0xff00;
            flame->uv3 = texRight | 0xff00;
            packet += 10;
            glow = (EffectPacket *)packet;
            FIEffectPlace(glow, i, 0); /* frame interpolation */
            glow->c = 0xf0c0c0b0 - i * 0xc0c0b;
            glow->xy = *(uint32_t *)&point;
            glow->mode = 0x22000000;
            glow->z = *(uint16_t *)&point.z | 0x20000;
            glow->tex = (i * 6 + 12) << 16;
            glow->tag = 0x4000;
            packet += 6;
            AddHitSphere(&point.x, &trail->hits[i],
                         ((uint32_t)self->index << 24) | HIT_CLASS_PLAYER_ATTACK | ((i * 6 + 12) >> 2),
                         data->attack | HIT_WATER);
            trail->hits[i].flags = 0;
            trail->hits[i].x = player->partPositions[4].x;
            trail->hits[i].z = player->partPositions[4].z;
        }
    }
    g_nextEffectPacket = packet;
}

/* 0x8010A274 */
void UpdatePlayerWeaponHitCapsule(Effect *self, BladeArmBeamData *data)
{
    Player *player = &g_player;
    EntityRotation *aim;
    LongVector step;
    EntityPosition from;
    EntityPosition to;
    CapsulePoint capsuleStart;
    CapsulePoint capsuleEnd;
    uint32_t i;
    int collisionGroup, mapHit, radius;
    Unit *spark;

    aim = &data->angles;
    aim->pitch = player->rotation.pitch;
    data->angles.heading = player->rotation.heading;
    data->angles.roll = 0;
    step = RotateVectorYXZ(aim, 0, 0, -1280);
    data->end.x = (step.x >> 16) + player->partPositions[4].x;
    data->end.y = (step.y >> 16) + player->partPositions[4].y;
    data->end.z = (step.z >> 16) + player->partPositions[4].z;
    if (data->enabled != 0) {
        from.x.value = player->partPositions[4].x * 65536;
        from.y.value = player->partPositions[4].y * 65536;
        from.z.value = player->partPositions[4].z * 65536;
        step = RotateVectorYXZ(aim, 0, 0, -4096);
        collisionGroup = GetEntityCollisionGroup(self->index);
        for (i = 0; i < data->count; i++) {
            to.x.value = from.x.value + step.x;
            to.y.value = from.y.value + step.y;
            to.z.value = from.z.value + step.z;
            mapHit = TestLineMapCollision(&to, &from, self->collisionShape, collisionGroup);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->damageFlags);
                spark = CreateCommonUnit();
                if (spark != 0) {
                    spark->flags = 1;
                    spark->type = 9;
                    spark->spawnFlags |= 5;
                    spark->variant = 0;
                    spark->position.x = to.x.parts.units;
                    spark->position.y = to.y.parts.units;
                    spark->position.z = to.z.parts.units;
                    spark->spawn.settings.spawnSetting = ((uint8_t)data->size + 4) * 4;
                    FINewestFlash(self, spark); /* frame interpolation */
                }
                break;
            }
            from = to;
        }
        data->segments = i + 1;
        capsuleStart = data->end;
        for (i = 0; i < data->segments; i++) {
            capsuleEnd.x = capsuleStart.x + ((step.x >> 16) * 4) / 5;
            capsuleEnd.y = capsuleStart.y + ((step.y >> 16) * 4) / 5;
            capsuleEnd.z = capsuleStart.z + ((step.z >> 16) * 4) / 5;
            radius = (data->size * 8 + 32) >> 2;
            AddHitCapsule(&capsuleStart.x, radius, &capsuleEnd.x, radius, &self->hit,
                          ((uint32_t)self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x201000),
                          data->damageFlags | (HIT_HEAVY | HIT_FROM_PLAYER));
            capsuleStart.x += step.x >> 16;
            capsuleStart.y += step.y >> 16;
            capsuleStart.z += step.z >> 16;
        }
        self->hit.flags = 0;
        self->hit.x = data->end.x;
        self->hit.z = data->end.z;
    }
}

/* 0x8010A278 */
uint32_t HunterSeekerMissile_SeekLockedTarget(Effect *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int timeLeft;
    int flash;
    short speed;
    EntityBody *target;
    Model *model;
    if ((self->hit.flags & HIT_BODY) != 0) {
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
    if (data->counter != 0) {
        data->counter--;
    }
    target = (EntityBody *)player->lockOnTarget;
    if (target != 0 && player->lockOnBlocked == 0) {
        self->aimOffset.x = player->lockOnAimPoint.x - target->position.components.x.parts.units;
        self->aimOffset.y = player->lockOnAimPoint.y - target->position.components.y.parts.units;
        self->aimOffset.z = player->lockOnAimPoint.z - target->position.components.z.parts.units;
        if (SteerTowardTarget(self, target, 32, 2) != 0 && data->counter == 0) {
            model = CreateCommonModel();
            if (model != 0) {
                model->flags = 1;
                model->type = 0x18;
                model->spawnFlags |= 5;
                model->position.coordinates = self->position.coordinates;
                COPY_FACING(model->rotation, self->rotation);
                data->counter = 8;
            }
        }
    }
    self->tint = ENTITY_TINT_NORMAL;
    timeLeft = --data->range;
    if (timeLeft != 0) {
        flash = 0;
        if (timeLeft < 32) {
            flash = timeLeft & 1;
        } else if (timeLeft < 64) {
            if ((timeLeft & 2) != 0) {
                flash = 1;
            }
        } else if (timeLeft < 96) {
            if ((timeLeft & 4) != 0) {
                flash = 1;
            }
        }
        if (flash != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_HUNTER_SEEKER_BLINK, &self->position.coordinates);
        }
        if (self->velocity.z != 0) {
            speed = self->velocity.z + 32;
            self->velocity.z = speed;
            if (speed > 0) {
                self->velocity.z = 0;
            } else {
                MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, speed);
            }
        }
        if (TestEntityMapCollision((EntityBody *)self) < 0) {
            MoveEntityWithMapCollision((EntityBody *)self);
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 1;
}

/* 0x8010A638 */
void AddUnitHitCapsule(Effect *self, PlayerWeaponData *data)
{
    ShortVector capsuleStart;
    ShortVector capsuleEnd;

    capsuleStart.x = self->position.components.x.parts.units + data->work.link->position.x;
    capsuleStart.y = self->position.components.y.parts.units + data->work.link->position.y;
    capsuleStart.z = self->position.components.z.parts.units + data->work.link->position.z;
    capsuleEnd.x = self->previousPosition.x.parts.units + data->work.link->position.x;
    capsuleEnd.y = self->previousPosition.y.parts.units + data->work.link->position.y;
    capsuleEnd.z = self->previousPosition.z.parts.units + data->work.link->position.z;
    AddHitCapsule(&capsuleStart.x, 8, &capsuleEnd.x, 8, &self->hit,
                  (uint32_t)self->index << 24 | HIT_RECORD_CONTACT_POINT | 0x201000, data->attack | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A234 */
void ShiningLaserEffect_FadeOut(Effect *self, BladeArmBeamData *data)
{
    if (data->age != 0) {
        UpdatePlayerWeaponHitCapsule(self, data);
        return;
    }
    RemoveEffect(self);
}

/* 0x8010A004 */
void UpdateMachineGunArmShot(Effect *self)
{
    PlayerWeaponData *weaponData;
    int result;

    weaponData = (PlayerWeaponData *)&self->data;
    if (self->target != 0 && *(signed char *)self->target == 0) {
        self->target = 0;
    }
    result = g_machineGunArmShotStates[self->state](self, weaponData);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            AddUnitHitCapsule(self, weaponData);
            return;
        case 1:
            SpawnAnimatedSpriteAtLinkOffset(self, weaponData, 0);
            RemoveEffectAndUnit(self, weaponData);
            return;
        case 2:
            AddUnitHitCapsule(self, weaponData);
            SpawnMachineGunArmHitBurstAtLinkOffset(self, weaponData, 0);
            RemoveEffectAndUnit(self, weaponData);
            return;
        case 3:
            RemoveEffectAndUnit(self, weaponData);
    }
}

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

/* 0x8010A160 */
void ShiningLaserEffect_FireWhileHeld(Effect *self, BladeArmBeamData *data)
{
    Player *player = &g_player;
    int cost;
    if ((short)(player->buttonsHeld & player->specialWeaponButton) != 0 &&
        (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
        if (data->enabled != 0) {
            if ((signed char)player->weaponLevels[player->currentSpecialWeapon][1] >= 3) {
                player->specialWeaponFiring = 1;
            } else {
                cost = player->specialWeaponShotCost;
                player->specialWeaponEnergy -= cost;
                if (player->specialWeaponEnergy < cost) {
                    player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
                    self->state++;
                } else {
                    player->specialWeaponFiring = 1;
                }
            }
        }
    } else {
        self->state++;
    }
    UpdatePlayerWeaponHitCapsule(self, data);
}

/* 0x8010A8B4 */
void DestroyUnitEffect(struct Effect *self, struct PlayerWeaponData *unusedState)
{
    RemoveEffect(self);
}
