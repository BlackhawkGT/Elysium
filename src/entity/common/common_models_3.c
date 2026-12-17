#include "reflector_spark.h"
#include "frame_counter.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "entity_allocators.h"

#include "ps1_libc.h"
#include "animated_sprites.h"
#include "effect_functions.h"
#include "common_model_functions.h"
#include "pickup_geometry.h"
#include "player_status_spark_work.h"
#include "player_status_trail_work.h"
#include "smoke_ribbon_trail.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "colors.h"
#include "common_entity_dispatchers.h"
#include "common_model_work_views.h"
#include "common_unit_work.h"
#include "crusher_blast_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "explosion_work.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "main_resource_table_flags.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "models_props.h"
#include "packet_tags.h"
#include "pickup_tables.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "render_data.h"
#include "runtime_effect_tables.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "shield_arm_burst_work.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "player.h"
#include "entity_dispatch.h"
#include "drill_arm_spin_work.h"
#include "scaled_sprite.h"
#include "spread_buster_spark.h"
#include "aqua_blaster_stream.h"
#include "shield_arm_burst_functions.h"
#include "machine_gun_shell_casing_states.h"
#include "shield_arm_shield.h"
#include "color_burst_size_work.h"
#include "audio_state.h"
#include "drill_bon.h"
#include "scene_entity_functions.h"
#include "double_doors.h"
#include "gameplay_state_views.h"
#include "rubble_chunk.h"
#include "stage_data.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "effect_sprite.h"
#include "sky_effects.h"
#include "libgpu.h"
#include "rotating_ice_blade_functions.h"
#include <INLINE_C.H>
#include "gameplay_state.h"
#include "libgte.h"
#include "model_part_transform_views.h"
#include "broken_map_piece.h"
#include "map_piece.h"
#include "map_streams.h"
#include "geetz_wingtip_trail_states.h"
#include "world_map_marker_data.h"
#include "hyper_shell_trail.h"
#include "screen_fade_tasks.h"
#include "effect_light.h"

/* 0x8010B0DC */
void QueueScaledEffectSprite(register EntityBody *self, register PlayerWeaponData *data, int scaleShift)
{
    uint32_t *packet;
    uint32_t color;
    int width;
    if (scaleShift != 0) {
        width = ((uint32_t)data->level << (scaleShift + 2)) + 64;
    } else {
        width = (uint32_t)data->level * 8 + 32;
    }
    packet = g_nextEffectPacket;
    color = g_scaledSpriteColors[data->level >> 1];
    packet[3] = 0x22000000;
    packet[1] = color | 0xf0000000;
    packet[2] =
        (uint16_t)self->position.components.x.parts.units | (int32_t)self->position.components.y.parts.units * 0x10000;
    packet[4] = (uint16_t)self->position.components.z.parts.units | 0x20000;
    packet[5] = width << 16;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

void AddScaledSprite(register EntityBody *self, register PlayerWeaponData *data, int scaleShift)
{
    uint32_t *packet;
    uint32_t color;
    int width;
    if (scaleShift != 0) {
        width = ((uint32_t)data->level << (scaleShift + 2)) + 64;
    } else {
        width = (uint32_t)data->level * 8 + 32;
    }
    packet = g_nextEffectPacket;
    color = g_pl00r0fScaledSpriteColors[data->level >> 1];
    packet[3] = 0x22000000;
    packet[1] = color | 0xf0000000;
    packet[2] =
        (uint16_t)self->position.components.x.parts.units | (int32_t)self->position.components.y.parts.units * 0x10000;
    packet[4] = (uint16_t)self->position.components.z.parts.units | 0x20000;
    packet[5] = width << 16;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x8010A4E8 */
void DrillArmSpin_Init(Model *self, DrillArmSpinWork *data)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->size = 1;
    data->owner = self->spawn.owner;
    DrawDrillArmSpin(self, data);
    self->state++;
}

/* 0x8010A53C */
void DrillArmSpin_GrowWhileFiring(Model *self, DrillArmSpinWork *data)
{
    Player *player = &g_player;
    if (data->size < 16) {
        data->size += 2;
    }
    if (player->specialWeaponFiring == 0) {
        self->state++;
    }
    DrawDrillArmSpin(self, data);
}

/* 0x8010A59C */
void DrillArmSpin_ShrinkAndRemove(Model *self, DrillArmSpinWork *data)
{
    data->size--;
    if (data->size != 0) {
        DrawDrillArmSpin(self, data);
        return;
    }
    RemoveModel(self);
}

/* 0x800D2678 */
void HyperShellTrail_Init(Model *self, HyperShellTrail *trail)
{
    uint16_t z;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    trail->head = 0;
    trail->count = 0;
    trail->pt[0].x = self->spawn.owner->position.components.x.parts.units;
    trail->pt[0].y = self->spawn.owner->position.components.y.parts.units;
    z = (uint16_t)self->spawn.owner->position.components.z.parts.units;
    trail->pt[0].t = 0;
    trail->pt[0].z = z;
    ++self->state;
}

/* 0x800D26E8 */
void HyperShellTrail_FollowShell(Model *self, HyperShellTrail *trail)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int i;
    int remaining;
    int age;
    uint16_t newHead;
    uint32_t u;
    uint32_t v;
    uint32_t firstUv;
    uint32_t color;
    EntityBody *owner;
    EffectSprite *packet;

    trail->count++;
    if (trail->count > 8) {
        trail->count = 8;
    }
    if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
        for (i = 0; i < trail->count; i++) {
            trail->pt[i].x += self->position.components.x.parts.units;
            trail->pt[i].z += self->position.components.z.parts.units;
        }
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = 0;
        self->position.components.z.value = 0;
    }
    for (i = 0; i < trail->count; i++) {
        owner = self->spawn.owner;
        MoveShortPositionByRotation(&trail->pt[i].x, &owner->rotation, owner->velocity.x, 0, owner->velocity.z);
    }
    color = 0x2effffff;
    newHead = (trail->head + 1) & 7;
    trail->head = newHead;
    i = newHead;
    trail->pt[i].x = self->spawn.owner->position.components.x.parts.units;
    trail->pt[i].y = self->spawn.owner->position.components.y.parts.units;
    trail->pt[i].z = self->spawn.owner->position.components.z.parts.units;
    trail->pt[i].t = 0;
    i = trail->head;
    packet = (EffectSprite *)g_nextEffectPacket;
    for (remaining = trail->count - 1; remaining > 0; remaining--) {
        age = trail->pt[i].t++;
        v = (age > 3) * 0x30;
        packet[0].colorCode = 0x2e3f0000;
        u = (age & 3) * 0x30;
        packet[0].xy = *(uint32_t *)&trail->pt[i].x;
        packet[0].z = (uint16_t)trail->pt[i].z;
        firstUv = (v << 8 | (ANIMATED_SPRITE_PALETTE_BITS << 8)) | u;
        packet[0].uv0Clut = firstUv;
        packet[0].uv1Tpage = ((v << 8) | 0x4e0000) | (u + 0x2f);
        packet[0].uv2 = (((v + 0x2f) << 8) | u);
        packet[0].uv3 = (((v + 0x2f) << 8) | (u + 0x2f));
        packet[0].x3y3 = 0;
        packet[0].sizeAngle = (uint32_t)(*(volatile uint16_t *)&g_frameCounter) << 26 | ((age >> 2) + 64);
        packet[1].colorCode = color;
        packet[1].xy = *(uint32_t *)&trail->pt[i].x;
        packet[1].z = (uint16_t)trail->pt[i].z;
        packet[1].uv0Clut = firstUv;
        packet[1].uv1Tpage = ((v << 8) | 0x6e0000) | (u + 0x2f);
        packet[1].uv2 = (((v + 0x2f) << 8) | u);
        packet[1].uv3 = (((v + 0x2f) << 8) | (u + 0x2f));
        packet[1].sizeAngle = (uint32_t)(*(volatile uint16_t *)&g_frameCounter) << 26 | ((age >> 2) + 64);
        packet[1].x3y3 = 0;
        FIEffectPlacePair(packet, 10, 2 * i, 0); /* frame interpolation */
        packet += 2;
        color -= 0x202020;
        i = (i - 1) & 7;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800D2A0C */
void InitTrailFromOwner(Model *self, GeetzWingtipTrailWork *trail)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    trail->head = 0;
    trail->count = 0;
    trail->x[0] = (uint16_t)self->spawn.owner->position.components.x.parts.units;
    trail->y[0] = (uint16_t)self->spawn.owner->position.components.y.parts.units;
    trail->z[0] = (uint16_t)self->spawn.owner->position.components.z.parts.units;
    ++self->state;
}

/* 0x800D44DC */
void RubbleChunk_FlyAfterThrow(Model *self)
{
    uint16_t center[4];
    RubbleChunkData *data = (RubbleChunkData *)&self->data;
    if (data->hit.flags & HIT_BODY) {
        data->heading += ANGLE_180;
        self->life = 65535;
        self->velocity.z >>= 1;
    }
    self->rotation.pitch += self->pitchSpeed;
    if (MoveAndBounceRubbleChunk(self, data->heading)) {
        if (!self->phase) {
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, self->velocity.y, self->velocity.z);
            ENTITY_START_PHASE(self, 1);
        } else {
            self->airborne = 0;
            self->state = 1;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            self->life = 65535;
        }
    }
    RubbleChunk_MoveAndBounce(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    if (self->life >= 0) {
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units;
        center[2] = self->position.components.z.parts.units;
        AddHitSphere(center, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x200010),
                     HIT_FROM_PLAYER | 8);
    }
}

/* 0x800D4394 */
void RubbleChunk_CarryUntilThrown(Model *self)
{
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    int release;
    short *carryPosition;
    /* Dead code - filled in below, but the value is never read. */
    EntityRotation throwRotation;
    LongVector throwVector;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    carryPosition = g_rubbleChunkCarryPositions[data->size];
    PlaceLiftedEntity((EntityBody *)self, carryPosition[0], carryPosition[1], carryPosition[2]);
    data->status |= RUBBLE_CHUNK_CARRIED;
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVector, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwVector.y;
            self->velocity.z = throwVector.z;
        } else {
            self->life = -1;
            self->velocity.y = -512;
            self->velocity.z = -256;
        }
        self->rotation.heading = g_playerHeadingUnsigned;
        data->heading = g_playerHeadingUnsigned;
        data->hit.flags = 0;
        self->airborne = 1;
        throwRotation.pitch = 0;
        throwRotation.heading = data->heading;
        throwRotation.roll = 0;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.roll = (NEXT_RANDOM2() & 0x1ff) + 256;
        RubbleChunk_FlyAfterThrow(self);
    }
}

