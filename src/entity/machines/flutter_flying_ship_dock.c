#include "angles.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "machine_hit_state_callbacks.h"
#include "machines_small.h"
#include "main_resource_bits.h"
#include "message_ids.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x80107144 */
CollisionShape g_flyingShipDockCollisionShape = { -32, 32, -180, 0, -32, 32 };

extern CollisionShape g_flutterCollisionShape;

typedef struct DustRingData {
    int32_t floorHeight;
} DustRingData;

/* 0x800ECF4C */
void UpdateFlutter(Actor *self)
{
    int attached;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->state == 0) {
        attached = AttachEntityModelVariant(self, &self->variant);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_flutterCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 1;
        SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    } else {
        StepPrimaryAnimation(self);
    }
    QueueCollisionProbe(self, 1, -1, 0);
}

/* 0x800ED430 */
void Flutter_SpawnDustRing(Actor *self)
{
    DustRingData *data;
    Unit *unit;
    int i;
    int radius;
    int angle;
    data = (DustRingData *)&self->data;
    if (self->subPhase == 0) {
        data->floorHeight = FindFloorHeightAt(&self->position.coordinates, 0, 0, 0xffff);
        self->subPhase++;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        if ((self->spawn.settings.spawnSetting2 & 7) == 0) {
            i = 0;
            do {
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->type = 3;
                    unit->subtype = 0;
                    unit->variant = 7;
                    unit->flags |= ENTITY_ACTIVE;
                    radius = (NEXT_RANDOM2() & 0xf) + 512;
                    angle = (i * 256 + (signed char)self->spawn.settings.spawnSetting2 * 16 + (NEXT_RANDOM2() & 0x1f)) &
                            ANGLE_MASK;
                    unit->spawn.values.spawnValue = angle;
                    unit->position.x =
                        self->position.components.x.parts.units + (g_sinCosPairs[angle][0] * radius >> 12);
                    unit->position.y = data->floorHeight - (NEXT_RANDOM2() & 0xf);
                    unit->position.z =
                        self->position.components.z.parts.units + (g_sinCosPairs[angle][1] * radius >> 12);
                }
                i++;
            } while (i < 16);
        }
        self->spawn.settings.spawnSetting2--;
    }
}

