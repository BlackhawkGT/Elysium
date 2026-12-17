#include "ps1_libc.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "models_props.h"
#include "player.h"
#include "scalar_types.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_data.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scene_data.h"
#include "sera.h"
#include "spawners.h"
#include "spinning_platform.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "math_macros.h"
#include "sound_names.h"
#include "entity_allocators.h"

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