/* 0x800D3A78 */
void ExplosionCluster_Init(Model *self, ExplosionClusterWork *data)
{
    unsigned int i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 0; i < 4; ++i) {
        data->framesLeft[i] = 0;
    }
    data->timeLeft = self->spawn.values.spawnValue2;
    data->activeCount = 0;
    self->step = 0;
    ++self->state;
}

/* 0x8010AB24 */
void DrawMachineGunShellCasing(Model *self, EffectModelData *data)
{
    int *packet = g_nextEffectPacket;
    unsigned z;
    int count, angle;
    packet[1] = 0x2c808080;
    packet[2] = (uint16_t)self->position.components.x.parts.units |
                ((uint32_t)(int32_t)self->position.components.y.parts.units << 16);
    z = (uint16_t)self->position.components.z.parts.units;
    packet[4] = z;
    packet[3] = 0x7d90a0c0;
    packet[5] = 0x002fa0c8;
    packet[7] = 0xa8c0;
    packet[9] = 0xa8c8;
    count = data->extra.rimblemenjiCore.targetX;
    angle = data->extra.rimblemenjiCore.targetY;
    packet[8] = 0;
    packet[6] = ((uint32_t)(count * 1536 + angle) << 16) | 6;
    g_nextEffectPacket += 10;
}

/* 0x800D62B4 */
void PlayerStatusSparks_FadeOut(Model *self, PlayerStatusSparkWork *data)
{
    Player *player = &g_player;
    data->n -= 2;
    if (data->n < 0 || (player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
        player->status &= (PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_FREEZING_EFFECT_SHOWN |
                           PLAYER_BURNING_EFFECT_SHOWN | PLAYER_WEAKENED_EFFECT_SHOWN);
        player->eyeFrame = 0;
        player->mouthFrame = 0;
        RemoveModel(self);
    } else {
        DrawPlayerStatusSparks(self, data);
    }
}

/* 0x800D4358 */
void RubbleChunk_RunCarriedStep(Model *self)
{
    ENTITY_HANDLER(self, g_rubbleChunkCarriedSteps, step)(self);
}

/* 0x800D3078 */
void UpdateExplosion(Model *self)
{
    g_explosionStates[self->state](self, (ExplosionWork *)&self->model);
}

/* 0x800D5230 */
void UpdateHitSparks(Model *self)
{
    g_hitSparksStates[self->state](self, COMMON_MODEL_WORK_DATA(self)->hitSparks.work);
}

/* 0x800D4238 */
void RubbleChunk_BounceToRest(Model *self)
{
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    self->rotation.pitch += self->pitchSpeed;
    if (MoveAndBounceRubbleChunk(self, data->heading)) {
        if (!self->phase) {
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, self->velocity.y, self->velocity.z);
            ENTITY_START_PHASE(self, 1);
            return;
        }
        self->airborne = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

extern void (*g_hyperShellTrailStates[])(Model *self, HyperShellTrail *trail);

/* 0x800D2614 */
/* The trail's own data starts at mapCollision and runs past it. */
void UpdateHyperShellTrail(Model *self)
{
    void *trail = (uint8_t *)self + offsetof(Model, mapCollision);
    if (*(signed char *)self->spawn.owner) {
        g_hyperShellTrailStates[self->state](self, trail);
        return;
    }
    RemoveModel(self);
}

/* 0x8010AB74 */
void ShieldArmBurst_Init(Model *self, ShieldArmBurstWork *data)
{
    short size;
    signed char power;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->hit.flags = 0;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    /* Twice the signed setting, plus 4. */
    data->attack = ((int16_t)(self->spawn.settings.spawnSetting << 8) >> 7) + 4;
    size = (signed char)self->spawn.settings.spawnSetting * 12 + 128;
    data->targetSize = size;
    data->size = size >> 2;
    power = (signed char)self->spawn.settings.spawnSetting;
    data->totalSteps = (short)power;
    data->remainingSteps = (short)power;
    self->collisionShape = &g_shieldArmBurstBox;
    self->entityCollision = 0;
    DrawShieldArmBurst(self, data);
    PlaySoundAtPlayer(SOUND_SHIELD_ARM_BURST);
    self->state++;
}

/* 0x800D30B4 */
void Explosion_Init(Model *self, ExplosionWork *data)
{
    unsigned look;
    unsigned i;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (!(self->variant & 0x10)) {
        StartCameraShakeAt(8192, 768, 256, 7168, (struct EntityPosition *)&self->position);
        StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, (struct EntityPosition *)&self->position);
    }
    if (!(self->variant & 0x20)) {
        if (self->variant & 1)
            PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
        else
            PlaySoundAt(SOUND_EXPLOSION, &self->position.coordinates);
    }
    for (i = 0; i < 4; i++) {
        data->framesLeft[i] = 0;
    }
    look = (self->variant >> 1) & 1;
    data->brightness = 12;
    data->texture = (uint8_t *)g_explosionTextures + look * 12;
    {
        int size = (uint16_t)self->spawn.values.spawnValue;
        int scale = 3;
        DrawExplosion(self, data, (size * scale) >> 5);
    }
    self->collisionShape = (CollisionShape *)&self->matrix;
    ++self->state;
}

/* 0x800D1180 */
void CollectPickup(Model *self, DroppedPickupData *data)
{
    Player *player = &g_player;
    int difficultyScale;
    self->position.components.x.value = player->position.components.x.value;
    self->position.components.y.value = player->position.components.y.value - 0xb00000u;
    self->position.components.z.value = player->position.components.z.value;
    switch (self->step) {
        case 0:
            difficultyScale = GetCommonModelDifficultyValue();
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    AddZenny(g_pickupZennyAmounts[(signed char)self->spawn.settings.spawnSetting2] * difficultyScale >>
                             4);
                    PlaySoundAt(SOUND_ZENNY_PICKUP, &self->position.coordinates);
                    break;
                case 1:
                    AdjustSpecialWeaponReserve(
                        player, g_pickupWeaponEnergyAmounts[(signed char)self->spawn.settings.spawnSetting2] *
                                        difficultyScale >>
                                    4);
                    PlaySoundAt(SOUND_ENERGY_PICKUP, &self->position.coordinates);
                    break;
                case 2:
                    AddEntityLife(
                        player,
                        g_pickupLifeAmounts[(signed char)self->spawn.settings.spawnSetting2] * difficultyScale >> 4);
                    PlaySoundAt(SOUND_ENERGY_PICKUP, &self->position.coordinates);
                    break;
            }
            self->phase = 8;
            ++self->step;
            data->riseSpeed = (signed char)data->riseSpeed * 3 >> 2;
            break;
        case 1:
            if (--self->phase) {
                data->bobOffset -= 8;
                data->height += 256;
                data->spinAngle = 0;
                return;
            }
            RemoveModel(self);
            return;
    }
}

/* 0x800D14D0 */
int GetCommonModelDifficultyValue(void)
{
    uint8_t difficulty = g_difficulty;
    if (!difficulty) {
        return 64;
    }
    if (difficulty == 4) {
        return 8;
    }
    return 16;
}

/* 0x800D42CC */
void RubbleChunk_LieStill(Model *self)
{
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    if (self->phase == 0) {
        if (self->life >= 0) {
            if (data->stopped == 0) {
                data->timer = 120;
            }
        } else {
            data->timer = 30;
        }
        data->stopped = 1;
        ENTITY_START_PHASE(self, 1);
        self->rotation.pitch &= 0x800;
        self->rotation.roll &= 0x800;
    }
    if ((data->flags & 4) != 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
        self->velocity.x = 0;
        self->velocity.z = 0;
    }
}

/* 0x800D29A8 */
void UpdateSmokeRibbonTrail(Model *self)
{
    g_smokeRibbonTrailStates[self->state](self, &SMOKE_RIBBON_TRAIL_DATA(self)->trail.work);
    if (!*(signed char *)self->spawn.owner)
        RemoveModel(self);
}