/* 0x800F0724 */
void Flutter_FlyingShipDock_WaitForDamageStage(Actor *self)
{
    if (AIRSHIP_DATA(self)->damageStageRaised != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0844 */
void Flutter_FlyingShipDock_Variant1_TiltAndSink(Actor *self)
{
    switch (self->step) {
        case 0:
            self->pitchSpeed = 0;
            self->rotation.roll = 0;
            self->step = 1;
        case 1:
            self->pitchSpeed += 2;
            if (self->pitchSpeed > 256) {
                self->pitchSpeed = 256;
            }
            self->rotation.roll += self->pitchSpeed >> 4;
            if (self->rotation.roll > 256) {
                self->rotation.roll = 256;
                self->step = 2;
                SetStageFlag(STAGE_FLAG_NINO_SHIP_DOCK_FLUTTER_SINKING);
            }
        case 2:
            self->velocity.y += 4;
            if (self->velocity.y > 512) {
                self->velocity.y = 512;
            }
            self->position.components.y.value += self->velocity.y * 4096;
            break;
    }
    StepPrimaryAnimation(self);
    Flutter_FlyingShipDock_EmitRisingSmoke(self, 2);
    if (self->position.components.y.parts.units > 5504) {
        RemoveActor(self);
    }
}

/* 0x800F009C */
void UpdateFlutter_FlyingShipDock_Variant1(Actor *self)
{
    ResidualVector capsuleStart;
    ResidualVector capsuleEnd;
    AirshipData *data;
    data = AIRSHIP_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterFlyingShipDockVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        capsuleStart = MakeHeadingVectorXZ(self->rotation.heading, 300);
        capsuleStart.x += self->position.components.x.parts.units;
        capsuleStart.y = self->position.components.y.parts.units;
        capsuleStart.z += self->position.components.z.parts.units;
        capsuleEnd = MakeHeadingVectorXZ(self->rotation.heading, -64);
        capsuleEnd.x += self->position.components.x.parts.units;
        capsuleEnd.y = self->position.components.y.parts.units;
        capsuleEnd.z += self->position.components.z.parts.units;
        AddHitCapsule(&capsuleStart.x, 140, &capsuleEnd.x, 140, &data->hit,
                      ((uint32_t)self->index << 24) | HIT_NO_LOCK_ON | HIT_CLASS_OBJECT | HIT_CAPSULE_3_POINTS,
                      HIT_NO_DANGER_WARNING | HIT_BODY);
        capsuleStart = MakeHeadingVectorXZ(self->rotation.heading, -384);
        capsuleStart.x += self->position.components.x.parts.units;
        capsuleEnd.x = capsuleStart.x;
        capsuleStart.z += self->position.components.z.parts.units;
        capsuleEnd.z = capsuleStart.z;
        capsuleStart.y = self->position.components.y.parts.units - 512;
        capsuleEnd.y = capsuleStart.y - 256;
        AddHitCapsule(&capsuleStart.x, 42, &capsuleEnd.x, 42, &data->hit,
                      ((uint32_t)self->index << 24) | HIT_NO_LOCK_ON | HIT_CLASS_OBJECT | HIT_CAPSULE_3_POINTS,
                      HIT_NO_DANGER_WARNING | HIT_BODY);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800F02BC */
void Flutter_FlyingShipDock_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, 0, 0);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->acceleration.y = -1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_flyingShipDockCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0744 */
void Flutter_FlyingShipDock_RockAndSettle(Actor *self)
{
    short swingLimit;
    int limit;
    int decrease;
    uint32_t roll;
    if (self->phase == 0) {
        self->pitchAcceleration = 192;
        self->acceleration.x = 192;
        ENTITY_START_PHASE(self, 1);
    }
    swingLimit = self->pitchAcceleration;
    roll = self->rotation.roll & ANGLE_MASK;
    limit = swingLimit;
    self->rotation.roll += (short)(self->acceleration.x >> 4);
    if (roll < ANGLE_180) {
        self->acceleration.x -= 24;
    }
    if (roll > ANGLE_180) {
        self->acceleration.x += 24;
    }
    if (self->acceleration.x > limit) {
        self->acceleration.x = limit;
    }
    if (self->acceleration.x < -limit) {
        self->acceleration.x = -limit;
    }
    if ((short)((self->rotation.roll ^ self->previousRotation.roll) & 0x800) != 0) {
        decrease = (int16_t)self->pitchAcceleration >> 2;
        swingLimit = self->pitchAcceleration - decrease;
        self->pitchAcceleration = swingLimit;
        if ((uint16_t)(swingLimit + 64) < 128) {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F097C */
void Flutter_FlyingShipDock_SpawnRisingSmoke(short *spot)
{
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->spawnFlags |= 2;
        smoke->type = 3;
        smoke->subtype = 0;
        smoke->variant = 0;
        smoke->position.components.x.parts.units = *spot;
        smoke->position.components.y.parts.units = spot[1];
        smoke->position.components.z.parts.units = spot[2];
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.values.spawnValue2 = 4;
    }
}

/* 0x800F0380 */
void Flutter_FlyingShipDock_Variant1_RunStep(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    AirshipData *data = AIRSHIP_DATA(self);
    uint32_t hit;
    int damage;
    int sound;
    data->damageStageRaised = 0;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && data->hitCooldown == 0) {
        sound = SOUND_ENEMY_HIT;
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            sound = SOUND_ENEMY_HIT_HARD;
            data->hitCooldown = 15;
        }
        PlaySoundAt(sound, &self->position.coordinates);
        if ((hit & HIT_FROM_PLAYER) != 0 && data->playerHitOnce == 0) {
            SpawnMessageTriggerVariant0(MESSAGE_NINO_SHIP_DOCK_HITTING_THE_FLUTTER);
            data->playerHitOnce = 1;
        }
        if (AddEntityLife(self, -damage) != 0) {
            if ((hit & HIT_FROM_PLAYER) != 0) {
                AdjustUpgradeCostMeter(-10000);
            }
            ENTITY_START_STATE(self, 2);
            Flutter_FlyingShipDock_Variant1_TiltAndSink(self);
            return;
        }
        switch (data->emitStage) {
            case 0:
                if (self->life <= (short)self->maxLife >> 1) {
                    data->emitStage = 1;
                    data->damageStageRaised = 1;
                }
                break;
            case 1:
                if (self->life <= (short)self->maxLife >> 2) {
                    data->emitStage = 2;
                    data->damageStageRaised = 1;
                    if ((hit & HIT_FROM_PLAYER) == 0) {
                        SpawnMessageTriggerVariant0(MESSAGE_NINO_SHIP_DOCK_SCREAM);
                    }
                }
                break;
        }
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    g_flutterFlyingShipDockVariant1Steps[self->step](self);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 32) {
        self->velocity.y = 32;
        self->acceleration.y = -1;
    }
    if (self->velocity.y < -32) {
        self->velocity.y = -32;
        self->acceleration.y = 1;
    }
    self->position.components.y.value += self->velocity.y * 4096;
    StepPrimaryAnimation(self);
    Flutter_FlyingShipDock_EmitRisingSmoke(self, data->emitStage);
}

/* 0x800F05BC */
void Flutter_FlyingShipDock_EmitRisingSmoke(Actor *self, int damageLevel)
{
    ResidualVector smokeSpot;
    switch (damageLevel) {
        case 1:
            if ((g_frameCounter & 7) == 0) {
                smokeSpot.x = self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z = self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
            }
            break;
        case 2:
            if ((g_frameCounter & 7) == 0) {
                smokeSpot.x = self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z = self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
                smokeSpot = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_45), 384);
                smokeSpot.x += self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z += self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
                smokeSpot = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_135), 640);
                smokeSpot.x += self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units;
                smokeSpot.z += self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
            }
            break;
    }
}
