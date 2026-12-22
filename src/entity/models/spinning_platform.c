#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "hit_record.h"
#include "main_resource_bits.h"
#include "math_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_map_hits.h"
#include "models_props.h"
#include "player.h"
#include "player_data.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "spawners.h"
#include "spinning_platform.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

void SpinningPlatform_Variant1_MoveToCenterThenPause(Model *self);
extern void (*g_spinningPlatformVariant1States[])(Model *self);

extern void (*g_spinningPlatformVariant2States[])(Model *self);

/* 0x800FA04C */
void UpdateSpinningPlatform(Model *self)
{
    SpinningPlatformData *data;
    int hitMode;
    EntityStats *stats;
    uint32_t hitKind;
    uint32_t damage;
    ShortVector center;
    data = SPINNING_PLATFORM_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningPlatformStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        stats = g_entityVariantStats[self->type];
        hitMode = (signed char)data->modeData.bytes.mode;
        center.x = self->position.components.x.parts.units;
        center.y = self->position.components.y.parts.units - 32;
        center.z = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitMode & 1) == 0) {
            if ((hitMode & 0x20) != 0) {
                damage = (uint32_t)stats->contactDamage;
                hitKind = 0x180000;
            } else {
                damage = 0;
                hitKind = 0;
            }
            AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400016),
                         hitKind | damage);
        }
        if ((self->variant & 4) == 0) {
            QueueCollisionProbe(self, 1, -1, stats->contactDamage | HIT_BODY);
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

/* 0x800FA50C */
void SpinningPlatform_SlideBackAndForth(Model *self)
{
    int rider;
    short speed;
    short dx;
    short dz;
    SpinningPlatformData *data;

    data = (SpinningPlatformData *)&self->data;
    if (self->phase == 0) {
        data->modeData.bytes.mode = 6;
        self->velocity.z = -(uint16_t)data->modeData.bytes.speed;
        data->flagData.distance.distance = self->spawn.values.spawnValue;
        self->phase = 1;
    }
    rider = IsPlayerStandingOnEntity(self);
    if (rider != 0) {
        speed = 0;
        g_models[(signed char)data->flagData.bytes.linkedModel].spawn.settings.spawnSetting = 1;
    } else {
        if (data->flagData.distance.distance < 0) {
            self->velocity.z *= -1;
            data->flagData.distance.distance = self->spawn.values.spawnValue;
        }
        speed = self->velocity.z;
        g_models[(signed char)data->flagData.bytes.linkedModel].spawn.settings.spawnSetting = 0;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, speed);
    dx = (self->position.components.x.parts.units - self->previousPosition.x.parts.units) < 0
             ? self->previousPosition.x.parts.units - self->position.components.x.parts.units
             : self->position.components.x.parts.units - self->previousPosition.x.parts.units;
    dz = (self->position.components.z.parts.units - self->previousPosition.z.parts.units) < 0
             ? self->previousPosition.z.parts.units - self->position.components.z.parts.units
             : self->position.components.z.parts.units - self->previousPosition.z.parts.units;
    if (dx > dz) {
        data->flagData.distance.distance -= dx;
    } else {
        data->flagData.distance.distance -= dz;
    }
    if ((uint32_t)GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) < 88 || rider != 0) {
        data->modeData.bytes.mode &= 0xdf;
    } else {
        data->modeData.bytes.mode |= 0x20;
    }
    if (((signed char)data->modeData.bytes.rider & 0x80) != 0) {
        rider = data->modeData.bytes.rider & 0x7f;
        g_actors[rider].position.coordinates = self->position.coordinates;
        g_actors[rider].position.components.y.parts.units +=
            *(short *)&g_actors[rider].spawn.settings.spawnSetting - 64;
    }
    g_models[(signed char)data->flagData.bytes.linkedModel].position.coordinates = self->position.coordinates;
}

/* 0x800FA82C */
void SpawnSmokePuffVariant5AtXyz(int16_t x, int16_t y, int16_t z)
{
    Unit *puff;
    puff = CreateCommonUnit();
    if (puff != 0) {
        puff->flags = 1;
        puff->spawnFlags |= 2;
        puff->type = 0;
        puff->position.x = x;
        puff->variant = 5;
        puff->position.y = y;
        puff->position.z = z;
        puff->spawn.values.spawnValue = 128;
    }
}