/* 0x800D53C0 */
void HitSparks_DrawUntilTimeUp(Model *self, uint8_t *sparks)
{
    if (self->phase) {
        --self->phase;
        DrawHitSparks(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* 0x800D1660 */
void SwingingDoor_Swing(Model *self)
{
    Player *player = &g_player;
    uint8_t step;
    short openAngle;
    uint32_t heading;
    EntityPosition target;
    step = self->step;
    switch (step) {
        case 0:
            break;
        case 1:
            if (self->phase == 0) {
                PlaySoundAt(SOUND_SWINGING_DOOR_OPEN, 0);
                self->phase++;
            }
            target.x.value = ((int)player->partPositions[4].x * 65536) >> g_mapScaleShift;
            target.y.value = ((int)player->partPositions[4].y * 65536) >> g_mapScaleShift;
            target.z.value = ((int)player->partPositions[4].z * 65536) >> g_mapScaleShift;
            heading = GetHeadingTo(&self->position.coordinates, &target);
            openAngle = 960 - ((uint16_t)heading & 0x3ff);
            if (openAngle > SWINGING_DOOR_DATA(self)->openAngle) {
                SWINGING_DOOR_DATA(self)->openAngle = openAngle;
                self->rotation.heading = SWINGING_DOOR_DATA(self)->closedHeading - openAngle & ANGLE_MASK;
            }
            break;
        case 2:
            self->turnSpeed += self->turnAcceleration;
            SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
            if (SWINGING_DOOR_DATA(self)->openAngle < 0) {
                SWINGING_DOOR_DATA(self)->openAngle = 0;
                if (self->subPhase == 0) {
                    self->turnSpeed = -(self->turnSpeed >> 1);
                    self->turnAcceleration = (int16_t)self->turnAcceleration * 7;
                    PlaySoundAt(SOUND_SWINGING_DOOR_SHUT, 0);
                    self->subPhase++;
                } else {
                    self->step = 0;
                }
            }
            self->rotation.heading =
                SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
            break;
        case 3:
            self->turnSpeed += self->turnAcceleration;
            SWINGING_DOOR_DATA(self)->openAngle += self->turnSpeed;
            self->rotation.heading =
                SWINGING_DOOR_DATA(self)->closedHeading - SWINGING_DOOR_DATA(self)->openAngle & ANGLE_MASK;
            if (self->turnSpeed < 0) {
                self->step = 2;
                self->turnSpeed = 0;
                *(int16_t *)&self->turnAcceleration = -3;
                return;
            }
            break;
    }
}

/* 0x800D4140 */
void RubbleChunk_RunStep(Model *self)
{
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    g_rubbleChunkSteps[self->step](self);
    if (self->flags & ENTITY_ACTIVE) {
        RubbleChunk_MoveAndBounce(self);
        if (self->life >= 0 && TryPlayerLiftEntity(self, 0)) {
            ENTITY_START_STATE(self, 2);
            self->airborne = 0;
            self->flags |= ENTITY_VISIBLE;
            return;
        }
    }
    if (data->stopped) {
        if (data->timer < 30)
            self->flags ^= ENTITY_VISIBLE;
        --data->timer;
        if (!data->timer)
            RemoveModel(self);
    }
}

/* 0x800D4834 */
void FlipUpDoor_Init(Model *self)
{
    short quarter;
    short dz;
    short dx;
    Player *player = &g_player;
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        self->state = 0;
        return;
    }
    quarter = (player->rotation.heading & ANGLE_MASK) >> 10;
    dx = g_flipUpDoorDirections[quarter + 1] * -208;
    dz = g_flipUpDoorDirections[quarter] * -208;
    self->position.components.x.parts.units += dx;
    self->position.components.y.parts.units -= 224;
    self->position.components.z.parts.units -= dz;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    SWINGING_DOOR_DATA(self)->openAngle = 0;
    ENTITY_START_STATE(self, 1);
    SWINGING_DOOR_DATA(self)->closedHeading = self->rotation.heading;
}

/* 0x800D3E68 */
void UpdateRubbleChunk(Model *self)
{
    short *shadowSize;
    RubbleChunkData *data = RUBBLE_CHUNK_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rubbleChunkStates[self->state](self);
    if ((self->flags & (ENTITY_ACTIVE | ENTITY_VISIBLE)) == (ENTITY_ACTIVE | ENTITY_VISIBLE)) {
        if ((data->status & RUBBLE_CHUNK_CARRIED) == 0) {
            shadowSize = g_rubbleChunkShadowSizes[data->size];
            AddShadow((struct EntityBody *)self, shadowSize[0], shadowSize[1], 0);
        }
        data->status &= ~RUBBLE_CHUNK_CARRIED;
    }
    if ((data->flags & 8) != 0)
        RemoveModel(self);
}

/* 0x8010AA44 */
void ReflectorArmBounceSpark_DrawUntilTimeUp(Model *self, ReflectorSpark *sparks)
{
    if (self->subPhase) {
        --self->subPhase;
        DrawReflectorArmBounceSpark(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* 0x8010AA84 */
void DrawReflectorArmBounceSpark(Model *self, ReflectorSpark *sparks)
{
    LongVector rotated;
    PaddedShortVector center;
    PaddedShortVector tip;
    ScreenPoint screen;
    uint32_t *packet;
    unsigned brightness;
    uint32_t colorCode;
    int t;
    int i;

    center.x = self->position.components.x.parts.units << g_mapScaleShift;
    center.y = self->position.components.y.parts.units << g_mapScaleShift;
    center.z = self->position.components.z.parts.units << g_mapScaleShift;
    if (TransformPlayerRenderVector(&center.x, &screen.x) >= 0 && IN_WIDE_RANGE(screen.x, 352, 1024) && /* widescreen */
        (uint16_t)(screen.y + 136) <= 1024) {
        packet = g_nextEffectPacket;
        brightness = (self->subPhase + 1) * 16;
        colorCode = 0xf0000000;
        GPU_PACKET_FIELD(packet, EffectLight, color) = (brightness << 16) | colorCode;
        GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, color) =
            brightness | ((brightness << 8) | colorCode) | (brightness << 16);
        GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, outerColor) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectLight, outerColor) = 0x22000000;
        GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, x) = *(uint32_t *)&center;
        GPU_PACKET_FIELD(packet, EffectLight, x) = *(uint32_t *)&center;
        GPU_PACKET_FIELD(packet, EffectLight, z) =
            GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, z) = *(uint16_t *)&center.z | 0x20000;
        GPU_PACKET_FIELD(packet, EffectLight, innerSize) = 0x800000;
        GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, innerSize) = 0x200000;
        GPU_PACKET_FIELD(packet + GPU_PACKET_WORDS(EffectLight), EffectLight, arcShape) = 0x4000;
        GPU_PACKET_FIELD(packet, EffectLight, arcShape) = 0x4000;
        packet += 2 * GPU_PACKET_WORDS(EffectLight);
        sparks = BounceSparksToTurn(sparks, (uint16_t)(screen.x + 0x160) <= 0x400); /* widescreen */
        for (i = 0; i < 12; i++) {
            t = (sparks[i].angles.pitch - ANGLE_270) & ANGLE_MASK;
            if ((t < 0 ? -t : t) > 32) {
                if (((sparks[i].angles.pitch + ANGLE_90) & ANGLE_MASK) > ANGLE_180) {
                    sparks[i].angles.pitch += 32;
                } else {
                    sparks[i].angles.pitch -= 32;
                }
            } else {
                sparks[i].angles.pitch = ANGLE_270;
            }
            rotated = RotateVectorYXZ(&sparks[i].angles, 0, 0, (9 - self->subPhase) * sparks[i].length * 2);
            tip.x = (rotated.x >> 16) + center.x;
            tip.y = center.y + (rotated.y >> 16);
            tip.z = (rotated.z >> 16) + center.z;
            GPU_PACKET_FIELD(packet, EffectLight, x) = *(uint32_t *)&tip;
            GPU_PACKET_FIELD(packet, EffectLight, color) =
                brightness | ((brightness << 8) | colorCode) | (brightness << 16);
            GPU_PACKET_FIELD(packet, EffectLight, outerColor) = 0x22000000;
            GPU_PACKET_FIELD(packet, EffectLight, z) = *(uint16_t *)&tip.z | 0x40000;
            GPU_PACKET_FIELD(packet, EffectLight, innerSize) = 0x40000;
            GPU_PACKET_FIELD(packet, EffectLight, arcShape) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectLight);
        }
        g_nextEffectPacket = packet;
    }
}

/* 0x8010AA34 */
void SpreadBusterSpark_DrawUntilTimeUp(Model *self, SparkSet *data)
{
    data->count--;
    if (data->count != 0) {
        DrawSpreadBusterSpark(self, (uint32_t *)data);
        return;
    }
    RemoveModel(self);
}

/* 0x8010ABDC */
void AquaBlasterStream_Init(Model *self, SparkTrail *data)
{
    int i;
    int initialLife = 1;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    for (i = 9; i >= 0; --i) {
        data->vel[i].w = initialLife;
    }
    data->n = 0;
    data->live = 0;
    DrawAquaBlasterStreamTrail(self, data, 0);
    self->state++;
}

/* 0x8010AC54 */
void AquaBlasterStream_FollowWhileFiring(Model *self, SparkTrail *data)
{
    if (g_specialWeaponFiring != 0) {
        DrawAquaBlasterStreamTrail(self, data, 0);
        return;
    }
    self->state++;
}

/* 0x8010AC98 */
void AquaBlasterStream_FadeOut(Model *self, SparkTrail *data)
{
    if (data->live != 0) {
        DrawAquaBlasterStreamTrail(self, data, 1);
        return;
    }
    RemoveModel(self);
}

/* 0x8010ACD8 */
void DrawAquaBlasterStreamTrail(Model *self, SparkTrail *sparks, int fading)
{
    Player *player = &g_player;
    int i;
    int depth;
    int spread;
    VECTOR velocity;
    SparkPoint from;
    SparkPoint to;
    DrawModeAndGouraudLineBlock *packet;
    uint32_t *layer;
    const EntityPosition *position;
    const EntityPosition *previousPosition;
    packet = (DrawModeAndGouraudLineBlock *)g_nextPacket;
    BeginFISpray(self); /* frame interpolation */
    if (fading == 0) {
        if (sparks->n < 10) {
            sparks->n++;
        }
        sparks->live = sparks->n;
    }
    for (i = 0; i < sparks->n; i++) {
        if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
            sparks->pos[i].x += self->position.components.x.parts.units;
            sparks->pos[i].y += self->position.components.y.parts.units;
            sparks->pos[i].z += self->position.components.z.parts.units;
        }
        if (--sparks->vel[i].w > 0) {
            from = sparks->pos[i];
            sparks->vel[i].y += 64;
            MoveShortPositionAtHeading(&sparks->pos[i].x, sparks->pos[i].w, sparks->vel[i].x, sparks->vel[i].y,
                                       sparks->vel[i].z);
            to = sparks->pos[i];
            AddFISprayStreak(i, (const int16_t *)&from, (const int16_t *)&to, sparks->vel[i].w); /* frame interpolation */
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3(&from, &to, &to);
            PRIM_RGBC(&packet->gouraudLine) = sparks->vel[i].w * 0x20101 + 0x52040202;
            PRIM_VERTEX_COLOR(&packet->gouraudLine, 1) = sparks->vel[i].w * 0x60603 + 0xC0C06;
            gte_rtpt_b();
            packet->mode.code[0] = 0xe1000220;
            packet->mode.code[1] = 0;
            packet->mode.tag = PACKET_TAG(&packet->gouraudLine, 2);
            gte_stsxy01(&packet->gouraudLine.x0, &packet->gouraudLine.x1);
            gte_stszotz(&depth);
            if (depth <= g_pointDrawDistance && depth >= 48) {
                layer = &g_orderingTable[depth];
                packet->gouraudLine.tag = *layer | 0x4000000;
                *layer = PACKET_ADDRESS(packet);
                packet++;
            }
        } else if (fading == 0) {
            NEXT_RANDOM2();
            spread = ((g_randomSeed >> 16) & 0x1ff) - 256;
            BuildOrientationFromVector(&velocity, 0, -256, -1280);
            sparks->pos[i] = *(SparkPoint *)&player->partPositions[4];
            sparks->pos[i].w = player->rotation.heading + spread;
            if (player->onEntity != 0) {
                position = &player->groundEntity->position.coordinates;
                previousPosition = &player->groundEntity->previousPosition;
            } else {
                position = &player->position.coordinates;
                previousPosition = &player->previousPosition;
            }
            velocity.x += ((((position->x.value - previousPosition->x.value) >> 12) *
                                g_sinCosPairs[sparks->pos[i].w & ANGLE_MASK][1] >>
                            12) -
                           (((position->z.value - previousPosition->z.value) >> 12) *
                                g_sinCosPairs[sparks->pos[i].w & ANGLE_MASK][0] >>
                            12)) /
                          2;
            velocity.z += ((((position->x.value - previousPosition->x.value) >> 12) *
                                g_sinCosPairs[sparks->pos[i].w & ANGLE_MASK][0] >>
                            12) -
                           (((position->z.value - previousPosition->z.value) >> 12) *
                                g_sinCosPairs[sparks->pos[i].w & ANGLE_MASK][1] >>
                            12)) /
                          2;
            sparks->vel[i].x = velocity.x;
            NEXT_RANDOM2();
            sparks->vel[i].y = velocity.y + ((g_randomSeed >> 8) & 0xff) - 128 + abs(spread >> 1);
            sparks->vel[i].z = velocity.z;
            sparks->vel[i].w = 10;
            MoveShortPositionAtHeading(&sparks->pos[i].x, sparks->pos[i].w, sparks->vel[i].x, sparks->vel[i].y,
                                       sparks->vel[i].z);
        } else if (sparks->vel[i].w == 0) {
            sparks->live--;
        }
    }
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    g_nextPacket = (uint32_t *)packet;
    EndFISpray(); /* frame interpolation */
}

/* 0x8010AC40 */
void ShieldArmBurst_ExpandAndHit(Model *self, ShieldArmBurstWork *data)
{
    data->remainingSteps--;
    if (data->remainingSteps != 0) {
        data->size = (short)((int)data->targetSize * (((int)data->totalSteps - (int)data->remainingSteps) + 1) >> 2);
        ShieldArmBurst_TestHits(self, data);
        DrawShieldArmBurst(self, data);
        return;
    }
    RemoveModel(self);
}

/* 0x8010A4AC */
void UpdateDrillArmSpin(Model *self)
{
    g_drillArmSpinStates[self->state](self, &((DrillArmSpinModel *)self)->spin.work);
}

/* 0x8010ABA0 */
void UpdateAquaBlasterStream(Model *self)
{
    g_aquaBlasterStreamStates[self->state](self, (SparkTrail *)&self->rotation);
}

/* 0x8010AB38 */
void UpdateShieldArmBurst(Model *self)
{
    g_shieldArmBurstStates[self->state](self, (ShieldArmBurstWork *)&self->matrix);
}

/* 0x8010A8C4 */
void UpdateMachineGunShellCasing(Model *self)
{
    g_machineGunShellCasingStates[self->state](self, EFFECT_MODEL_DATA(self));
}

/* 0x8010A8D4 */
void UpdateSpreadBusterSpark(Model *self)
{
    g_spreadBusterSparkStates[self->state](self, (SparkSet *)&self->mapCollision);
}

/* 0x8010A004 */
void UpdateShieldArmShield(Model *self)
{
    g_shieldArmShieldStates[self->state](self, (ShieldArmShieldWork *)&self->rotation);
}

/* 0x800D0A40 */
void SpawnColorBurstAtEntity(EntityBody *source, PlayerWeaponData *data, uint8_t variant)
{
    Unit *unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 1;
        unit->variant = variant;
        unit->spawnFlags |= 5;
        unit->position.x = source->position.components.x.parts.units;
        unit->position.y = source->position.components.y.parts.units;
        unit->position.z = source->position.components.z.parts.units;
        unit->spawn.values.spawnValue = (data->level << 4) + 128;
        unit->spawn.settings.spawnSetting3 = data->level;
    }
}

/* 0x800D0E98 */
void BouncePickupToRest(Model *self, DroppedPickupData *data)
{
    int magnitude;
    self->velocity.y += 48;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    PullPickupTowardPlayer(self, data);
    if (TestEntityMapCollision(self) < 0 &&
        ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((struct EntityBody *)self))) {
        magnitude = self->velocity.y;
        if (magnitude < 0)
            magnitude = -magnitude;
        if (magnitude > 64 || self->velocity.z > 16) {
            self->airborne = 1;
            self->velocity.y = -(self->velocity.y >> 1);
            self->velocity.z >>= 1;
        } else {
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->airborne = 0;
            ++self->state;
        }
    }
    DROPPED_PICKUP_GEOMETRY_DATA(data)->words.angleAndHeight =
        (uint32_t)(uint16_t)(data->lifetime << 8) | ((uint32_t)(int)self->rotation.heading << 16);
}

/* 0x800D61B0 */
void PlayerStatusSparks_SparkWhileNumb(Model *self, PlayerStatusSparkWork *data)
{
    int flashPhase;
    Player *player = &g_player;
    flashPhase = DrawPlayerStatusSparks(self, data);
    if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                           PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
        if (flashPhase == 0) {
            player->tint = COLOR_NEUTRAL;
        } else if (flashPhase == 1) {
            player->tint = 0xa0c0;
        } else {
            player->tint = 0xc0ff;
            PlaySoundAtPlayer(SOUND_PLAYER_STATUS_SPARKS);
        }
    }
    if (flashPhase == 2) {
        PlayerStatusSparks_DrawSparks(self, data);
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) == 0 && player->life >= 0 && player->action != 14 &&
        player->action != 15) {
        if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                               PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
            player->tint = COLOR_NEUTRAL;
        }
        self->state++;
    }
}

/* 0x800D4950 */
void FlipUpDoor_SwingUp(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    switch ((unsigned)self->step) {
        case 1:
            if (!self->phase) {
                PlaySoundAt(SOUND_MENU_CURSOR, 0);
                ++self->phase;
            }
            self->rotation.pitch -= 64;
            break;
    }
}

/* 0x800DCB3C */
int16_t g_pickupZennyAmounts[8] = { 10, 30, 50, 100, 300, 500, 1000, 0 };

/* 0x800DCB4C */
int16_t g_pickupWeaponEnergyAmounts[8] = { 16, 32, 48, 64, 128, 192, 256, 0 };

/* 0x800DCB5C */
int16_t g_pickupLifeAmounts[8] = { 4, 8, 16, 24, 32, 48, 64, 0 };

/* 0x800DCBDC */
uint32_t g_explosionTextures[9] = { 0xFF00FFFF, 0x7C10002F, 0x7CD1002F, 0xFFFFFF00, 0x7DD1002F,
                                    0x7DD1002F, 0x0020FFE0, 0x0020FFE0, 0x0020FFE0 };

/* 0x800DCC6C */
int16_t g_rubbleChunkShadowSizes[4][2] = { { 1, 256 }, { 104, 256 }, { 80, 384 }, { 96, 256 } };

/* 0x800DCD64 */
signed char g_flipUpDoorDirections[5] = { -1, 0, 1, 0, -1 };

/* 0x800DCD48 */
void (*g_rubbleChunkSteps[2])(struct Model *) = {
    RubbleChunk_BounceToRest,
    RubbleChunk_LieStill,
};

/* 0x800D3AC0 */
void ExplosionCluster_SpawnExplosions(Model *self, ExplosionClusterWork *data)
{
    Model *explosion;
    int timeLeft;
    int step = self->step;
    uint32_t i, seed, xRandom, yRandom, zRandom, sizeRandom;

    switch (step) {
        case 0:
            timeLeft = data->timeLeft;
            if (timeLeft) {
                if (timeLeft & 1) {
                    for (i = 0; i < 4; i++) {
                        if (!data->framesLeft[i]) {
                            data->framesLeft[i] = 8;
                            seed = g_randomSeed;
                            xRandom = NEXT_RANDOM_SEED2(seed);
                            g_randomSeed = xRandom;
                            data->points[i].components.x = ((uint32_t)self->position.coordinates.x.value >> 16) +
                                                           ((((xRandom & 0x1ff) - 256) * (uint32_t) *
                                                             (uint16_t *)&self->spawn.values.spawnValue) >>
                                                            8);
                            yRandom = NEXT_RANDOM_SEED2(xRandom);
                            g_randomSeed = yRandom;
                            data->points[i].components.y = ((uint32_t)self->position.coordinates.y.value >> 16) +
                                                           ((((yRandom & 0x1ff) - 256) * (uint32_t) *
                                                             (uint16_t *)&self->spawn.values.spawnValue) >>
                                                            8);
                            zRandom = NEXT_RANDOM_SEED2(yRandom);
                            g_randomSeed = zRandom;
                            data->points[i].components.z = ((((zRandom & 0x1ff) - 256) * (uint32_t) *
                                                             (uint16_t *)&self->spawn.values.spawnValue) >>
                                                            8) +
                                                           self->position.components.z.parts.units;
                            sizeRandom = NEXT_RANDOM_SEED2(zRandom);
                            data->points[i].components.size = (sizeRandom & 0x7f) + 64;
                            g_randomSeed = sizeRandom;
                            ++data->activeCount;
                            PlaySoundAtShortPosition(SOUND_SMALL_EXPLOSION, data->points[i].values);
                            break;
                        }
                    }
                }
                --data->timeLeft;
            } else
                ++self->step;
            break;
        case 1:
            if (self->variant & 1) {
                explosion = CreateCommonModel();
                if (explosion) {
                    explosion->flags = step;
                    explosion->type = 7;
                    explosion->variant = 0;
                    explosion->spawnFlags |= self->spawnFlags & 3;
                    explosion->position.coordinates = self->position.coordinates;
                    explosion->spawn.values.spawnValue = ((int)(uint16_t)self->spawn.values.spawnValue * 3) >> 1;
                    explosion->spawn.values.spawnValue2 = ((uint16_t)self->spawn.values.spawnValue >> 4) + 1;
                }
            }
            ++self->step;
        case 2:
            if (!data->activeCount) {
                RemoveModel(self);
                return;
            }
            break;
    }
    DrawAnimatedSprites(self, (AnimatedSpritesWork *)data);
}