/* 0x800FA8A4 */
void SpinningPlatform_SpinUntilRidden(Model *self)
{
    int wave, phase, radius, cosine, sine, waveHeight;
    uint16_t vertical;
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    if (!self->phase) {
        data->modeData.bytes.mode = 7;
        self->turnSpeed = -176;
        self->phase = 1;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->turnSpeed += 8;
        if (self->turnSpeed > 0)
            self->turnSpeed = 0;
        if (self->turnSpeed != 0) {
            phase = self->spawn.settings.spawnSetting3;
            if ((signed char)phase < 32) {
                radius = ((signed char)phase >> 1) + 72;
                wave = g_sinTable64[phase & 0x3f];
                cosine = radius * wave >> 12;
                waveHeight = (signed char)phase * wave >> 12;
                sine = radius * g_cosTable64[phase & 0x3f] >> 12;
                vertical = waveHeight;
                if (waveHeight < 0) {
                    vertical = -waveHeight;
                }
                switch (phase & 3) {
                    case 0:
                        SpawnSmokePuffVariant5AtXyz(self->position.components.x.parts.units + cosine,
                                                    self->position.components.y.parts.units - vertical,
                                                    self->position.components.z.parts.units + sine);
                        break;
                    case 1:
                        SpawnSmokePuffVariant5AtXyz(self->position.components.x.parts.units - cosine,
                                                    self->position.components.y.parts.units - vertical,
                                                    self->position.components.z.parts.units - sine);
                        break;
                    case 2:
                        SpawnSmokePuffVariant5AtXyz(self->position.components.x.parts.units + sine,
                                                    self->position.components.y.parts.units - vertical,
                                                    self->position.components.z.parts.units - cosine);
                        break;
                    case 3:
                        SpawnSmokePuffVariant5AtXyz(self->position.components.x.parts.units - sine,
                                                    self->position.components.y.parts.units - vertical,
                                                    self->position.components.z.parts.units + cosine);
                        break;
                }
                self->spawn.settings.spawnSetting3 += 3;
            }
        }
    } else {
        self->spawn.settings.spawnSetting3 = 0;
        self->turnSpeed -= 4;
        if (self->turnSpeed < -176)
            self->turnSpeed = -176;
    }
    self->rotation.heading += self->turnSpeed;
}

/* 0x800FB644 */
int SpinningPlatform_MoveTowardTargetWithShake(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    EntityPosition target = {0}; /* original stack */
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    int distance;
    int brakingDistance;

    switch (self->subPhase) {
        case 0:
            self->velocity.z -= 128;
            if (self->velocity.z <= 1024) {
                self->velocity.z = -1024;
            }
            target.x.parts.units = 0;
            target.z.parts.units = -512;
            distance = GetDistanceXZ(&self->position.coordinates, &target);
            if (distance <= 256) {
                target.x.parts.units = data->modeData.target.targetX;
                target.z.parts.units = data->modeData.target.targetZ;
                self->travelHeadingData.travelHeading = GetHeadingTo(&target, &self->position.coordinates);
                PlaySoundAt(SOUND_SPINNING_PLATFORM_START, &self->position.coordinates);
                StartCameraShakeAt(7680, 768, 512, 4096, &self->position.coordinates);
                self->subPhase = 1;
            }
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0, 0,
                                  self->velocity.z);
            break;
        case 1:
            target.x.parts.units = data->modeData.target.targetX;
            target.z.parts.units = data->modeData.target.targetZ;
            distance = GetDistanceXZ(&self->position.coordinates, &target);
            brakingDistance = ComputeFixedPointProjectionTerm(self->velocity.z, 128);
            if (brakingDistance >= distance * 0x10000) {
                self->subPhase = 2;
            }
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0, 0,
                                  self->velocity.z);
            break;
        case 2:
            target.x.parts.units = data->modeData.target.targetX;
            target.z.parts.units = data->modeData.target.targetZ;
            distance = GetDistanceXZ(&self->position.coordinates, &target);
            self->velocity.z += 128;
            if (self->velocity.z >= 0 || distance * 16 <= abs(self->velocity.z)) {
                PlaySoundAt(SOUND_SPINNING_PLATFORM_STOP, &self->position.coordinates);
                StartCameraShakeAt(7680, 768, 512, 4096, &self->position.coordinates);
                self->velocity.z = 0;
                return 1;
            }
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0, 0,
                                  self->velocity.z);
            break;
    }
    return 0;
}

/* 0x800FAAF8 */
void ResetUniformScale(Model *entity)
{
    entity->scale.x = 512;
    entity->scale.y = 512;
    entity->scale.z = 512;
}