/* 0x800D220C */
void SlidingDoubleDoorFixedWidth_Init(Model *self)
{
    Player *player = &g_player;
    short quarter;
    enum { HALF_WIDTH = 160 };
    int dx;
    int dz;
    uint8_t *variant = &self->variant;
    if (AttachEntityModelVariant(self, variant) == 0) {
        self->state = 0;
        return;
    }
    quarter = (player->rotation.heading & ANGLE_MASK) >> 10;
    if ((self->variant & 1) != 0) {
        dx = g_slidingDoubleDoorFixedWidthSines[quarter] * -HALF_WIDTH;
        dz = g_slidingDoubleDoorFixedWidthSines[quarter + 1] * -HALF_WIDTH;
    } else {
        dx = g_slidingDoubleDoorFixedWidthSines[quarter] * HALF_WIDTH;
        dz = g_slidingDoubleDoorFixedWidthSines[quarter + 1] * HALF_WIDTH;
    }
    self->position.components.x.parts.units += dx;
    self->position.components.z.parts.units += dz;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    self->state++;
}

/* 0x8010ACCC */
void ShieldArmBurst_TestHits(Model *self, ShieldArmBurstWork *data)
{
    struct {
        ShortVector center;
        EntityPosition point;
    } work;
    int halfSize;
    int offset;
    int hit;
    int collisionGroup;
    int damage;
    uint32_t indexBits;
    uint32_t hitSphere;
    EntityPosition *position;

    halfSize = data->targetSize >> 1;
    self->collisionShape->minX = self->collisionShape->minY = self->collisionShape->minZ = -halfSize;
    self->collisionShape->maxX = self->collisionShape->maxY = self->collisionShape->maxZ = halfSize;
    collisionGroup = GetEntityCollisionGroup(self->index);
    position = &self->position.coordinates;
    hit = TestLineMapCollision(position, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point = *position;
    offset = halfSize << 15;
    work.point.x.value = self->position.components.x.value - offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.x.value = self->position.components.x.value + offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.x.value = self->position.components.x.value;
    work.point.y.value = self->position.components.y.value - offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.y.value = self->position.components.y.value + offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.y.value = self->position.components.y.value;
    work.point.z.value = self->position.components.z.value - offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.z.value = self->position.components.z.value + offset;
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.center.x = self->position.components.x.parts.units;
    work.center.y = self->position.components.y.parts.units;
    work.center.z = self->position.components.z.parts.units;
    damage = ((uint16_t)data->attack * data->remainingSteps) / data->totalSteps;
    indexBits = (uint32_t)self->index << 24;
    hitSphere = (short)(data->size >> 2) | 0x200000;
    AddHitSphere(&work.center.x, &data->hit, indexBits | hitSphere, damage | (HIT_HEAVY | HIT_FROM_PLAYER));
}

/* 0x800D0D00 */
void DroppedPickup_Init(Model *self, DroppedPickupData *data)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    if (self->variant == 0) {
        self->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
        self->velocity.x = 0;
        self->velocity.y = -512 - ((signed char)self->spawn.settings.spawnSetting2 - 8 + (NEXT_RANDOM2() & 15)) * 32;
        self->velocity.z = 256 - ((signed char)self->spawn.settings.spawnSetting2 - 8 + (NEXT_RANDOM2() & 15)) * 32;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    data->spinAngle = 0;
    data->height = 0;
    data->unusedStartupWord = 0;
    data->bobOffset = 0;
    data->riseSpeed = ((signed char)self->spawn.settings.spawnSetting2 * 5 >> 1) + 6;
    data->lifetime = 256;
    data->bobPhase = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_pickupCollisionShape;
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 0:
            data->colorIndex = self->spawn.settings.spawnSetting2;
            break;
        case 1:
            data->colorIndex = 7;
            break;
        case 2:
            data->colorIndex = 8;
            break;
    }
    MoveEntityWithMapCollision((struct EntityBody *)self);
    self->airborne = 1;
    self->state++;
}

/* 0x800D526C */
void HitSparks_Init(Model *self, uint8_t *sparks)
{
    uint8_t sizeRange;
    uint8_t minSize;
    uint8_t lifetime;
    uint32_t i;
    int spreadX;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    sizeRange = g_hitSparksVariants[self->variant].sizeRange;
    minSize = g_hitSparksVariants[self->variant].minSize;
    self->step = g_hitSparksVariants[self->variant].count;
    lifetime = g_hitSparksVariants[self->variant].lifetime;
    self->subPhase = lifetime;
    self->phase = lifetime;
    for (i = 0; i < self->step; i++) {
        spreadX = *(short *)&self->spawn.settings.spawnSetting;
        sparks[i] = ((NEXT_RANDOM2() >> 4 & 0x3ff) + spreadX - 256) >> 4;
        sparks[i + 32] = (*(short *)&self->spawn.settings.spawnSetting3 + (NEXT_RANDOM2() >> 8 & 0xfff) - 2048) >> 4;
        sparks[i + 64] = minSize + (sizeRange & (uint8_t)(NEXT_RANDOM2() >> 12));
    }
    DrawHitSparks(self, sparks);
    self->state++;
}

/* 0x8010A940 */
void ReflectorArmBounceSpark_Init(Model *self, ReflectorSpark *sparks)
{
    unsigned i;

    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    for (i = 0; i < 12; i++) {
        sparks[i].angles.pitch =
            ((NEXT_RANDOM2() & 0x7ff) + *(uint16_t *)&self->spawn.values.spawnValue) - 0x300 & ANGLE_MASK;
        sparks[i].angles.heading =
            ((NEXT_RANDOM2() & 0x7ff) + *(uint16_t *)&self->spawn.values.spawnValue2) - 0x400 & ANGLE_MASK;
        sparks[i].angles.roll = 0;
        sparks[i].length = (NEXT_RANDOM2() & 0x7f) + 32;
    }
    self->subPhase = 6;
    DrawReflectorArmBounceSpark(self, sparks);
    self->state++;
}

/* 0x800D0B94 */
void UpdateDroppedPickup(Model *self)
{
    DroppedPickupData *data = (DroppedPickupData *)&self->data;
    EntityBody *player;
    int value;

    self->previousPosition = self->position.coordinates;
    g_droppedPickupStates[self->state](self, data);
    if (!self->airborne) {
        value = GetEntityFloorHeight(self) - self->collisionShape->maxY;
        if (self->position.components.y.parts.units < value - 48)
            self->airborne = 1;
        else
            self->position.components.y.value = (uint32_t)value << 16;
    }
    if (self->state < 3) {
        player = &g_playerEntity;
        if (GetEntityDistance((struct EntityBody *)self, player) < 64 && player->life >= 0) {
            self->state = 3;
            QueueDroppedPickupGeometry(self, data);
            return;
        }
        if (!IsGameFlagSet(FLAG_PICKUPS_NEVER_EXPIRE)) {
            value = (int16_t)--data->lifetime;
            if (value) {
                if (value > 64) {
                    QueueDroppedPickupGeometry(self, data);
                    return;
                }
                /* Blink during the last 64 frames. */
                if (value & 1)
                    QueueDroppedPickupGeometry(self, data);
                return;
            }
            RemoveModel(self);
            return;
        }
    }
    QueueDroppedPickupGeometry(self, data);
}

/* 0x800D31E0 */
void Explosion_GrowAndDealDamage(Model *self, ExplosionWork *data)
{
    int targets, timeLeft, size, radius, collisionGroup, damage, hit;
    EntityPosition *position;
    EntityPosition point;
    PaddedShortVector center;
    timeLeft = data->brightness;
    if (timeLeft != 0) {
        size = ((uint16_t)self->spawn.values.spawnValue * (16 - timeLeft)) >> 3;
        radius = size >> 2;
        DrawExplosion(self, data, radius);
        if (self->variant & 1) {
            if (!(NEXT_RANDOM2() & 1) && data->brightness > 4)
                Explosion_StartParticle(self, data);
            Explosion_DrawParticles(self, data, radius);
        }
        data->brightness--;
        radius <<= 1;
        self->collisionShape->minX = self->collisionShape->minY = self->collisionShape->minZ = -radius;
        self->collisionShape->maxX = self->collisionShape->maxY = self->collisionShape->maxZ = radius;
        collisionGroup = GetEntityCollisionGroup(self->index);
        damage = (uint16_t)self->spawn.values.spawnValue2 >> 6;
        if (damage == 0)
            damage = 1;
        position = &self->position.coordinates;
        hit = TestLineMapCollision(position, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point = *position;
        point.x.value = position->x.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.x.value = position->x.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.x.value = position->x.value;
        point.y.value = self->position.components.y.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.y.value = self->position.components.y.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.y.value = self->position.components.y.value;
        point.z.value = self->position.components.z.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.z.value = self->position.components.z.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        targets = self->spawnFlags & 3;
        if (targets != 0) {
            if (targets == 3) {
                hit = 0xc00000;
                damage = HIT_BODY | HIT_FROM_PLAYER;
            } else if (targets & 1) {
                hit = 0x200000;
                damage = HIT_FROM_PLAYER;
            } else {
                hit = 0x600000;
                damage = HIT_BODY;
            }
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            AddHitSphere(&center.x, HIT_RECORD_DATA(self),
                         (uint32_t)self->index << 24 | hit | HIT_NO_LOCK_ON | (size >> 2),
                         damage | (uint16_t)self->spawn.values.spawnValue2);
            HIT_RECORD_DATA(self)->flags = 0;
            HIT_RECORD_DATA(self)->x = self->position.components.x.parts.units;
            HIT_RECORD_DATA(self)->z = self->position.components.z.parts.units;
        }
    } else {
        RemoveModel(self);
    }
}

/* 0x800D18A8 */
void DoubleSwingingDoor_Init(Model *self)
{
    uint8_t *variant;
    short quarter;
    Player *player = &g_player;
    short dx;
    short dz;
    variant = &self->variant;
    if (AttachEntityModelVariant(self, variant) == 0) {
        RemoveModel(self);
        return;
    }
    quarter = ((player->rotation.heading + ANGLE_45) & ANGLE_MASK) >> 10;
    if ((self->variant & 1) != 0) {
        dx = -self->spawn.values.spawnValue * g_doubleSwingingDoorSines[quarter] +
             self->spawn.values.spawnValue2 * g_doubleSwingingDoorSines[quarter + 1];
        dz = -self->spawn.values.spawnValue * g_doubleSwingingDoorSines[quarter + 1] -
             self->spawn.values.spawnValue2 * g_doubleSwingingDoorSines[quarter];
    } else {
        dx = self->spawn.values.spawnValue * g_doubleSwingingDoorSines[quarter] +
             self->spawn.values.spawnValue2 * g_doubleSwingingDoorSines[quarter + 1];
        dz = self->spawn.values.spawnValue * g_doubleSwingingDoorSines[quarter + 1] -
             self->spawn.values.spawnValue2 * g_doubleSwingingDoorSines[quarter];
    }
    self->position.components.x.parts.units += dx;
    self->position.components.z.parts.units += dz;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    SWINGING_DOOR_DATA(self)->openAngle = 0;
    ENTITY_START_STATE(self, 1);
    SWINGING_DOOR_DATA(self)->closedHeading = self->rotation.heading;
}

/* 0x800D1CB4 */
void SlidingDoubleDoor_Init(Model *self)
{
    Player *player = &g_player;
    uint8_t *variant = &self->variant;
    if (AttachEntityModelVariant(self, variant) == 0) {
        RemoveModel(self);
        return;
    }
    {
        short quarter = (player->rotation.heading & ANGLE_MASK) >> 10;
        short dx;
        short dz;
        if ((*variant & 1) != 0) {
            dx = -self->spawn.values.spawnValue * g_slidingDoubleDoorSines[quarter] +
                 self->spawn.values.spawnValue2 * g_slidingDoubleDoorSines[quarter + 1];
            dz = -self->spawn.values.spawnValue * g_slidingDoubleDoorSines[quarter + 1] -
                 self->spawn.values.spawnValue2 * g_slidingDoubleDoorSines[quarter];
        } else {
            dx = self->spawn.values.spawnValue * g_slidingDoubleDoorSines[quarter] +
                 self->spawn.values.spawnValue2 * g_slidingDoubleDoorSines[quarter + 1];
            dz = self->spawn.values.spawnValue * g_slidingDoubleDoorSines[quarter + 1] -
                 self->spawn.values.spawnValue2 * g_slidingDoubleDoorSines[quarter];
        }
        self->position.components.x.parts.units += dx;
        self->position.components.z.parts.units += dz;
    }
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) == 0) {
        self->rotation.heading = (player->rotation.heading + ANGLE_180) & ANGLE_MASK;
    } else {
        self->rotation.heading = player->rotation.heading;
    }
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    SAVE_PREVIOUS_FACING(self);
    self->previousPosition = self->position.coordinates;
    self->state++;
}