/* 0x800FA4E8 */
void StopMotionAndResetScale(Model *entity)
{
    *(uint32_t *)&entity->velocity = 0;
    *(uint32_t *)&entity->acceleration = 0;
    ResetUniformScale(entity);
}

/* 0x800FA4A4 */
void SpinningPlatform_StartSliding(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    StopMotionAndResetScale(self);
    data->modeData.bytes.mode = 6;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800FA7C4 */
void SpinningPlatform_StartSpinning(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    StopMotionAndResetScale(self);
    data->modeData.bytes.mode = 7;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800FA450 */
void SpinningPlatform_RunSlidingStep(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_spinningPlatformSlidingSteps[self->step](self);
    MoveAndRevertOnVerticalHit(self);
}

/* 0x800FA780 */
void SpinningPlatform_RunSpinningStep(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_spinningPlatformSpinningSteps[self->step](self);
}

/* 0x800FA1E0 */
void SpinningPlatform_Init(Model *self)
{
    SpinningPlatformData *data;
    EntityStats *stats;
    Actor *spawnedActor;
    int stageFlag;
    Model *spawnedModel;
    data = SPINNING_PLATFORM_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = VariantStatsOf(self->type);
    self->life = self->maxLife = stats->life;
    self->collisionShape = &g_spinningPlatformCollisionShape;
    self->extraCollisionShapes = g_spinningPlatformExtraCollisionShapes;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->spawn.values.spawnValue = self->spawn.settings.spawnSetting * 0x200 - 0x85;
    ZeroWordRange(data, &self->data.words[3]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->modeData.bytes.rider = 0;
    if ((self->variant & 1) != 0) {
        data->modeData.bytes.speed = 254;
    } else {
        data->modeData.bytes.speed = 127;
    }
    if ((self->variant & 4) != 0) {
        self->flags |= ENTITY_VISIBLE;
        ENTITY_START_STATE(self, 2);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
    spawnedModel = CreateStageModel();
    if (spawnedModel == 0) {
        RemoveModel(self);
        return;
    }
    spawnedModel->flags = 1;
    spawnedModel->type = 0x17;
    spawnedModel->variant = 4;
    *(int32_t *)&spawnedModel->rotation = self->rotation.pitch;
    *(int32_t *)&spawnedModel->rotation.roll = self->rotation.roll;
    spawnedModel->spawn.spawnSettings = 0;
    spawnedModel->position.coordinates = self->position.coordinates;
    data->flagData.bytes.linkedModel = spawnedModel - g_models;
    ENTITY_START_STATE(self, 1);
    if ((self->variant & 2) == 0) {
        return;
    }
    stageFlag = (signed char)self->spawn.settings.spawnSetting3;
    if (stageFlag != 0 && IsStageFlagSet(stageFlag) != 0) {
        return;
    }
    spawnedActor = CreateActor();
    if (spawnedActor == 0) {
        return;
    }
    spawnedActor->flags = 1;
    spawnedActor->type = 0x22;
    spawnedActor->variant = 1;
    spawnedActor->position.coordinates = self->position.coordinates;
    spawnedActor->position.components.y.parts.units -= 64;
    spawnedActor->spawn.settings.spawnSetting4 = self->spawn.settings.spawnSetting3;
    data->modeData.bytes.rider = (spawnedActor - g_actors) | 0x80;
}

/* 0x800FAB0C */
int MoveAndRevertOnVerticalHit(Model *entity)
{
    uint32_t result;
    int zone;
    SPINNING_PLATFORM_DATA(entity)->flagData.bytes.unusedMoveByte = 0;
    if (TestEntityMapCollision((struct EntityBody *)entity) < 0) {
        result = MoveEntityWithMapCollision((struct EntityBody *)entity);
        if ((int32_t)result < 0)
            entity->position.coordinates = entity->previousPosition;
        if (result & 0x3000) {
            entity->position.coordinates = entity->previousPosition;
            return 1;
        }
    } else {
        zone = FindAreaZone(&entity->position.coordinates);
        if (zone)
            CollideEntityWithAreaZone((struct EntityBody *)entity, zone);
    }
    return 0;
}

/* 0x800FB168 */
void AddModelBodyHitSphere(Model *model)
{
    int16_t center[3];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(model);
    EntityStats *stats = g_entityVariantStats[model->type] + 1;
    center[0] = model->position.components.x.parts.units;
    center[1] = model->position.components.y.parts.units - 32;
    center[2] = model->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = model->previousPosition.x.parts.units;
    data->hit.z = model->previousPosition.z.parts.units;
    AddHitSphere(center, &data->hit, ((uint32_t)model->index << 24) | (HIT_NO_LOCK_ON | 0x400030),
                 stats->contactDamage | (HIT_KNOCKDOWN | HIT_ARMOR | HIT_NO_DANGER_WARNING));
    AddShadow((struct EntityBody *)model, 160, 256, 0);
}

/* 0x800FAF14 */
void SpinningPlatform_Variant1_Init(Model *self)
{
    SpinningPlatformData *data;
    SpinningPlatformAnchor *anchor;
    data = SPINNING_PLATFORM_DATA(self);
    if (AttachEntityModelVariant(self, &g_spinningPlatformVariant1Models[self->variant]) == 0) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_spinningPlatformVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(data, &self->data.words[3]);
    switch (self->variant) {
        case 0:
            self->flags |= ENTITY_VISIBLE;
            anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
            self->position.components.x.parts.units = anchor->x;
            self->position.components.z.parts.units = anchor->z;
            self->travelHeadingData.travelHeading = anchor->heading;
        case 1:
            data->flagData.bytes.signal = (uint8_t)FindAreaSignal(0x20, 0x24, 0);
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 2:
            self->travelHeadingData.travelHeading = self->rotation.heading;
            self->velocity.z = -1024;
            break;
        case 0x80:
            self->flags |= ENTITY_VISIBLE;
            self->scale.x <<= 1;
            self->scale.y <<= 1;
            self->scale.z <<= 1;
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800FB4C0 */
void SpinningPlatform_Variant1_MoveToNextAnchor(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    EntityPosition center;
    SpinningPlatformAnchor *anchor;
    int anchorIndex;
    self->rotation.roll = -self->rotation.roll;
    switch (self->phase) {
        case 0:
            self->velocity.z = 0;
            anchorIndex = (self->spawn.settings.spawnSetting + 1) & 3;
            anchor = &g_spinningPlatformAnchors[anchorIndex];
            self->spawn.settings.spawnSetting = anchorIndex;
            center.x.value = 0;
            center.z.value = -0x2000000;
            self->travelHeadingData.timer = GetHeadingTo(&center, &self->position.coordinates);
            data->modeData.target.targetX = anchor->x;
            data->modeData.target.targetZ = anchor->z;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (SpinningPlatform_MoveTowardTargetWithShake(self) != 0) {
                anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
                self->position.components.x.parts.units = anchor->x;
                self->position.components.z.parts.units = anchor->z;
                self->travelHeadingData.timer = anchor->heading;
                self->turnAcceleration = 45;
                ENTITY_START_PHASE(self, 2);
                RaiseAreaSignal((signed char)data->flagData.bytes.signal, 0x100);
            }
            break;
        case 2:
            if (--*(short *)&self->turnAcceleration != 0) {
                return;
            }
            if ((ReadAreaSignal((signed char)data->flagData.bytes.signal, 0) & 1) != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800FB210 */
void SpinningPlatform_Variant1_WaitForSignal(Model *self)
{
    self->rotation.roll = 0;
    if (ReadAreaSignal((signed char)SPINNING_PLATFORM_DATA(self)->flagData.bytes.signal, 0) & 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        self->rotation.roll = 32;
    }
}

/* 0x800FB25C */
void SpinningPlatform_Variant1_ShakeForTime(Model *self)
{
    self->rotation.roll = -self->rotation.roll;
    if (self->phase == 0) {
        self->turnAcceleration = 90;
        ENTITY_START_PHASE(self, 1);
    }
    --self->turnAcceleration;
    if ((int16_t)self->turnAcceleration == 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800FAE90 */
void UpdateSpinningPlatform_Variant1(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningPlatformVariant1States[self->state](self);
}

/* 0x800FB0F8 */
void SpinningPlatform_Variant1_RunMoveSteps(Model *self)
{
    g_spinningPlatformVariant1MoveSteps[self->step](self);
    self->rotation.heading -= 128;
    if (TestEntityMapCollision((struct EntityBody *)self) < 0)
        MoveEntityWithMapCollision((struct EntityBody *)self);
    AddModelBodyHitSphere(self);
}

/* 0x800FB880 */
void SpinningPlatform_Variant1_ShakeOnSignal(Model *self)
{
    ++self->turnAcceleration;
    if (ReadAreaSignal((signed char)SPINNING_PLATFORM_DATA(self)->flagData.bytes.signal, 0) & 1) {
        int tilt = self->turnAcceleration & 1 ? 32 : -32;
        self->rotation.roll = (int16_t)tilt;
    } else {
        self->rotation.roll = 0;
    }
    self->rotation.heading -= 128;
    AddModelBodyHitSphere(self);
}

/* 0x800FB2AC */
void SpinningPlatform_Variant1_SetNearTarget(Model *self)
{
    uint8_t *step = &self->step;
    SpinningPlatformAnchor *anchor;
    LongVector rotationOutput;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
    RotateVectorY(&rotationOutput, anchor->heading, -5376, 0, -8192);
    data->modeData.target.targetX = (short)(rotationOutput.x >> 16) + anchor->x;
    data->modeData.target.targetZ = (short)(rotationOutput.z >> 16) + anchor->z;
    *step = 3;
    ENTITY_RESET_PHASE(self);
    SpinningPlatform_Variant1_MoveToCenterThenPause(self);
}

/* 0x800FB424 */
void SpinningPlatform_Variant1_SetFarTarget(Model *self)
{
    uint8_t *step = &self->step;
    SpinningPlatformAnchor *anchor;
    LongVector rotationOutput;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
    RotateVectorY(&rotationOutput, anchor->heading, -5376, 0, -20480);
    data->modeData.target.targetX = (short)(rotationOutput.x >> 16) + anchor->x;
    data->modeData.target.targetZ = (short)(rotationOutput.z >> 16) + anchor->z;
    *step = 5;
    ENTITY_RESET_PHASE(self);
    SpinningPlatform_Variant1_MoveToCenterThenPause(self);
}

/* 0x800FABF0 */
void UpdateSpinningPlatform_Variant2(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningPlatformVariant2States[self->state](self);
}

/* 0x800FAC74 */
void SpinningPlatform_Variant2_Init(Model *self)
{
    if (!AttachEntityModelVariant(self, g_spinningPlatformVariant2Models)) {
        RemoveModel(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    self->airborne = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->onEntity = 0;
    self->collisionShape = &g_spinningPlatformVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800FAD00 */
void SpinningPlatform_Variant2_FallAndSpin(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    switch (self->step) {
        case 0:
            self->velocity.y = 0;
            self->step = 1;
        case 1:
            self->position.components.y.value += self->velocity.y * 4096;
            self->velocity.y += 64;
            MoveAndRecordMapHits(self);
            if (data->flagData.bytes.flags & SPINNING_PLATFORM_CONTACT_FLOOR) {
                self->step = 2;
                self->airborne = 0;
                SetGameFlag(0x680);
            }
            break;
        case 2:
            break;
    }
    self->rotation.heading -= 128;
}

/* 0x800FB8FC */
void SpinningPlatform_Variant1_ShuttleBackAndForth(Model *self)
{
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    switch (self->step) {
        case 0:
            data->flagData.distance.lift = 4096;
            self->step = 1;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0, 0,
                                  self->velocity.z);
            data->flagData.distance.lift += self->velocity.z >> 4;
            if (data->flagData.distance.lift <= 0) {
                self->step = 2;
                self->turnAcceleration = 15;
            }
            break;
        case 2:
            if (--*(short *)&self->turnAcceleration == 0) {
                self->travelHeadingData.travelHeading ^= 0x800;
                self->step = 0;
            }
    }
    self->rotation.heading -= 128;
    AddModelBodyHitSphere(self);
}

/* 0x800FB348 */
void SpinningPlatform_Variant1_MoveToCenterThenPause(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityPosition target;
    self->rotation.roll = -self->rotation.roll;
    switch (self->phase) {
        case 0:
            self->velocity.z = 0;
            target.x.value = 0;
            target.z.value = 0xfe000000;
            self->travelHeadingData.travelHeading = (uint16_t)GetHeadingTo(&target, &self->position.coordinates);
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (SpinningPlatform_MoveTowardTargetWithShake(self)) {
                self->turnAcceleration = 45;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            --self->turnAcceleration;
            if ((int16_t)self->turnAcceleration == 0) {
                ENTITY_RESET_PHASE(self);
                ++self->step;
            }
            break;
    }
}

/* 0x800FB0A0 */
void SpinningPlatform_Variant1_RunVariant(Model *self)
{
    if (self->variant < 0x80) {
        g_spinningPlatformVariant1Kinds[self->variant](self);
        return;
    }
    DoNothing(self);
}