/* 0x800D1E84 */
void SlidingDoubleDoor_Slide(Model *self)
{
    signed char quarter;
    int speed;
    short step;
    int arrived;
    SlidingDoorData *destination = SLIDING_DOOR_DATA(self);
    quarter = ((g_player.rotation.heading + ANGLE_45) & ANGLE_MASK) >> 10;
    switch (self->step) {
        case 0:
            self->velocity.x = 0;
            self->velocity.z = 0;
            break;
        case 1:
            if (self->phase == 0) {
                if ((self->variant & 1) != 0) {
                    if (self->spawn.values.spawnValue >= 0) {
                        speed = -((self->spawn.values.spawnValue - 8) / 10);
                    } else {
                        speed = -((-self->spawn.values.spawnValue - 8) / 10);
                    }
                } else {
                    if (self->spawn.values.spawnValue >= 0) {
                        speed = (self->spawn.values.spawnValue - 8) / 10;
                    } else {
                        speed = (-self->spawn.values.spawnValue - 8) / 10;
                    }
                }
                if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) != 0) {
                    speed = -speed;
                }
                self->velocity.x = speed * g_slidingDoubleDoorSines[quarter];
                self->velocity.z = speed * g_slidingDoubleDoorSines[quarter + 1];
                destination->targetX = self->velocity.x * 10 + self->position.components.x.parts.units;
                destination->targetZ = self->position.components.z.parts.units + self->velocity.z * 10;
                self->phase++;
            }
            break;
        case 2:
            if (self->phase == 0) {
                if ((self->variant & 1) != 0) {
                    if (self->spawn.values.spawnValue >= 0) {
                        speed = (self->spawn.values.spawnValue - 8) / 10;
                    } else {
                        speed = (-self->spawn.values.spawnValue - 8) / 10;
                    }
                } else {
                    if (self->spawn.values.spawnValue >= 0) {
                        speed = -((self->spawn.values.spawnValue - 8) / 10);
                    } else {
                        speed = -((-self->spawn.values.spawnValue - 8) / 10);
                    }
                }
                if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) != 0) {
                    speed = -speed;
                }
                self->velocity.x = speed * g_slidingDoubleDoorSines[quarter];
                self->velocity.z = speed * g_slidingDoubleDoorSines[quarter + 1];
                destination->targetX = self->velocity.x * 10 + self->position.components.x.parts.units;
                destination->targetZ = self->position.components.z.parts.units + self->velocity.z * 10;
                self->phase++;
            }
            break;
    }
    step = self->velocity.x;
    if (step != 0) {
        arrived = 0;
        if (step > 0) {
            arrived = destination->targetX <= self->position.components.x.parts.units;
        } else if (destination->targetX >= self->position.components.x.parts.units) {
            arrived = 1;
        }
        if (arrived) {
            self->position.components.x.parts.units = destination->targetX;
            self->velocity.x = 0;
        } else {
            self->position.components.x.parts.units += self->velocity.x;
        }
    }
    step = self->velocity.z;
    if (step != 0) {
        arrived = 0;
        if (step > 0) {
            arrived = destination->targetZ <= self->position.components.z.parts.units;
        } else if (destination->targetZ >= self->position.components.z.parts.units) {
            arrived = 1;
        }
        if (arrived) {
            self->position.components.z.parts.units = destination->targetZ;
            self->velocity.z = 0;
        } else {
            self->position.components.z.parts.units += self->velocity.z;
        }
    }
}

/* 0x800D3D64 */
void DrawAnimatedSprites(void *self, AnimatedSpritesWork *work)
{
    uint32_t i;
    uint32_t frame;
    uint32_t texV;
    uint32_t texU;
    uint32_t texBottom;
    uint32_t texRight;
    EffectSprite *packet;
    packet = (EffectSprite *)g_nextEffectPacket;
    for (i = 0; i < 4; i++) {
        frame = work->framesLeft[i];
        if (frame != 0) {
            frame = 8 - frame;
            packet->colorCode = 0x2e808080;
            texU = (frame & 3) * 0x30;
            texV = (frame & 4) * 0xc;
            texRight = texU + 0x2f;
            texBottom = (texV + 0x2f) << 8;
            packet->xy = work->points[i].xy;
            packet->z = work->points[i].z;
            packet->uv0Clut = (texV << 8) | (ANIMATED_SPRITE_PALETTE_BITS << 8) | texU;
            packet->uv1Tpage = (texV << 8) | 0x2e0000 | texRight;
            packet->uv2 = texBottom | texU;
            packet->uv3 = texBottom | texRight;
            packet->sizeAngle = work->points[i].z >> 16;
            packet->x3y3 = 0;
            FIEffectPlace(packet, i, frame == 0); /* frame interpolation */
            packet++;
            if (--work->framesLeft[i] == 0) {
                work->activeCount--;
            }
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800D3F78 */
void RubbleChunk_Init(Model *self)
{
    uint32_t size;
    uint16_t spinSpeed;
    int attached;
    /* Dead code - this stack space is never used. */
    int unused[4];
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->maxLife = 1;
    self->life = 1;
    size = g_rubbleChunkSizesByStage[g_gameplayState.location.bytes.stage][self->variant];
    self->extraCollisionShapes = g_rubbleChunkExtraCollisionShapes;
    self->collisionShape = &g_rubbleChunkCollisionShapes[size];
    self->extraCollisionShapeCount = 2;
    self->position.components.y.parts.units -= self->collisionShape->maxY;
    self->airborne = 1;
    self->onEntity = 0;
    ZeroWordRange(RUBBLE_CHUNK_DATA(self), &RUBBLE_CHUNK_DATA(self)->timer);
    self->velocity.x = 0;
    self->velocity.y = self->moveHeading * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][0] >> 12;
    self->velocity.z = -(self->moveHeading * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][1]) >> 12;
    RUBBLE_CHUNK_DATA(self)->size = size;
    RUBBLE_CHUNK_DATA(self)->heading = self->rotation.heading;
    self->rotation.roll = (NEXT_RANDOM2() & 0x1ff) + 256;
    spinSpeed = -384;
    spinSpeed += (NEXT_RANDOM2() & 0xf) << 3;
    self->pitchSpeed = -spinSpeed;
    self->turnSpeed = (int16_t)self->pitchSpeed >> 1;
    ENTITY_START_STATE(self, 1);
}

/* 0x8010A5E8 */
void DrawDrillArmSpin(void *unused, DrillArmSpinWork *data)
{
    ModelPartMatrixCopy rotation;
    EntityMatrix transform;
    LongVector handView;
    PartPosition points[3];
    int32_t sxy[2], otz;
    uint32_t *packet, *ot;
    uint32_t innerRandom, outerRandom, gray;
    int innerRadius, outerRadius, shift, i, j;
    short angle;

    packet = g_nextPacket;
    rotation.copy.v[0] = 4096;
    rotation.copy.v[1] = 0;
    rotation.copy.v[2] = 4096;
    rotation.copy.v[3] = 0;
    rotation.copy.v[4] = 4096;
    rotation.copy.v[5] = 0;
    rotation.copy.v[6] = 0;
    rotation.copy.v[7] = 0;
    *(uint32_t *)&points[0].x = *(uint32_t *)&data->owner->rotation;
    *(uint32_t *)&points[0].z = *(uint32_t *)&data->owner->rotation.roll;
    RotMatrixZYX_gte((SVECTOR *)&points[0], &rotation.matrix);
    BeginFIDrillSpin(unused, (const int16_t *)&points[0], (const int16_t *)&g_player.partPositions[4], data->size, g_randomSeed); /* frame interpolation */
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldclmv(&rotation.matrix.rotation[0][0]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][0]);
    gte_ldclmv(&rotation.matrix.rotation[0][1]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][1]);
    gte_ldclmv(&rotation.matrix.rotation[0][2]);
    gte_rtir();
    gte_stclmv(&transform.rotation[0][2]);
    points[0] = g_player.partPositions[4];
    gte_SetRotMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rtv0();
    gte_stlvnl(&handView);
    transform.translation[0] = g_viewMatrix.translation[0] + handView.x;
    transform.translation[1] = g_viewMatrix.translation[1] + handView.y;
    transform.translation[2] = g_viewMatrix.translation[2] + handView.z;
    gte_SetRotMatrix(&transform);
    gte_SetTransMatrix(&transform);
    shift = 12 - g_mapScaleShift;
    for (i = 0; i < 16; i++) {
        innerRadius = (16 - i) * (((innerRandom = NEXT_RANDOM_SEED2(g_randomSeed)) & 0x1f) + 24) >> 3;
        outerRandom = NEXT_RANDOM_SEED2(innerRandom);
        outerRadius = innerRadius + (outerRandom & 7) + i * 2;
        g_randomSeed = NEXT_RANDOM_SEED2(outerRandom);
        gray = ((g_randomSeed & 7) + (i >> 1) + 2) * data->size >> 4;
        gray = (gray | (gray << 8)) | (gray << 16);
        angle = 0;
        points[1].z = points[2].z = -i * 16;
        points[1].x = innerRadius * g_cosTable64[angle] >> shift;
        points[1].y = innerRadius * g_sinTable64[angle] >> shift;
        gte_ldv0(&points[1]);
        gte_rtps();
        gte_stsxy(&sxy[0]);
        points[2].x = outerRadius * g_cosTable64[angle] >> shift;
        points[2].y = outerRadius * g_sinTable64[angle] >> shift;
        gte_ldv0(&points[2]);
        gte_rtps();
        gte_stsxy(&sxy[1]);
        for (j = 0; j < 16; j++) {
            CopyScreenPoint(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x0), &sxy[0]); /* frame interpolation */
            angle = (angle + 4) & 0x3f;
            points[1].x = innerRadius * g_cosTable64[angle] >> shift;
            points[1].y = innerRadius * g_sinTable64[angle] >> shift;
            gte_ldv0(&points[1]);
            gte_rtps();
            GPU_PACKET_FIELD(packet + 2, POLY_G4, r0) = GPU_PACKET_FIELD(packet + 2, POLY_G4, r2) = gray | 0x3a000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x1), &sxy[1]); /* frame interpolation */
            gte_stsxy(&sxy[0]);
            points[2].x = outerRadius * g_cosTable64[angle] >> shift;
            points[2].y = outerRadius * g_sinTable64[angle] >> shift;
            gte_ldv0(&points[2]);
            gte_rtps();
            GPU_PACKET_FIELD(packet + 2, POLY_G4, r1) = GPU_PACKET_FIELD(packet + 2, POLY_G4, r3) = gray;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x2), &sxy[0]); /* frame interpolation */
            gte_stsxy(&sxy[1]);
            CopyScreenPoint(&GPU_PACKET_FIELD(packet + 2, POLY_G4, x3), &sxy[1]); /* frame interpolation */
            gte_avsz4();
            GPU_PACKET_FIELD(packet, DR_TPAGE, code[0]) = 0xe1000220;
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
            gte_stszotz(&otz);
            if (otz < 1) {
                otz = 1;
            }
            ot = g_orderingTable + otz;
            GPU_PACKET_FIELD(packet + 2, POLY_G4, tag) = *ot | 0x8000000;
            *ot = PACKET_ADDRESS(packet);
            packet += 11;
        }
    }
    g_nextPacket = packet;
    EndFIDrillSpin(); /* frame interpolation */
}

/* 0x800D4F4C */
int BrokenMapPiece_DrawMapPiece(Model *self, BrokenMapPieceData *data)
{
    BrokenMapPieceDrawing *drawing = &g_brokenMapPieceDrawing;
    MapPieceDef *descriptor;
    BrokenMapPieceFragment *row;
    int shift, spread, radius, biasY, biasR;
    unsigned count;
    uint32_t *entry;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    drawing->corners[0].x = self->position.components.x.parts.units;
    drawing->corners[0].y = self->position.components.y.parts.units;
    drawing->corners[0].z = self->position.components.z.parts.units;
    gte_ldv0(drawing->corners);
    gte_rt();
    gte_stlvnl(&drawing->viewPosition);
    drawing->viewPosition.z >>= 2;
    if (drawing->viewPosition.z >= g_drawDistance)
        return 0;
    descriptor = self->spawn.pieceDefinition;
    shift = ((descriptor->attributes.parts.flags & 12) >> 2) + 2;
    spread = (descriptor->meshData.fragments.spread << shift) & 0x7fff;
    radius = (descriptor->meshData.fragments.radius << shift) & 0x7fff;
    entry = &g_mapPieceDefs[descriptor->meshData.fragments.index];
    self->spawn.pieceTextures = (BrokenMapPieceTextures *)&g_mapPieceDefs[*entry & 0xffff];
    switch (self->variant) {
        case 0:
            biasY = 34;
            biasR = 18;
            break;
        case 1:
            biasY = 16;
            biasR = 16;
            break;
        default:
            biasY = 34;
            biasR = 34;
            break;
    }
    count = 0;
    row = data->pieces;
    do {
        row->height = (int16_t)NEXT_RANDOM2() % spread - (spread >> 1);
        row->verticalSpeed = (short)(biasY - 16) + (NEXT_RANDOM2() & 0x1f) + (row->height >> 5);
        row->radius = radius + (NEXT_RANDOM2() & 0x1f);
        row->radialSpeed = (short)(biasR - 16) + (NEXT_RANDOM2() & 0x1f) + (row->radius >> 5);
        row++;
    } while (++count < 20);
    data->activePieces = 0xfffff;
    data->frame = NEXT_RANDOM2() & 0xf;
    data->cutoffY = self->position.components.y.parts.units + 128;
    data->cornerSet = NEXT_RANDOM2();
    return 1;
}

/* 0x800D2A7C */
void DrawOwnerTrail(Model *self, GeetzWingtipTrailWork *trail)
{
    int i, remaining, radius;
    unsigned side;
    int nearerDepth;
    uint32_t color, previousColor;
    GeetzWingtipTrailPacket *packet;
    uint32_t *orderingTable;
    short point[3];
    MapPoint screen[2];
    MapPoint corners[8];
    short prevZ, z;
    unsigned k, k2;

    if (++trail->count > 26) {
        trail->count = 26;
    }
    if (self->position.components.x.value != 0 || self->position.components.z.value != 0) {
        for (i = 0; i < trail->count; i++) {
            trail->x[i] += self->position.components.x.parts.units;
            trail->z[i] += self->position.components.z.parts.units;
        }
        self->position.components.x.value = 0;
        self->position.components.z.value = 0;
    }
    i = trail->head = (trail->head + 1) % 26;
    side = 0;
    point[0] = trail->x[i] = self->spawn.owner->position.components.x.parts.units;
    point[1] = trail->y[i] = self->spawn.owner->position.components.y.parts.units;
    point[2] = trail->z[i] = self->spawn.owner->position.components.z.parts.units;
    TransformPlayerRenderVector(point, &screen[side].x);
    radius = ProjectRenderVector(point, ((self->variant & 3) * 2 + 1) * 8, &prevZ);
    BeginFIRibbonTrail(self, trail->x, trail->y, trail->z, trail->head, trail->count, prevZ, z, (self->variant & 3) * 2 + 1); /* frame interpolation */
    k = side << 2;
    corners[k].x = screen[side].x - radius;
    corners[k].y = screen[side].y - radius;
    corners[k + 1].x = screen[side].x + radius + 1;
    corners[k + 1].y = screen[side].y - radius;
    corners[k + 2].x = screen[side].x + radius + 1;
    corners[k + 2].y = screen[side].y + radius + 1;
    corners[k + 3].x = screen[side].x - radius;
    corners[k + 3].y = screen[side].y + radius + 1;
    packet = (GeetzWingtipTrailPacket *)g_nextPacket;
    color = 0x3a343434;
    previousColor = 0x3a363636;
    remaining = trail->count;
    while (remaining > 1) {
        i = (i + 25) % 26;
        side ^= 1;
        point[0] = trail->x[i];
        point[1] = trail->y[i];
        point[2] = trail->z[i];
        TransformPlayerRenderVector(point, &screen[side].x);
        k = side << 2;
        radius = ProjectRenderVector(point, ((self->variant & 3) * 2 + 1) * (16 - (remaining >> 1)), &z);
        corners[k].x = screen[side].x - radius;
        corners[k].y = screen[side].y - radius;
        corners[k + 1].x = screen[side].x + radius + 1;
        corners[k + 1].y = screen[side].y - radius;
        corners[k + 2].x = screen[side].x + radius + 1;
        corners[k + 2].y = screen[side].y + radius + 1;
        corners[k + 3].x = screen[side].x - radius;
        corners[k + 3].y = screen[side].y + radius + 1;
        if (radius != 0) {
            nearerDepth = prevZ < z ? prevZ : z;
            if (nearerDepth >= 48 && *(uint32_t *)&screen[side] != 0x80008000) {
                k2 = k ^ 4;
                packet->mode.code[0] = 0xe1000220;
                packet->mode.code[1] = 0;
                packet->mode.tag = PACKET_TAG(&packet->polygons[0], 2);
                PRIM_RGBC(&packet->polygons[0]) = PRIM_VERTEX_COLOR(&packet->polygons[0], 2) =
                    PRIM_VERTEX_COLOR(&packet->polygons[1], 1) = PRIM_VERTEX_COLOR(&packet->polygons[1], 3) =
                        0x3a000000;
                PRIM_VERTEX_COLOR(&packet->polygons[0], 1) = PRIM_RGBC(&packet->polygons[1]) = color;
                PRIM_VERTEX_COLOR(&packet->polygons[0], 3) = PRIM_VERTEX_COLOR(&packet->polygons[1], 2) = previousColor;
                PRIM_RGBC(&packet->polygons[2]) = PRIM_VERTEX_COLOR(&packet->polygons[2], 2) =
                    PRIM_VERTEX_COLOR(&packet->polygons[3], 1) = PRIM_VERTEX_COLOR(&packet->polygons[3], 3) =
                        0x3a000000;
                PRIM_VERTEX_COLOR(&packet->polygons[2], 1) = PRIM_RGBC(&packet->polygons[3]) = color;
                PRIM_VERTEX_COLOR(&packet->polygons[2], 3) = PRIM_VERTEX_COLOR(&packet->polygons[3], 2) = previousColor;
                PRIM_XY(&packet->polygons[0], 0) = *(uint32_t *)&corners[k];
                PRIM_XY(&packet->polygons[0], 2) = *(uint32_t *)&corners[k2];
                PRIM_XY(&packet->polygons[1], 1) = *(uint32_t *)&corners[k + 2];
                PRIM_XY(&packet->polygons[1], 3) = *(uint32_t *)&corners[k2 + 2];
                PRIM_XY(&packet->polygons[2], 0) = *(uint32_t *)&corners[k + 1];
                PRIM_XY(&packet->polygons[2], 2) = *(uint32_t *)&corners[k2 + 1];
                PRIM_XY(&packet->polygons[3], 1) = *(uint32_t *)&corners[k + 3];
                PRIM_XY(&packet->polygons[3], 3) = *(uint32_t *)&corners[k2 + 3];
                PRIM_XY(&packet->polygons[0], 1) = PRIM_XY(&packet->polygons[1], 0) = PRIM_XY(&packet->polygons[2], 1) =
                    PRIM_XY(&packet->polygons[3], 0) = *(uint32_t *)&screen[side];
                PRIM_XY(&packet->polygons[0], 3) = PRIM_XY(&packet->polygons[1], 2) = PRIM_XY(&packet->polygons[2], 3) =
                    PRIM_XY(&packet->polygons[3], 2) = *(uint32_t *)&screen[side ^ 1];
                HOOK_QUAD_MADE_FROM(&packet->polygons[0], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[1], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[2], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                HOOK_QUAD_MADE_FROM(&packet->polygons[3], &screen[side], &screen[side ^ 1]); /* frame interpolation */
                packet->polygons[0].tag = PACKET_TAG(&packet->polygons[1], 8);
                packet->polygons[1].tag = PACKET_TAG(&packet->polygons[2], 8);
                packet->polygons[2].tag = PACKET_TAG(&packet->polygons[3], 8);
                orderingTable = g_orderingTable + z;
                packet->polygons[3].tag = *orderingTable | 0x8000000;
                *orderingTable = PACKET_ADDRESS(packet);
                packet++;
            }
        }
        remaining--;
        color -= 0x20202;
        previousColor -= 0x20202;
        prevZ = z;
    }
    g_nextPacket = (uint32_t *)packet;
    EndFIRibbonTrail(); /* frame interpolation */
}

/* 0x800D49D8 */
void UpdateBrokenMapPiece(Model *self)
{
    BrokenMapPieceDrawing *drawing;
    BrokenMapPieceData *data = (BrokenMapPieceData *)&self->position;
    BrokenMapPieceTextures *mapPiece;
    uint32_t *palettes;
    BrokenMapPieceTexture *tex;
    BrokenMapPieceFragment *piece;
    TumblingChunkFrame *corners;
    uint32_t *entry;
    uint32_t *packet;
    SVECTOR pos;
    uint32_t pieceBit;
    int i;
    int baseAngle;
    int angle;

    if (self->state == 0) {
        if (BrokenMapPiece_DrawMapPiece(self, data) == 0) {
            RemoveModel(self);
            return;
        }
        ENTITY_START_STATE(self, 1);
    }
    drawing = &g_brokenMapPieceDrawing;
    mapPiece = self->spawn.pieceTextures;
    palettes = (uint32_t *)(mapPiece + 1);
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    i = 0;
    baseAngle = 0;
    do {
        pieceBit = 1 << i;
        if ((data->activePieces & pieceBit) != 0 && (data->frame <= 992 || (data->frame & 1) == 0)) {
            piece = &data->pieces[i];
            tex = &((BrokenMapPieceTexture *)(palettes + mapPiece->paletteCount))[i % mapPiece->textureCount];
            angle = (baseAngle + i * 32) & ANGLE_MASK;
            pos.x = self->position.components.x.parts.units + (g_sinCosPairs[angle][0] * piece->radius >> 12);
            pos.z = self->position.components.z.parts.units + (g_sinCosPairs[angle][1] * -piece->radius >> 12);
            pos.y = self->position.components.y.parts.units - piece->height;
            corners = &g_tumblingChunkCorners[(i + data->cornerSet) & 3][(data->frame + i) & 0xf];
            drawing->corners[0].x = pos.x + corners->corners[0].x;
            drawing->corners[0].y = pos.y + corners->corners[0].y;
            drawing->corners[0].z = pos.z + corners->corners[0].z;
            drawing->corners[1].x = pos.x + corners->corners[1].x;
            drawing->corners[1].y = pos.y + corners->corners[1].y;
            drawing->corners[1].z = pos.z + corners->corners[1].z;
            drawing->corners[2].x = pos.x + corners->corners[2].x;
            drawing->corners[2].y = pos.y + corners->corners[2].y;
            drawing->corners[2].z = pos.z + corners->corners[2].z;
            gte_ldv3c(drawing->corners);
            gte_rtpt();
            drawing->corners[3].x = pos.x + corners->corners[3].x;
            drawing->corners[3].y = pos.y + corners->corners[3].y;
            drawing->corners[3].z = pos.z + corners->corners[3].z;
            gte_ldv0(&drawing->corners[3]);
            FIPointPiece(i, 0); /* frame interpolation */
            gte_stsxy3(&drawing->screenCorners[0], &drawing->screenCorners[1], &drawing->screenCorners[2]);
            gte_rtps();
            gte_stsxy(&drawing->screenCorners[3]);
            gte_avsz4();
            gte_stotz(&drawing->depth);
            if (drawing->depth > 0 && drawing->depth <= 4095) {
                entry = &g_mapPieceDefs[tex->texture];
                drawing->palette.word = palettes[(entry[1] >> 24) & 0x3f];
                entry = &g_mapPieceDefs[tex->uv];
                drawing->uv.words[0] = entry[0];
                drawing->uv.words[1] = entry[1];
                packet = g_nextPacket;
                g_nextPacket += 10;
                packet[1] = 0x2c808080;
                CopyScreenPoint(&packet[2], &drawing->screenCorners[0]); /* frame interpolation */
                CopyScreenPoint(&packet[4], &drawing->screenCorners[1]); /* frame interpolation */
                CopyScreenPoint(&packet[6], &drawing->screenCorners[2]); /* frame interpolation */
                CopyScreenPoint(&packet[8], &drawing->screenCorners[3]); /* frame interpolation */
                packet[3] = ((uint16_t *)&g_brokenMapPieceDrawing.uv)[0] |
                            ((uint16_t *)&g_brokenMapPieceDrawing.palette)[0] << 16;
                packet[5] = ((uint16_t *)&g_brokenMapPieceDrawing.uv)[1] |
                            ((uint16_t *)&g_brokenMapPieceDrawing.palette)[1] << 16;
                packet[7] = ((uint16_t *)&g_brokenMapPieceDrawing.uv)[2];
                packet[9] = ((uint16_t *)&g_brokenMapPieceDrawing.uv)[3];
                packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[drawing->depth] & 0xffffff), 9);
                g_orderingTable[drawing->depth] = PACKET_ADDRESS(packet);
                piece->height += piece->verticalSpeed;
                piece->radius += piece->radialSpeed;
                piece->verticalSpeed -= 3;
                if (pos.y > data->cutoffY) {
                    data->activePieces &= ~pieceBit;
                }
            } else {
                data->activePieces &= ~pieceBit;
            }
        }
        i++;
        baseAngle += 204;
    } while (i < 20);
    data->frame++;
    if (data->frame > 1024 || data->activePieces == 0) {
        RemoveModel(self);
    }
}

extern ExplosionClusterFunc g_explosionClusterStates[];

/* 0x800D3A3C */
void UpdateExplosionCluster(Model *self)
{
    g_explosionClusterStates[self->state](self, (ExplosionClusterWork *)&self->model);
}

extern void (*g_reflectorArmBounceSparkStates[])(Model *self, ReflectorSpark *sparks);

/* 0x8010A904 */
void UpdateReflectorArmBounceSpark(Model *self)
{
    g_reflectorArmBounceSparkStates[self->state](self, COMMON_MODEL_WORK_DATA(self)->reflectorSparks.work);
}

extern PlayerStatusSparkFunc g_playerStatusSparksStates[];

/* 0x800D6070 */
void UpdatePlayerStatusSparks(Model *self)
{
    g_playerStatusSparksStates[self->state](self, &COMMON_MODEL_WORK_DATA(self)->statusSparks.work);
}

extern Handler g_doubleSwingingDoorStates[];

/* 0x800D186C */
void UpdateDoubleSwingingDoor(Model *self)
{
    ENTITY_HANDLER(self, g_doubleSwingingDoorStates, state)(self);
}

extern Handler g_flipUpDoorStates[];

/* 0x800D47F8 */
void UpdateFlipUpDoor(Model *self)
{
    ENTITY_HANDLER(self, g_flipUpDoorStates, state)(self);
}

extern Handler g_slidingDoubleDoorStates[];

/* 0x800D1C78 */
void UpdateSlidingDoubleDoor(Model *self)
{
    ENTITY_HANDLER(self, g_slidingDoubleDoorStates, state)(self);
}

extern Handler g_slidingDoubleDoorFixedWidthStates[];

/* 0x800D21D0 */
void UpdateSlidingDoubleDoorFixedWidth(Model *self)
{
    ENTITY_HANDLER(self, g_slidingDoubleDoorFixedWidthStates, state)(self);
}

extern Handler g_swingingDoorStates[];

/* 0x800D1500 */
void UpdateSwingingDoor(Model *self)
{
    ENTITY_HANDLER(self, g_swingingDoorStates, state)(self);
}

extern PlayerStatusTrailFunc g_playerStatusTrailsStates[];

/* 0x800D7138 */
void UpdatePlayerStatusTrails(Model *self)
{
    g_playerStatusTrailsStates[self->state](self, (PlayerStatusTrailWork *)&self->rotation);
}
