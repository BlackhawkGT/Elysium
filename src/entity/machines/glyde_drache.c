#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "camera_orbit.h"
#include "collision_functions.h"
#include "collision_shape.h"
#include "common_model_functions.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drache_signed_motion.h"
#include "drache_small_steps.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_drache_ace_hover_spots.h"
#include "glyde_drache_ace_states.h"
#include "glyde_drache_attack_timer.h"
#include "glyde_drache_bomb.h"
#include "glyde_drache_cruise_states.h"
#include "glyde_drache_defense_cruise.h"
#include "glyde_drache_defense_states.h"
#include "glyde_drache_nino_cruise.h"
#include "glyde_drache_nino_defeat.h"
#include "glyde_drache_nino_roof_variant2.h"
#include "glyde_drache_player_turn.h"
#include "glyde_drache_scene_motion.h"
#include "glyde_drache_scene_steps.h"
#include "glyde_drache_state1.h"
#include "glyde_drache_steps.h"
#include "glyde_drache_variant3.h"
#include "glyde_drache_variant_flight.h"
#include "glyde_drache_vertical_speed.h"
#include "glyde_drache_wandering.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "main_resource_bits.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "pickup_states.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_approach_helpers.h"


uint8_t g_glydeDracheNinoRoofCruiseTimes[16] = { 60, 30, 60, 30, 60, 30, 60, 75, 60, 30, 60, 30, 60, 30, 60, 75 };

int16_t g_glydeDracheNinoRoofCruisePitches[8] = { 0, 16, 32, 0, 0, -16, -32, 0 };

uint8_t g_glydeDracheNinoRoofStraightTimes[16] = { 30, 10, 30, 45, 30, 30, 30, 45, 30, 30, 30, 45, 10, 30, 30, 45 };

uint8_t g_glydeDracheNinoRoofFiringTimes[16] = { 60, 90, 60, 75, 60, 75, 60, 90, 60, 75, 60, 90, 60, 75, 60, 90 };

int16_t g_dracheAceHoverSpots[10] = {
    1792, 1792, 1792, 768, -256, 1792, -256, 768, 1792, 768,
};

/* 0x80102884 */
uint8_t g_glydeDracheFiringTimes[16] = { 60, 75, 60, 45, 60, 45, 60, 75, 60, 45, 60, 75, 60, 45, 60, 75 };

/* 0x80104EB8 */
uint8_t g_glydeDracheCruiseTimes[16] = { 60, 75, 60, 45, 60, 45, 60, 75, 60, 45, 60, 75, 60, 45, 60, 75 };

/* 0x80104ED8 */
uint8_t g_glydeDracheStraightTimes[16] = { 20, 10, 20, 5, 10, 20, 10, 5, 10, 20, 10, 20, 10, 20, 5, 10 };

extern CollisionShape g_glydeDracheNinoRoofVariant2CollisionShape[2];

extern ModelFunc g_glydeDracheAceVariant2Steps[];

uint8_t g_glydeDracheDropDelays[16] = { 8, 8, 8, 30, 8, 30, 8, 30, 30, 8, 30, 8, 30, 8, 8, 8 };

extern ModelFunc g_glydeDracheAceRuminoaCityStates[4];

extern ModelFunc g_glydeDracheDefensePlatformVariant1States[];

/* 0x800F338C */
void GlydeDrache_DefensePlatform_Fight(Model *self)
{
    int damageResult;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    if ((self->spawn.settings.spawnSetting & 0xf) == 0) {
        self->travelHeadingData.targetX = g_player.position.components.x.parts.units;
        self->targetZData.targetZ = g_player.position.components.z.parts.units;
    }
    damageResult = GlydeDrache_ApplyDamage(self);
    switch (damageResult) {
        case 1:
            if ((data->status & 4) == 0 && (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            GlydeDrache_Destroy(self);
            return;
    }
    g_glydeDracheDefensePlatformSteps[self->step](self);
    if (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self)) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if (data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_DefensePlatform_TestMapCollision(self);
    if (data->waitTimerData.turning.countdown) {
        data->waitTimerData.turning.countdown--;
    }
}

/* 0x800F3A1C */
void GlydeDrache_NinoRoof_Variant2_FlyAndBank(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    g_glydeDracheNinoRoofVariant2Steps[self->step](self);
    if (data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) {
        RotateAroundPivot(self);
    }
    BankModelIntoTurn(self);
}

/* 0x800F4E0C */
uint8_t *GlydeDrache_SpawnGlydeBomb(Model *self, int amount)
{
    ResidualVector offset;
    Model *bomb;
    offset = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
    offset.y = 128;
    bomb = CreateStageModel();
    if (bomb != 0) {
        bomb->flags = 1;
        bomb->type = 0x22;
        bomb->subtype = 0;
        bomb->variant = 0;
        bomb->spawnFlags |= 2;
        bomb->position.components.x.parts.units = self->position.components.x.parts.units + (int16_t)offset.x;
        bomb->position.components.y.parts.units = self->position.components.y.parts.units + offset.y;
        bomb->position.components.z.parts.units = self->position.components.z.parts.units + (int16_t)offset.z;
        bomb->rotation.heading = self->rotation.heading;
        bomb->velocity.z = amount;
        PlaySoundAt(SOUND_GLYDE_BOMB_APPEAR, &self->position.coordinates);
    }
    return (uint8_t *)bomb;
}

/* 0x800F95B8 */
void GlydeDracheAce_Variant2_Descend(Model *self)
{
    self->velocity.y -= 22;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->velocity.y < 0) {
        self->velocity.y = 0;
        self->acceleration.y = -6;
        self->step++;
    }
}

/* 0x800F37E4 */
void GlydeDrache_PitchTowardTarget(Model *self, const EntityPosition *target, int step)
{
    unsigned angle = GetPitchTo(&self->position.coordinates, target);
    ApproachAngleByStep(&self->travelHeadingData.flightPitch, angle + ANGLE_180, step);
}

/* 0x800F50A0 */
void OscillateVerticalSpeed(Model *self)
{
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 96) {
        self->velocity.y = 96;
        self->acceleration.y = -6;
    }
    if (self->velocity.y < -96) {
        self->velocity.y = -96;
        self->acceleration.y = 6;
    }
}

/* 0x800F4D38 */
Actor *GlydeDrache_SpawnBirdbotPilotBehind(Model *self, uint8_t variant)
{
    ResidualVector offset;
    Actor *pilot;
    offset = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
    offset.y = 128;
    pilot = CreateActor();
    if (pilot != 0) {
        pilot->flags = 1;
        pilot->type = 0x2d;
        pilot->subtype = 1;
        pilot->variant = variant;
        pilot->spawnFlags |= 2;
        pilot->spawn.settings.spawnSetting = 0;
        pilot->position.components.x.parts.units = self->position.components.x.parts.units + offset.x;
        pilot->position.components.y.parts.units = self->position.components.y.parts.units + offset.y;
        pilot->position.components.z.parts.units = self->position.components.z.parts.units + offset.z;
        pilot->rotation.heading = self->rotation.heading + ANGLE_180;
    }
    return pilot;
}

/* 0x800F2224 */
void GlydeDracheAce_DiveAtPlayer(Model *self)
{
    EntityPosition target;
    EntityRotation rotation;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 0x24;
            data->climb = 48;
            data->moveFlags = (data->moveFlags | 3) & 0xd7;
            self->acceleration.z = -32;
            self->velocity.y = 0;
            self->acceleration.y = 6;
            self->travelHeadingData.travelHeading = self->rotation.heading;
            ENTITY_START_PHASE(self, 1);
        case 1:
            target = g_player.position.coordinates;
            self->velocity.z += 32;
            if (self->velocity.z > 0) {
                self->velocity.z = 0;
            }
            if (GlydeDracheAce_TurnTowardTarget(self, &target, 576, 24) == 0) {
                DecayTurnSpeed(self, 24);
                if (self->velocity.z == 0) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            OscillateVerticalSpeed(self);
            MovePositionAtHeading(&self->position.coordinates, self->travelHeadingData.travelHeading, 0,
                                  self->velocity.y, self->velocity.z);
            return;
        case 2:
            data->climb = 48;
            self->travelHeadingData.flightPitch = 0;
            self->targetZData.targetY = player->position.components.y.parts.units - 180;
            ENTITY_START_PHASE(self, 3);
            PlaySound(SOUND_GLYDE_DRACHE_ACE_DIVE);
        case 3:
            self->velocity.z -= 80;
            if (self->velocity.z < -1280) {
                self->velocity.z = -1280;
            }
            target.x.value = player->position.components.x.value;
            target.y.parts.units = self->targetZData.targetY;
            target.z.value = player->position.components.z.value;
            TurnModelTowardPoint(self, &target, 24);
            GlydeDrache_PitchTowardTarget(self, &target, 24);
            rotation.pitch = self->travelHeadingData.flightPitch;
            rotation.heading = self->rotation.heading;
            rotation.roll = 0;
            MovePositionByRotation(&self->position.coordinates, &rotation, 0, 0, self->velocity.z);
            if ((self->position.components.y.parts.units - self->targetZData.targetY < 0
                     ? (self->targetZData.targetY - self->position.components.y.parts.units) * 16
                     : (self->position.components.y.parts.units - self->targetZData.targetY) * 16) <=
                    -self->velocity.z ||
                (data->wallHits & 9)) {
                data->climb = -48;
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            target.x.value = self->position.components.x.value;
            target.y.parts.units = self->position.components.y.parts.units - 100;
            target.z.value = self->position.components.z.value;
            GlydeDrache_PitchTowardTarget(self, &target, 24);
            rotation.pitch = self->travelHeadingData.flightPitch;
            rotation.heading = self->rotation.heading;
            rotation.roll = 0;
            MovePositionByRotation(&self->position.coordinates, &rotation, 0, 0, self->velocity.z);
            if (((int)((uint32_t)self->position.components.y.parts.units - self->mapCollision) >= 0
                     ? (int)(((uint32_t)self->position.components.y.parts.units - self->mapCollision) * 16)
                     : (int)((self->mapCollision - (uint32_t)self->position.components.y.parts.units) * 16)) <
                -self->velocity.z) {
                data->waitTimerData.waitTimer = 240;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F6490 */
int GlydeDrache_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step)
{
    int angle = GetHeadingTo(target, &self->position.coordinates);
    return GlydeDrache_TurnTowardAngle(self, (unsigned)angle, limit, step);
}

/* 0x800F134C */
int GlydeDrache_NinoRoof_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step)
{
    int angle = GetHeadingTo(target, &self->position.coordinates);
    return GlydeDrache_TurnTowardAngle(self, (unsigned)angle, limit, step);
}

/* 0x800F33D0 */
int GlydeDracheAce_TurnTowardTarget(Model *self, const EntityPosition *target, int limit, int step)
{
    int angle = GetHeadingTo(target, &self->position.coordinates);
    return GlydeDrache_TurnTowardAngle(self, (unsigned)angle, limit, step);
}

/* 0x800F64E8 */
int GlydeDrache_TurnTowardAngle(Model *self, uint32_t angle, int limit, int acceleration)
{
    int delta;
    short turnSpeed;
    delta = ShortestAngleDelta12(self->rotation.heading, angle);
    if ((uint32_t)(delta * 16 + limit) <= (uint32_t)(limit * 2)) {
        return 0;
    }
    self->turnAcceleration = 0;
    if (delta < 0) {
        self->turnAcceleration = -acceleration;
    }
    if (delta > 0) {
        self->turnAcceleration = acceleration;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed > limit) {
        self->turnSpeed = limit;
    }
    if (self->turnSpeed < -limit) {
        self->turnSpeed = -limit;
    }
    return delta;
}

/* 0x800F54F4 */
int DecayTurnSpeed(Model *self, short amount)
{
    short turnSpeed;
    short *turnAcceleration = (short *)&self->turnAcceleration;
    if (self->turnSpeed < 0) {
        *turnAcceleration = amount;
    }
    if (self->turnSpeed > 0) {
        *turnAcceleration = -amount;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed == *turnAcceleration) {
        self->turnSpeed = 0;
        return 1;
    }
    return 0;
}

/* 0x800F43EC */
int DecayPitchTurnSpeed(Model *self, short amount)
{
    short pitchSpeed;
    short *pitchAcceleration = (short *)&self->pitchAcceleration;
    if ((short)self->pitchSpeed < 0) {
        *pitchAcceleration = amount;
    }
    if ((short)self->pitchSpeed > 0) {
        *pitchAcceleration = -amount;
    }
    self->rotation.pitch += (short)self->pitchSpeed >> 4;
    pitchSpeed = self->pitchSpeed + self->pitchAcceleration;
    self->pitchSpeed = pitchSpeed;
    if (pitchSpeed == *pitchAcceleration) {
        self->pitchSpeed = 0;
        return 1;
    }
    return 0;
}

/* 0x800F42A8 */
int TurnPitchTowardSmoothly(Model *self, uint32_t angle, int limit, int acceleration)
{
    int delta;
    short pitchSpeed;
    delta = ShortestAngleDelta12(self->rotation.pitch, angle);
    if ((uint32_t)(delta * 16 + limit) <= (uint32_t)(limit * 2)) {
        return 0;
    }
    self->pitchAcceleration = 0;
    if (delta < 0) {
        self->pitchAcceleration = -acceleration;
    }
    if (delta > 0) {
        self->pitchAcceleration = acceleration;
    }
    self->rotation.pitch += (short)self->pitchSpeed >> 4;
    pitchSpeed = self->pitchSpeed + self->pitchAcceleration;
    self->pitchSpeed = pitchSpeed;
    if (pitchSpeed > limit) {
        self->pitchSpeed = limit;
    }
    if ((short)self->pitchSpeed < -limit) {
        self->pitchSpeed = -limit;
    }
    return delta;
}

/* 0x800F00EC */
int GlydeDrache_KeepRangeFromTarget(Model *self, GlydeDracheData *data, const EntityPosition *target)
{
    int turnLimit = (signed char)data->waitTimerData.turning.turnLimit;
    int distance = GetDistanceXZ(&self->position.coordinates, target) - 2048;
    if ((unsigned)distance > 256) {
        if (distance > 128) {
            turnLimit = -16;
        }
        if (distance < -128) {
            turnLimit = 16;
        }
        if (self->targetZData.orbitAngle < 0) {
            turnLimit = -turnLimit;
        }
    }
    data->waitTimerData.turning.turnLimit = turnLimit;
    return turnLimit;
}

/* 0x800F0178 */
void GlydeDrache_NinoRoof_LeaveArea(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition center;
    short orbitAngle;
    int headingFromCenter;
    uint32_t random;
    short *forwardSpeed;
    center.x.value = 0;
    center.z.value = 0;
    headingFromCenter = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->velocity.y = 0;
            random = NEXT_RANDOM2();
            orbitAngle = -1024;
            if (random & 1) {
                orbitAngle = 1024;
            }
            self->targetZData.orbitAngle = orbitAngle;
            self->turnSpeed = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (GetDistanceXZ(&self->position.coordinates, &center) > 4864) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->velocity.y += 16;
            if (self->velocity.y > 256) {
                self->velocity.y = 256;
            }
            self->turnSpeed += 16;
            if (self->turnSpeed > 384) {
                self->turnSpeed = 384;
            }
            TurnEntityToward((struct EntityBody *)self, headingFromCenter + self->targetZData.orbitAngle,
                             self->turnSpeed >> 4);
            break;
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, -32, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    if (self->position.components.y.parts.units > -1536) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F4398 */
void GlydeDrache_UpdateAttackTimer(uint8_t *self, GlydeDracheData *data, int distance, int angleDelta)
{
    uint8_t timer = data->fireTimer;
    if (timer == 0) {
        if (data->waitTimerData.turning.countdown != 0 || (unsigned)(angleDelta + ANGLE_45) >= ANGLE_90 ||
            distance > 3000) {
            return;
        }
        NEXT_RANDOM2();
        data->fireTimer = g_glydeDracheFiringTimes[g_randomSeed & 0xf];
        return;
    }
    if ((timer & 3) == 0) {
        if ((timer & 7) != 0) {
            data->status |= 1;
        } else {
            data->status |= 2;
        }
    }
    data->fireTimer--;
    if (data->fireTimer == 0) {
        data->waitTimerData.turning.countdown = 150;
        data->moveFlags &= ~8;
    }
}

/* 0x800F65AC */
uint32_t UpdatePendulumSwing(Model *self)
{
    uint16_t oldRoll;
    short amplitude;
    short rollSpeed;
    uint32_t oldAngle;
    int limit;
    uint16_t *roll = (uint16_t *)&self->rotation.roll;
    oldRoll = self->rotation.roll;
    limit = (short)self->pitchAcceleration;
    rollSpeed = self->acceleration.x;
    oldAngle = oldRoll & ANGLE_MASK;
    self->rotation.roll = oldRoll + (short)(rollSpeed >> 4);
    if (oldAngle < ANGLE_180) {
        self->acceleration.x -= 512;
    }
    if (oldAngle > ANGLE_180) {
        self->acceleration.x += 512;
    }
    if (self->acceleration.x > limit) {
        self->acceleration.x = limit;
    }
    if (self->acceleration.x < -limit) {
        self->acceleration.x = -limit;
    }
    if ((short)((*roll ^ self->previousRotation.roll) & 0x800) != 0) {
        amplitude = self->pitchAcceleration;
        amplitude -= (short)(amplitude >> 2);
        self->pitchAcceleration = amplitude;
        if ((uint16_t)(amplitude + 64) < 128) {
            return 1;
        }
    }
    return 0;
}

/* 0x800F3828 */
void ApproachAngleByStep(int16_t *value, unsigned target, int step)
{
    int delta = ShortestAngleDelta12(*value, target);
    if ((unsigned)(delta + step) < (unsigned)(step * 2)) {
        *value = (int16_t)target;
    } else {
        int current = *value;
        if (delta <= 0) {
            current -= step;
        } else {
            current += step;
        }
        *value = (int16_t)current;
    }
}

/* 0x800F961C */
void GlydeDracheAce_Variant2_Hover(Model *self)
{
    OscillateVerticalSpeed(self);
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800F5160 */
int GlydeDrache_TurnTowardPoint(Model *self, const EntityPosition *target, int limit, int acceleration)
{
    int angle = GetHeadingTo(target, &self->position.coordinates);
    int delta = ShortestAngleDelta12(self->rotation.heading, angle);
    int16_t turnSpeed;
    self->turnAcceleration = 0;
    if (delta < 0) {
        self->turnAcceleration = -acceleration;
    }
    if (delta > 0) {
        self->turnAcceleration = acceleration;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed > limit) {
        self->turnSpeed = limit;
    }
    if (self->turnSpeed < -limit) {
        self->turnSpeed = -limit;
    }
    if ((unsigned)(delta * 16 + limit) <= (unsigned)(limit * 2)) {
        return 0;
    }
    return delta;
}

/* 0x800F53DC */
/* This version calls the Glyde helper, which tests tolerance after updating motion. */
void GlydeDrache_TurnTowardPlayer(Model *self, uint32_t maxTurnSpeed, int turnAcceleration)
{
    GlydeDrache_TurnTowardPoint(self, &g_player.position.coordinates, maxTurnSpeed, turnAcceleration);
}

/* 0x800F34FC */
void GlydeDrache_DefensePlatform_StartCruise(Model *self)
{
    GLYDE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    GlydeDrache_DefensePlatform_Cruise(self);
}

/* 0x800F58E0 */
void GlydeDrache_DefensePlatform_Variant1_StartFlight(Model *self)
{
    GLYDE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    GlydeDrache_FlyToFixedPoint(self);
}

/* 0x800EF6E4 */
void GlydeDrache_NinoRoof_StartCruise(Model *self)
{
    GLYDE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    GlydeDrache_NinoRoof_Cruise(self);
}

/* 0x800F6BB4 */
void GlydeDracheAce_Variant3_StartWandering(Model *self)
{
    GLYDE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -640;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    GlydeDracheAce_Variant3_WanderAndWatchPlayer(self);
}

/* 0x800F3FC0 */
void GlydeDrache_SwingInPlace(Model *self)
{
    int swingDone;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    if (self->phase == 0) {
        data->status = 0x1c;
        data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
        StartPendulumSwing(self);
        data->legTimer = 6;
        ENTITY_START_PHASE(self, 1);
    }
    swingDone = UpdatePendulumSwing(self);
    if (swingDone != 0 && --data->legTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}

/* 0x800EF72C */
void GlydeDrache_NinoRoof_Cruise(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    short *forwardSpeed;
    uint8_t timer;
    int distance;
    int angleToPlayer;
    EntityPosition target;
    target = g_player.position.coordinates;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            data->moveFlags = (data->moveFlags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->moveFlags &= ~8;
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheNinoRoofCruiseTimes[g_randomSeed & 0xf];
            NEXT_RANDOM2();
            self->travelHeadingData.flightPitch = g_glydeDracheNinoRoofCruisePitches[g_randomSeed & 7];
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            /* The original passes the player record here, not its position. */
            distance = GetDistanceXZ(&self->position.coordinates, (EntityPosition *)&g_player);
            angleToPlayer = ShortestAngleDelta12(
                self->rotation.heading, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates));
            if ((uint32_t)(angleToPlayer + ANGLE_45) < ANGLE_90 && distance <= 3000) {
                NEXT_RANDOM2();
                data->legTimer = g_glydeDracheNinoRoofFiringTimes[g_randomSeed & 0xf];
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            timer = data->legTimer;
            if ((timer & 3) == 0) {
                if ((timer & 7) != 0) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
        case 4:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheNinoRoofStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 5);
            data->moveFlags |= 8;
        case 5:
            if (--data->legTimer == 0 || (data->moveFlags & 8) == 0) {
                ENTITY_START_PHASE(self, 1);
                data->moveFlags &= ~8;
            } else {
                data->moveFlags |= 8;
            }
            break;
        case 6:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheNinoRoofStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 7);
        case 7:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
    }
    if ((data->moveFlags & 8) != 0) {
        DecayTurnSpeed(self, 16);
    } else if (GlydeDrache_NinoRoof_TurnTowardTarget(self, &target, 384, 16) == 0) {
        DecayTurnSpeed(self, 16);
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 1:
            target.x.value = 0;
            target.z.value = 0;
            if (GetDistanceXZ(&self->position.coordinates, &target) < 2048) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            self->step = 5;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800F4220 */
void GlydeDrache_AimAndFire(Model *self, GlydeDracheData *state)
{
    EntityPosition target = {0}; /* original stack */
    int distance;
    int angle;
    int angleDelta;
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    distance = GetDistanceXZ(&self->position.coordinates, &target);
    angle = GetHeadingTo(&target, &self->position.coordinates);
    angleDelta = ShortestAngleDelta12(self->rotation.heading, angle);
    switch (self->variant & 0xf) {
        case 0:
            if (state->fireTimer == 0) {
                if (state->waitTimerData.turning.countdown == 0 && (unsigned)(angleDelta + 384) < 768 &&
                    distance <= 1300) {
                    state->fireTimer = self->spawn.settings.spawnSetting2 << 2;
                    return;
                }
            } else {
                if ((state->fireTimer & 3) == 0) {
                    GlydeDrache_SpawnGlydeBomb(self, self->velocity.z >> 2);
                }
                if (--state->fireTimer == 0) {
                    state->waitTimerData.turning.countdown = 150;
                    state->moveFlags &= ~8;
                }
            }
            break;
        case 1:
            if ((unsigned)(angleDelta + 768) < 1536 && distance <= 1024) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 2:
            GlydeDrache_UpdateAttackTimer((uint8_t *)self, state, distance, angleDelta);
            return;
    }
}

/* 0x800F3544 */
void GlydeDrache_DefensePlatform_Cruise(Model *self)
{
    GlydeDracheData *data;
    EntityPosition *position;
    short *forwardSpeed;
    uint8_t timer;
    int value;
    EntityPosition target;
    data = GLYDE_DRACHE_DATA(self);
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    switch (self->phase) {
        case 0:
            data->status = 0x20;
            data->moveFlags = (data->moveFlags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheCruiseTimes[g_randomSeed & 0xf];
            NEXT_RANDOM2();
            data->waitTimerData.turning.turnLimit = g_glydeDracheTurnLimits[g_randomSeed & 7].limit;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            value = self->spawn.settings.spawnSetting & 0xf;
            if (value == 0 || value == 2) {
                position = &self->position.coordinates;
                /* The original passes the player record here, not its position. */
                value = GetDistanceXZ(position, (EntityPosition *)&g_player);
                if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading,
                                                    GetHeadingTo(&g_player.position.coordinates, position)) +
                               ANGLE_45) < ANGLE_90 &&
                    value <= 3000) {
                    NEXT_RANDOM2();
                    data->legTimer = g_glydeDracheFiringTimes[g_randomSeed & 0xf];
                    ENTITY_START_PHASE(self, 3);
                    PlaySoundAt(SOUND_GLYDE_DRACHE_ATTACK, position);
                }
            }
            break;
        case 3:
            timer = data->legTimer;
            if ((timer & 3) == 0) {
                if ((timer & 7) != 0) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 6);
            }
            break;
        case 4:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheStraightTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 5);
            data->moveFlags |= 8;
        case 5:
            if (--data->legTimer == 0 || (data->moveFlags & 8) == 0) {
                ENTITY_START_PHASE(self, 1);
                data->moveFlags &= ~8;
            } else {
                data->moveFlags |= 8;
            }
            break;
        case 6:
            NEXT_RANDOM2();
            data->legTimer = g_glydeDracheCruiseTimes[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 7);
        case 7:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
    }
    if ((data->moveFlags & 8) != 0) {
        DecayTurnSpeed(self, 16);
    } else if (TurnTowardTargetSmoothly(self, &target, (signed char)data->waitTimerData.turning.turnLimit + 512, 16) ==
               0) {
        DecayTurnSpeed(self, 16);
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    if ((data->moveFlags & 8) != 0 && (data->wallHits & 6) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        data->waitTimerData.turning.turnLimit = data->wallHits;
    }
    GlydeDrache_AimAndFire(self, data);
    GlydeDrache_FlyAwayWhenSignaled(self);
}

/* 0x800F7910 */
void GlydeDrache_HoverAroundHeight(Model *self, int heightAdjust)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int difference = (int)self->position.components.y.parts.units - ((int)(int16_t)self->mapCollision - heightAdjust);
    if ((data->moveFlags & 4) == 0) {
        if ((data->moveFlags & 3) == 0) {
            OscillateVerticalSpeed(self);
        }
        if (difference > 50) {
            *(volatile int16_t *)&self->acceleration.y = -16;
            data->moveFlags |= 4;
        }
        if (difference < -50) {
            *(volatile int16_t *)&self->acceleration.y = 16;
            data->moveFlags |= 4;
            return;
        }
    } else if (GlydeDrache_SwingVerticalSpeed(self, 512, difference) != 0) {
        data->climb = 48;
        data->moveFlags &= ~4;
        if (self->acceleration.y <= 0) {
            self->acceleration.y = 6;
        } else {
            self->acceleration.y = -6;
        }
    }
}

/* 0x800F79FC */
int GlydeDrache_SwingVerticalSpeed(Model *self, int speed, int limit)
{
    int projected;
    if (self->acceleration.y == (int16_t)limit) {
        self->acceleration.y = -self->acceleration.y;
    }
    projected = ComputeFixedPointProjectionTerm(self->velocity.y, -self->acceleration.y) >> 16;
    if (self->acceleration.y > 0) {
        limit = -limit;
    }
    if (limit > projected) {
        if (ApproachVerticalSpeed(self, speed) != 0) {
            self->velocity.y = self->acceleration.y > 0 ? speed : -speed;
        }
    } else if (ApproachVerticalSpeed(self, 0) != 0) {
        self->velocity.y = 0;
        return 1;
    }
    return 0;
}

/* 0x800F7720 */
void GlydeDracheAce_Variant3_TakeOffFromSpot(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int i;
    switch (self->phase) {
        case 0:
            data->status = 0x8c;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (g_dracheAceTakenSpotCount < 4) {
                g_dracheAceTakenSpotCount++;
                data->legTimer = (rand() & 0x1f) + 16;
                ENTITY_START_PHASE(self, 2);
                for (i = 0; i < 4; i++) {
                    if ((g_dracheAceTakenSpots & 1 << i) == 0) {
                        g_dracheAceTakenSpots |= (uint8_t)(1 << i);
                        break;
                    }
                }
                self->airborne = i;
                i <<= 1;
                self->travelHeadingData.targetX = g_dracheAceHoverSpots[i];
                i++;
                self->targetZData.targetZ = g_dracheAceHoverSpots[i];
                return;
            }
            break;
        case 2:
            if (--data->legTimer == 0) {
                ENTITY_START_PHASE(self, 3);
                SpawnEightRisingSmokeOnFloor(self);
                PlaySoundAt(SOUND_GLYDE_DRACHE_ACE_TAKEOFF, &self->position.coordinates);
                return;
            }
            break;
        case 3:
            self->velocity.y -= 8;
            if (self->velocity.y <= -256) {
                self->velocity.y = -256;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.parts.units <= -1408) {
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            self->velocity.y += 32;
            if (self->velocity.y >= 0) {
                self->velocity.y = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    }
}

/* 0x800F06A4 */
void GlydeDrache_NinoRoof_SpinAndCrash(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    Model *spawned;
    EntityPosition *position;
    int collision;
    switch (self->step) {
        case 0:
            data->status = 0x1c;
            CountEnemyDefeat();
            if (self->turnSpeed > 0) {
                self->turnAcceleration = 128;
            } else {
                *(int16_t *)&self->turnAcceleration = -128;
            }
            if (self->rotation.roll > 0) {
                self->pitchSpeed = 64;
            } else {
                *(int16_t *)&self->pitchSpeed = -64;
            }
            self->velocity.y = 0;
            self->travelHeadingData.travelHeading = self->rotation.heading;
            self->acceleration.y = 4;
            data->legTimer = 90;
            self->step = 1;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 512) {
                self->velocity.y = 512;
            }
            self->turnSpeed += self->turnAcceleration;
            self->rotation.heading += self->turnSpeed >> 4;
            if (self->turnSpeed > 2048) {
                self->turnSpeed = 2048;
            }
            if (self->turnSpeed < -2048) {
                self->turnSpeed = -2048;
            }
            if ((uint16_t)(self->rotation.roll + ANGLE_45) < ANGLE_90) {
                self->rotation.roll += self->pitchSpeed;
            }
            position = &self->position.coordinates;
            MovePositionAtHeading(position, self->travelHeadingData.travelHeading, 0, self->velocity.y,
                                  self->velocity.z);
            collision = TestEntityMapCollision(self);
            if (collision < 0) {
                QueueMapPieceHit(collision, 0xff);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if (collision < 0) {
                    *position = self->previousPosition;
                }
                if ((collision & COLLISION_WALL) != 0) {
                    self->velocity.z = 0;
                }
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->velocity.y = 0;
                }
                if ((uint16_t)(self->rotation.roll + 256) > ANGLE_45) {
                    self->step = 2;
                }
            }
            if (--data->legTimer == 0) {
                self->step = 2;
            }
            break;
        case 2:
            spawned = CreateCommonModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 7;
                spawned->spawnFlags |= 2;
                spawned->subtype = 0;
                spawned->variant = 0;
                spawned->position = self->position;
                spawned->spawn.values.spawnValue = 0xc0;
                spawned->spawn.values.spawnValue2 = 4;
            }
            DropPickups(&self->position.coordinates, g_entityVariantStats[self->type]->dropTable);
            RemoveModel(self);
            return;
    }
    if ((data->legTimer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
    if (data->legTimer < 75) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
}

/* 0x800F6A3C */
void GlydeDracheAce_Variant3_Fight(Model *self)
{
    int damageResult;
    GlydeDracheWork *work = (GlydeDracheWork *)&self->data;
    GlydeDracheData *data = &work->fields;
    if ((self->spawn.settings.spawnSetting & 0xf) == 0) {
        Player *player = &g_player;
        self->travelHeadingData.targetX = player->position.components.x.parts.units;
        self->targetZData.targetZ = player->position.components.z.parts.units;
    }
    damageResult = GlydeDrache_ApplyDamage(self);
    switch (damageResult) {
        case 1:
            if ((work->words.motionFlags & 0x1004) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            GlydeDracheAce_Variant3_DefeatSequence(self);
            return;
    }
    g_glydeDracheAceVariant3Steps[self->step](self);
    if (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self)) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_NO_MAP_COLLISION) == 0) {
        if (data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) {
            RotateAroundPivot(self);
        }
        GlydeDrache_TurnTowardHeading(self);
        GlydeDracheAce_TestMapCollision(self);
        if (data->waitTimerData.turning.countdown) {
            data->waitTimerData.turning.countdown--;
        }
    }
}

/* 0x800F5318 */
int GlydeDrache_TurnAwayFromTarget(Model *self, const EntityPosition *target, int limit, int acceleration)
{
    int angle = GetHeadingTo(target, &self->position.coordinates);
    int delta = ShortestAngleDelta12(self->rotation.heading, angle);
    short turnSpeed;
    self->turnAcceleration = 0;
    if (delta < 0) {
        self->turnAcceleration = acceleration;
    }
    if (delta > 0) {
        self->turnAcceleration = -acceleration;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed > limit) {
        self->turnSpeed = limit;
    }
    if (self->turnSpeed < -limit) {
        self->turnSpeed = -limit;
    }
    return delta;
}

/* 0x800F0F2C */
uint8_t *GlydeDrache_SpawnGlydeBombWithoutSound(Model *self, int amount)
{
    ResidualVector offset;
    Model *bomb;
    offset = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + ANGLE_180), 144);
    offset.y = 128;
    bomb = CreateStageModel();
    if (bomb != 0) {
        bomb->flags = 1;
        bomb->type = 0x22;
        bomb->subtype = 0;
        bomb->variant = 0;
        bomb->spawnFlags |= 2;
        bomb->position.components.x.parts.units = self->position.components.x.parts.units + (int16_t)offset.x;
        bomb->position.components.y.parts.units = self->position.components.y.parts.units + offset.y;
        bomb->position.components.z.parts.units = self->position.components.z.parts.units + (int16_t)offset.z;
        bomb->rotation.heading = self->rotation.heading;
        bomb->velocity.z = amount;
    }
    return (uint8_t *)bomb;
}

/* 0x800F5434 */
void GlydeDrache_Destroy(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    Model *spawned;
    EntityPosition *position;
    int collision;
    switch (self->step) {
        case 0:
            data->status = 0x1c;
            CountEnemyDefeat();
            if (self->turnSpeed > 0) {
                self->turnAcceleration = 128;
            } else {
                *(int16_t *)&self->turnAcceleration = -128;
            }
            if (self->rotation.roll > 0) {
                self->pitchSpeed = 64;
            } else {
                *(int16_t *)&self->pitchSpeed = -64;
            }
            self->velocity.y = 0;
            self->travelHeadingData.travelHeading = self->rotation.heading;
            self->acceleration.y = 4;
            data->legTimer = 90;
            self->step = 1;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 512) {
                self->velocity.y = 512;
            }
            self->turnSpeed += self->turnAcceleration;
            self->rotation.heading += self->turnSpeed >> 4;
            if (self->turnSpeed > 2048) {
                self->turnSpeed = 2048;
            }
            if (self->turnSpeed < -2048) {
                self->turnSpeed = -2048;
            }
            if ((uint16_t)(self->rotation.roll + ANGLE_45) < ANGLE_90) {
                self->rotation.roll += self->pitchSpeed;
            }
            position = &self->position.coordinates;
            MovePositionAtHeading(position, self->travelHeadingData.travelHeading, 0, self->velocity.y,
                                  self->velocity.z);
            collision = TestEntityMapCollision(self);
            if (collision < 0) {
                QueueMapPieceHit(collision, 0xff);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if (collision < 0) {
                    *position = self->previousPosition;
                }
                if ((collision & COLLISION_WALL) != 0) {
                    self->velocity.z = 0;
                }
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->velocity.y = 0;
                }
                if ((uint16_t)(self->rotation.roll + 256) > ANGLE_45) {
                    self->step = 2;
                }
            }
            if (--data->legTimer == 0) {
                self->step = 2;
            }
            break;
        case 2:
            spawned = CreateCommonModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 7;
                spawned->spawnFlags |= 2;
                spawned->subtype = 0;
                spawned->variant = 0;
                spawned->position = self->position;
                spawned->spawn.values.spawnValue = 0xc0;
                spawned->spawn.values.spawnValue2 = 4;
            }
            RemoveModel(self);
            return;
    }
    if ((data->legTimer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
    if (data->legTimer < 75) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
}

/* 0x800ED990 */
void GlydeDracheAce_RuminoaCity_Defeated(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    Model *spawned;
    EntityPosition *position;
    int collision;
    switch (self->step) {
        case 0:
            data->status = 0x1c;
            CountEnemyDefeat();
            if (self->turnSpeed > 0) {
                DRACHE_SIGNED_MOTION(self).turnAcceleration = 128;
            } else {
                DRACHE_SIGNED_MOTION(self).turnAcceleration = -128;
            }
            if (self->rotation.roll > 0) {
                DRACHE_SIGNED_MOTION(self).pitchSpeed = 64;
            } else {
                DRACHE_SIGNED_MOTION(self).pitchSpeed = -64;
            }
            self->velocity.y = 0;
            self->travelHeadingData.travelHeading = self->rotation.heading;
            self->acceleration.y = 4;
            data->legTimer = 90;
            self->step = 1;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y < 256) {
                self->velocity.y = 256;
            }
            self->turnSpeed += self->turnAcceleration;
            self->rotation.heading += self->turnSpeed >> 4;
            if (self->turnSpeed > 2048) {
                self->turnSpeed = 2048;
            }
            if (self->turnSpeed < -2048) {
                self->turnSpeed = -2048;
            }
            if ((uint16_t)(self->rotation.roll + ANGLE_45) < ANGLE_90) {
                self->rotation.roll += self->pitchSpeed;
            }
            position = &self->position.coordinates;
            MovePositionAtHeading(position, self->travelHeadingData.travelHeading, 0, self->velocity.y,
                                  self->velocity.z);
            collision = TestEntityMapCollision((EntityBody *)self);
            if (collision < 0) {
                QueueMapPieceHit(collision, 0xff);
                collision = MoveEntityWithMapCollision((struct EntityBody *)self);
                if (collision < 0) {
                    *position = self->previousPosition;
                }
                if ((collision & COLLISION_WALL) != 0) {
                    self->velocity.z = 0;
                }
                if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                    self->velocity.y = 0;
                }
                if ((uint16_t)(self->rotation.roll + 256) > ANGLE_45) {
                    self->step = 2;
                }
            }
            if (--data->legTimer == 0) {
                self->step = 2;
            }
            break;
        case 2:
            spawned = CreateCommonModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 7;
                spawned->spawnFlags |= 2;
                spawned->subtype = 0;
                spawned->variant = 0;
                spawned->position = self->position;
                spawned->spawn.values.spawnValue = 0xc0;
                spawned->spawn.values.spawnValue2 = 4;
            }
            RemoveModel(self);
            return;
    }
    if ((data->legTimer & 1) == 0) {
        spawned = CreateStageModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 3;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units = self->position.components.x.parts.units;
            spawned->position.components.y.parts.units = self->position.components.y.parts.units;
            spawned->position.components.z.parts.units = self->position.components.z.parts.units;
            spawned->spawn.settings.spawnSetting = 0;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.values.spawnValue2 = 4;
        }
    }
    if (data->legTimer < 75) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
}

/* 0x800F3B6C */
void GlydeDrache_AccelerateForward(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    int16_t *forwardSpeed;
    int reachedLimit;
    if (self->phase == 0) {
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & 0xd7;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    forwardSpeed = &self->velocity.z;
    reachedLimit = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (reachedLimit != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
}

/* 0x800ED884 */
void GlydeDracheAce_RuminoaCity_MoveForward(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & 0xd7;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
}

/* 0x800ED8E0 */
void GlydeDracheAce_RuminoaCity_FollowSceneCues(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EventScene *scene = &g_eventScene;
    switch (scene->cue) {
        case 1:
            if (self->phase == 0) {
                data->status = 0;
                data->moveFlags = (data->moveFlags | 3) & 0xd7;
                self->acceleration.z = -32;
                ENTITY_START_PHASE(self, 1);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -256);
            break;
        case 2:
            if (scene->cueTime == 1) {
                self->scale.x = self->scale.y = self->scale.z = 512;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -64);
            break;
    }
}

/* 0x800F0CFC */
int GlydeDrache_NinoRoof_TestMapCollision(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[40];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned hits = 0;
    uint32_t result =
        TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if (result & COLLISION_OFF_MAP) {
        hits = 0x10;
    }
    if ((int32_t)result < 0) {
        hits |= 8;
        if (!(data->moveFlags & GLYDE_DRACHE_NO_WALL_COLLISION)) {
            uint32_t wallResult = ResolveEntityMapCollision((struct EntityBody *)self, 2);
            if (wallResult & COLLISION_WALL) {
                hits |= 1;
            }
        }
    }
    data->wallHits = (uint8_t)hits;
    return 0;
}

/* 0x800F2D4C */
int GlydeDrache_CheckMapCollision(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[40];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned hits = 0;
    uint32_t result;
    if (!(data->status & GLYDE_DRACHE_NO_MAP_COLLISION)) {
        result = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
        if (result & COLLISION_OFF_MAP) {
            hits = 0x10;
        }
        if ((int32_t)result < 0) {
            hits |= 8;
            if (!(data->moveFlags & GLYDE_DRACHE_NO_WALL_COLLISION)) {
                uint32_t wallResult = ResolveEntityMapCollision((struct EntityBody *)self, 2);
                if (wallResult & COLLISION_WALL) {
                    hits |= 1;
                }
                if (wallResult & (COLLISION_FLOOR | COLLISION_CEILING)) {
                    hits |= 0x20;
                }
            }
        }
    }
    data->wallHits = (uint8_t)hits;
    return 0;
}

/* 0x800EF4EC */
void GlydeDrache_NinoRoof_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    stats = VariantStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheNinoRoofCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    self->mapCollision = self->position.components.y.parts.units + 1200;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    if (self->variant != 0) {
        self->step = 2;
    }
}

/* 0x800F3968 */
void GlydeDrache_NinoRoof_Variant2_Init(Model *self)
{
    EntityStats *stats;
    int life;
    uint8_t variant;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    variant = 1;
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    stats = g_entityVariantStats[self->type];
    life = stats[1].life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheNinoRoofVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F30D8 */
void UpdateGlydeDrache_DefensePlatform(Model *self)
{
    GlydeDracheData *data;
    EntityStats *stats = g_entityVariantStats[self->type];
    PaddedShortVector hitCenter;
    unsigned flags;
    uint32_t noLockOn;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    data = GLYDE_DRACHE_DATA(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeDracheDefensePlatformStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        flags = data->status;
        if (flags & 1) {
            GlydeDrache_FireShotAtPlayer(self, 0, 96);
        }
        if (flags & 2) {
            GlydeDrache_FireShotAtPlayer(self, 1, 96);
        }
        data->status &= ~3;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units;
        hitCenter.z = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        noLockOn = ((data->status & GLYDE_DRACHE_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((unsigned)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                         (stats->hitStrength << 9) | 0x32,
                     stats->contactDamage | HIT_BODY);
        AddShadow(self, 192, 256, 0);
    }
}

/* 0x800F17DC */
void UpdateGlydeDracheAce(Model *self)
{
    GlydeDracheData *data;
    int flags;
    EntityStats *stats;
    uint32_t noLockOn;
    ShortVector hitCenter;
    data = GLYDE_DRACHE_DATA(self);
    stats = &g_entityVariantStats[self->type][1];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeDracheAceStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
            self->spawn.settings.spawnSetting4--;
        }
        flags = data->status;
        if ((flags & 1) != 0) {
            GlydeDrache_FireStraightBulletAtPlayer(self, 0, 96);
        }
        if ((flags & 2) != 0) {
            GlydeDrache_FireStraightBulletAtPlayer(self, 1, 96);
        }
        data->status &= ~3;
        hitCenter.x = self->position.coordinates.x.parts.units;
        hitCenter.y = self->position.coordinates.y.parts.units;
        hitCenter.z = self->position.coordinates.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        noLockOn = ((flags & GLYDE_DRACHE_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
        if ((flags & 0x20) == 0) {
            AddHitSphere(&hitCenter.x, &data->hit,
                         ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             (stats->hitStrength << 9) | 0x32,
                         stats->contactDamage | HIT_BODY);
        } else {
            AddHitSphere(&hitCenter.x, &data->hit,
                         ((uint32_t)self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x3a,
                         stats->shotDamage | HIT_BODY | HIT_KNOCKDOWN);
        }
        AddShadow((EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800EFB30 */
void GlydeDrache_NinoRoof_ClimbAroundCenter(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition center;
    short orbitAngle;
    int headingFromCenter;
    uint32_t random;
    data->moveFlags |= 1;
    center.x.value = 0;
    center.z.value = 0;
    headingFromCenter = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            data->climb = 48;
            data->moveFlags |= 3;
            data->moveFlags &= ~GLYDE_DRACHE_NO_WALL_COLLISION;
            self->velocity.y = -256;
            self->velocity.z = -1024;
            *(uint32_t *)&self->acceleration = 0;
            self->acceleration.z = -32;
            self->pitchSpeed = 0;
            random = NEXT_RANDOM2();
            orbitAngle = -0x4000;
            if (random & 1) {
                orbitAngle = 0x4000;
            }
            self->targetZData.orbitAngle = orbitAngle;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (self->position.components.y.parts.units <= -3200) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->velocity.y += 16;
            if (self->velocity.y >= 0) {
                self->velocity.y = 0;
                if (self->variant < 2) {
                    self->step = 0;
                } else {
                    self->step = 3;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    self->rotation.heading = headingFromCenter + (self->targetZData.orbitAngle >> 4);
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, -1024);
}

/* 0x800F9528 */
void GlydeDracheAce_Variant2_DescendAndHover(Model *self)
{
    ENTITY_HANDLER(self, g_glydeDracheAceVariant2Steps, step)(self);
}

/* 0x800F6040 */
uint8_t *GlydeDrache_SpawnBirdbot(Model *self, int variant, int angle, uint32_t stageFlag)
{
    ResidualVector offset;
    Actor *birdbot;
    offset = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + ANGLE_180), 144);
    offset.y = 128;
    birdbot = CreateActor();
    if (birdbot != 0) {
        birdbot->flags = 1;
        birdbot->type = 0x2d;
        birdbot->subtype = 1;
        birdbot->variant = variant;
        birdbot->spawnFlags |= 2;
        birdbot->spawn.settings.spawnSetting = 0;
        birdbot->spawn.settings.spawnSetting4 = (uint8_t)stageFlag;
        birdbot->position.components.x.parts.units = self->position.components.x.parts.units + (uint16_t)offset.x;
        birdbot->position.components.y.parts.units = self->position.components.y.parts.units + (uint16_t)offset.y;
        birdbot->position.components.z.parts.units = self->position.components.z.parts.units + (uint16_t)offset.z;
        birdbot->rotation.heading = angle;
        ClearStageFlag(stageFlag);
        TrackCountingSpawn(birdbot, stageFlag);
    }
    return (uint8_t *)birdbot;
}

/* 0x800F3BF0 */
void GlydeDrache_BankingTurn(Model *self)
{
    LongVector move;
    if (self->phase == 0) {
        if (GlydeDrache_TurnTowardAngle(self, 3584, 576, 24) == 0) {
            self->phase = 1;
            DecayTurnSpeed(self, 24);
        }
    } else {
        DecayTurnSpeed(self, 24);
    }
    switch (self->subPhase) {
        case 0:
            *(short *)&self->pitchSpeed = -768;
            self->rotation.pitch = -128;
            self->subPhase++;
            self->velocity.z = -384;
        case 1:
            if (TurnPitchTowardSmoothly(self, -512, 768, 128) == 0) {
                self->subPhase++;
                DecayPitchTurnSpeed(self, 128);
            }
            break;
        case 2:
            if (TurnPitchTowardSmoothly(self, 512, 768, 128) == 0) {
                self->subPhase++;
                DecayPitchTurnSpeed(self, 128);
                PlaySoundAlways(SOUND_GLYDE_DRACHE_ACE_DIVE);
            }
            break;
        case 3:
            DecayPitchTurnSpeed(self, 128);
            break;
    }
    if (g_eventSceneCueTime < 50) {
        move = RotateVectorYXZ(&self->rotation, 0, 0, self->velocity.z);
        self->position.components.y.value += move.y;
        if (self->position.components.y.value > -0xc000000) {
            self->position.components.y.value = -0xc000000;
        }
    }
}

/* 0x800F7F8C */
void UpdateNinoProtectedStructure(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ModelHitData *data;
    int firstCapsule;
    uint32_t capsuleCount;
    int16_t *capsule;
    NinoProtectedStructureSetting *settings;
    int16_t(*capsules)[8];
    data = MODEL_HIT_DATA(self);
    capsules = g_ninoProtectedStructureHitCapsules;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ninoProtectedStructureStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        settings = &g_ninoProtectedStructureSettings[self->variant];
        firstCapsule = settings->firstCapsule;
        capsuleCount = settings->capsuleCount;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        capsule = capsules[firstCapsule];
        data->hit.z = self->previousPosition.z.parts.units;
        if (settings->hitKinds != 0) {
            while (capsuleCount-- > 0) {
                AddHitCapsule(capsule, capsule[3] >> 2, capsule + 4, capsule[3] >> 2, &data->hit,
                              (uint32_t)self->index << 24 | (HIT_RECORD_CONTACT_POINT | 0x1000), 0);
                capsule += 8;
            }
        }
    }
}

/* 0x800EFCBC */
void GlydeDrache_NinoRoof_CircleAndDropBirdbots(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    EntityPosition center;
    EntityPosition behind;
    ResidualVector behindStep;
    short centerHeading;
    int heading;
    int quarterHeading;
    int delta;
    uint32_t freeSpots;
    int spot;
    if ((signed char)self->spawn.settings.spawnSetting == 2) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
        GlydeDrache_NinoRoof_LeaveArea(self);
        return;
    }
    center.x.value = 0;
    center.z.value = 0;
    centerHeading = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            *(short *)&self->turnAcceleration = self->targetZData.orbitAngle > 0 ? -96 : 96;
            self->travelHeadingData.distance = (GetDistanceXZ(&self->position.coordinates, &center) + 2048) >> 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (abs(self->targetZData.orbitAngle) > 0x2000) {
                self->targetZData.orbitAngle += self->turnAcceleration;
            }
            if (GetDistanceXZ(&self->position.coordinates, &center) < self->travelHeadingData.distance) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            self->targetZData.orbitAngle -= self->turnAcceleration;
            if (abs(self->targetZData.orbitAngle) >= 0x4000) {
                self->targetZData.orbitAngle = self->targetZData.orbitAngle > 0 ? 0x4000 : -0x4000;
                data->waitTimerData.turning.turnLimit = 0;
                behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
                behind = self->position.coordinates;
                behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
                behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
                self->travelHeadingData.targetHeading = GetHeadingTo(&center, &behind);
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
            behind = self->position.coordinates;
            behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
            behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
            heading = GetHeadingTo(&center, &behind);
            quarterHeading = (heading + ANGLE_45) & 0xc00;
            delta = ShortestAngleDelta12(heading, quarterHeading);
            if ((delta == 0 ||
                 (delta ^ ShortestAngleDelta12(self->travelHeadingData.targetHeading, quarterHeading)) < 0) &&
                data->waitTimerData.turning.countdown == 0) {
                spot = 1;
                for (freeSpots = g_stageSharedValues.ninoRoof.birdbotSpots; freeSpots != 0; freeSpots >>= 1, spot++) {
                    if (freeSpots & 1) {
                        break;
                    }
                }
                if (freeSpots != 0) {
                    if (GlydeDrache_SpawnBirdbot(self, 0, quarterHeading, spot) != 0) {
                        g_stageSharedValues.ninoRoof.birdbotsDropped++;
                    }
                    NEXT_RANDOM2();
                    data->waitTimerData.turning.countdown = g_glydeDracheDropDelays[g_randomSeed & 0xf];
                } else {
                    self->spawn.settings.spawnSetting = 0;
                    ENTITY_START_PHASE(self, 4);
                }
            }
            self->travelHeadingData.targetHeading = heading;
            GlydeDrache_KeepRangeFromTarget(self, data, &center);
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting != 0) {
                behindStep = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_180), 144);
                behind = self->position.coordinates;
                behind.x.value = (uint32_t)behind.x.value + (short)behindStep.x * 0x10000;
                behind.z.value = (uint32_t)behind.z.value + (short)behindStep.z * 0x10000;
                self->travelHeadingData.targetHeading = GetHeadingTo(&center, &behind);
                ENTITY_START_PHASE(self, 3);
            }
            GlydeDrache_KeepRangeFromTarget(self, data, &center);
            break;
    }
    self->rotation.heading =
        (signed char)data->waitTimerData.turning.turnLimit + (centerHeading + (self->targetZData.orbitAngle >> 4));
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -1024);
}

/* 0x800F2A60 */
uint8_t *GlydeDrache_FireStraightBulletAtPlayer(Model *self, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = self->rotation.pitch;
    angles.heading = self->rotation.heading;
    angles.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 512 : -512, 3840, -2560);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if (self->variant != 2) {
            shot->variant = 0x80;
        } else {
            shot->variant = 0x84;
        }
        shot->spawnFlags |= 2;
        pos = &shot->position.coordinates;
        pos->x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value + muzzle.y;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        aimPoint = g_playerEntity.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_playerEntity.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(self->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(self->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + self->rotation.pitch;
        shot->rotation.heading = self->rotation.heading + headingDelta;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[self->type][1].attackDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F5828 */
void GlydeDrache_DefensePlatform_Variant1_RunStep(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    g_glydeDracheDefensePlatformVariant1Steps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self) != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
}

/* 0x800ED724 */
void GlydeDracheAce_RuminoaCity_RunStep(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    g_glydeDracheAceRuminoaCitySteps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self) != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    BankModelIntoTurn(self);
}

/* 0x800ED56C */
void UpdateGlydeDracheAce_RuminoaCity(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned flags;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheAceRuminoaCityStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        flags = data->status;
        if ((flags & 1) != 0) {
            GlydeDrache_FireShot(self, 0, 96);
        }
        if ((flags & 2) != 0) {
            GlydeDrache_FireShot(self, 1, 96);
        }
        data->status &= ~3;
    }
}

/* 0x800F38A4 */
void UpdateGlydeDrache_NinoRoof_Variant2(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheNinoRoofVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->status &= ~3;
    }
}

/* 0x800F5684 */
void UpdateGlydeDrache_DefensePlatform_Variant1(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned flags;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheDefensePlatformVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        flags = data->status;
        if ((flags & 1) != 0) {
            GlydeDrache_FireShot(self, 0, 96);
        }
        if ((flags & 2) != 0) {
            GlydeDrache_FireShot(self, 1, 96);
        }
        data->status &= ~3;
    }
}

/* 0x800F9158 */
void SpawnEightRisingSmokeOnFloor(Model *entity)
{
    int count = 0;
    int angle;
    unsigned int distance;
    int randomAngle;
    uint16_t z;
    Model *child;
    ResidualVector offset;
    do {
        child = CreateStageModel();
        if (child) {
            child->flags = 1;
            child->type = 3;
            child->spawnFlags |= 2;
            child->variant = 0x10;
            child->position = entity->position;
            child->position.components.y.parts.units = GetEntityFloorHeight(entity) - 10;
            randomAngle = (rand() & 0x3ff) + ANGLE_45;
            angle = entity->rotation.heading + randomAngle;
            if (rand() & 1) {
                angle ^= ANGLE_180;
            }
            child->rotation.heading = (int16_t)angle;
            MoveEntityLocal((struct EntityBody *)child, 0, 0, -1280);
            if (rand() & 1) {
                child->variant = 0x11;
                distance = (rand() & 15) | 0x20;
                offset = MakeHeadingVectorXZ((int16_t)angle, distance);
            } else {
                distance = (rand() & 31) + 48;
                offset = MakeHeadingVectorXZ((int16_t)angle, distance);
            }
            child->spawn.settings.spawnSetting = (uint16_t)offset.x >> 2;
            z = (uint16_t)offset.z;
            child->spawn.values.spawnValue2 = 0x14;
            child->spawn.settings.spawnSetting2 = z >> 2;
        }
    } while (++count < 8);
}

/* 0x800F2C7C */
int GlydeDracheAce_TakeDamage(Model *self)
{
    unsigned bits;
    unsigned amount;
    int result = 0;
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        return 0;
    }
    bits = GLYDE_DRACHE_DATA(self)->hit.flags;
    amount = bits & HIT_DAMAGE;
    if (amount != 0 && (bits & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((bits & HIT_HEAVY) != 0 || (int)amount >= (int16_t)self->maxLife >> 4) {
            result = 1;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            self->spawn.settings.spawnSetting4 = 15;
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -(int)amount) != 0) {
            result = 2;
        }
    }
    return result;
}

/* 0x800F210C */
void GlydeDracheAce_DropBombBurstNearPlayer(Model *self, GlydeDracheData *state)
{
    EntityPosition target;
    int distance;
    int angle;
    target = g_player.position.coordinates;
    distance = GetDistanceXZ(&self->position.coordinates, &target);
    angle = GetHeadingTo(&target, &self->position.coordinates);
    angle = ShortestAngleDelta12(self->rotation.heading, angle);
    if (state->fireTimer == 0) {
        if (self->moveHeading == 0 && (unsigned)(angle + 640) < 1280 && distance <= 1800) {
            state->fireTimer = 16;
            return;
        }
    } else {
        if ((state->fireTimer & 3) == 0) {
            GlydeDrache_SpawnGlydeBomb(self, self->velocity.z >> 2);
        }
        state->fireTimer--;
        if (state->fireTimer == 0) {
            self->moveHeading = 240;
            state->moveFlags &= ~8;
        }
    }
}

/* 0x800F307C */
void GlydeDrache_TurnTowardHeading(Model *self)
{
    int delta;
    int target;
    short speed;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    target = data->climb * 4;
    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    if ((uint32_t)(delta + 8) < 16) {
        self->rotation.pitch = target;
    } else {
        self->rotation.pitch += (delta > 0) ? 8 : -8;
    }
    if ((data->status & GLYDE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(self->rotation.heading, self->previousRotation.heading);
        speed = self->velocity.z;
        if (speed != 0) {
            self->moveHeading = delta * (abs(speed >> 6) + 2);
        } else {
            self->moveHeading = delta * 2;
        }
        target = self->moveHeading;
        delta = ShortestAngleDelta12(self->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            self->rotation.roll = target;
            return;
        }
        self->rotation.roll += (delta > 0) ? 8 : -8;
    }
}

/* 0x800F1120 */
void RotateAroundPivot(Model *self)
{
    int sine;
    int cosine;
    sine =
        (SIN_AT((self->previousRotation.heading & 0xfff) * 4) - SIN_AT((self->rotation.heading & 0xfff) * 4)) * 35 >> 9;
    cosine =
        (COS_AT((self->previousRotation.heading & 0xfff) * 4) - COS_AT((self->rotation.heading & 0xfff) * 4)) * 35 >> 9;
    self->position.components.x.parts.units -= sine;
    self->position.components.z.parts.units -= cosine;
}

/* 0x800F82A8 */
uint8_t *GlydeDrache_FireShotAtPlayer(Model *drache, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = drache->rotation.pitch;
    angles.heading = drache->rotation.heading;
    angles.roll = drache->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 512 : -512, 3840, -2560);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if (drache->variant < 2) {
            shot->variant = 0x80;
        } else {
            shot->variant = 0x84;
        }
        shot->spawnFlags |= 2;
        pos = &shot->position.coordinates;
        pos->x.value = drache->position.components.x.value + muzzle.x;
        shot->position.components.y.value = drache->position.components.y.value + muzzle.y;
        shot->position.components.z.value = drache->position.components.z.value + muzzle.z;
        aimPoint = g_player.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_player.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(drache->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(drache->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + drache->rotation.pitch;
        shot->rotation.heading = drache->rotation.heading + headingDelta;
        shot->rotation.roll = drache->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[drache->type]->attackDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F3F48 */
void BankModelIntoTurn(Model *model)
{
    int delta;
    int target;
    short speed;
    if ((GLYDE_DRACHE_DATA(model)->status & GLYDE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(model->rotation.heading, model->previousRotation.heading);
        speed = model->velocity.z;
        if (speed != 0) {
            model->moveHeading = delta * (abs(speed >> 6) + 2);
        } else {
            model->moveHeading = delta * 2;
        }
        target = model->moveHeading;
        delta = ShortestAngleDelta12(model->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            model->rotation.roll = target;
            return;
        }
        model->rotation.roll += (delta > 0) ? 8 : -8;
    }
}

/* 0x800F8204 */
void NinoProtectedStructure_TakeHits(Model *self)
{
    NinoProtectedStructureSetting *settings = &g_ninoProtectedStructureSettings[self->variant];
    uint32_t hit = MODEL_HIT_DATA(self)->hit.flags;
    uint32_t damage = hit & HIT_DAMAGE;
    if (self->travelHeadingData.timer == 0) {
        if (damage && (hit & ((uint32_t)settings->hitKinds << 16))) {
            self->tint = ENTITY_TINT_FLASH;
            self->travelHeadingData.timer = 15;
            PlaySoundAlways(SOUND_NINO_STRUCTURE_HIT);
            if (AddEntityLife(self, -(int)damage)) {
                SetGameFlag(settings->destroyedFlag);
                SetGameFlag(FLAG_DAMAGE_OFF);
                return;
            }
            if (!self->step && self->life <= (int16_t)self->maxLife >> 2) {
                if (settings->hasModel && !AttachEntityModelVariant(self, &settings->damagedModelVariant)) {
                    RemoveModel(self);
                    return;
                }
                self->step = 1;
                SetGameFlag(settings->damagedFlag);
                ResetMessageBox(4, 1);
                if (g_playerLife >= 0) {
                    OpenMessageBox(4, g_loadedMessages, settings->damagedMessage);
                }
            }
        }
    } else {
        self->travelHeadingData.timer--;
    }
}

/* 0x800F5928 */
void GlydeDrache_FlyToFixedPoint(Model *self)
{
    short *forwardSpeed;
    int result;
    EntityPosition target;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    uint8_t flags;
    switch (self->phase) {
        case 0:
            flags = data->moveFlags;
            data->status = 0;
            data->climb = 48;
            data->moveFlags = (flags | 3) & 0xd7;
            self->acceleration.z = -32;
            ENTITY_START_PHASE(self, 1);
        case 1:
            target = g_glydeDracheDestination;
            break;
        case 2:
            break;
    }
    result = GlydeDrache_TurnTowardTarget(self, &target, 576, 24);
    if (result == 0) {
        DecayTurnSpeed(self, 24);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (result != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    result = IsGameFlagSet(0x690);
    if (result != 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800F5D80 */
uint8_t *GlydeDrache_FireShot(Model *drache, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = drache->rotation.pitch;
    angles.heading = drache->rotation.heading;
    angles.roll = drache->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 512 : -512, 3840, -2560);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if (drache->variant < 2) {
            shot->variant = 0x80;
        } else {
            shot->variant = 0x84;
        }
        shot->spawnFlags |= 2;
        pos = &shot->position.coordinates;
        pos->x.value = drache->position.components.x.value + muzzle.x;
        shot->position.components.y.value = drache->position.components.y.value + muzzle.y;
        shot->position.components.z.value = drache->position.components.z.value + muzzle.z;
        aimPoint = g_player.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_player.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(drache->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(drache->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + drache->rotation.pitch;
        shot->rotation.heading = drache->rotation.heading + headingDelta;
        shot->rotation.roll = drache->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[drache->type][1].attackDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F0318 */
void GlydeDrache_NinoRoof_FireWhileFlyingOut(Model *self)
{
    EntityPosition center;
    int centerHeading;
    int turnStep;
    uint32_t random;
    int orbit;
    uint8_t frameCount;
    short *forwardSpeed;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    center.x.value = 0;
    center.z.value = 0;
    centerHeading = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->velocity.y = 0;
            random = NEXT_RANDOM2();
            orbit = -0x4000;
            if (random & 1) {
                orbit = 0x4000;
            }
            self->targetZData.orbitAngle = orbit;
            self->turnSpeed = 0;
            data->legTimer = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (GetDistanceXZ(&self->position.coordinates, &center) > 2816) {
                ENTITY_START_PHASE(self, 2);
            }
            frameCount = data->legTimer;
            if ((frameCount & 3) == 0) {
                if ((frameCount & 7) != 0) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            data->legTimer++;
            break;
        case 2:
            self->turnSpeed += 16;
            if (self->turnSpeed > 384) {
                self->turnSpeed = 384;
            }
            turnStep = self->turnSpeed >> 4;
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self,
                                            centerHeading + (self->targetZData.orbitAngle >> 4), turnStep) +
                           turnStep) < (uint32_t)(turnStep * 2)) {
                self->turnSpeed = 0;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, -32, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((void *)self, 0, self->velocity.y, *forwardSpeed);
}

/* 0x800F8104 */
void NinoProtectedStructure_Init(Model *self)
{
    int life;
    uint32_t result;
    const EntityStats *stats;
    NinoProtectedStructureSetting *setting;
    setting = &g_ninoProtectedStructureSettings[self->variant];
    if (setting->hasModel != 0) {
        result = AttachEntityModelVariant(self, &setting->modelVariant);
        if (result == 0) {
            RemoveModel(self);
            return;
        }
        self->flags |= ENTITY_VISIBLE;
    }
    ENTITY_START_STATE(self, 1);
    stats = g_entityVariantStats[self->type];
    life = (uint16_t)stats[self->variant].life << 2;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ShowLimeBottomLifeGauge((unsigned char *)self, 0, 2);
}

/* 0x800ED66C */
void GlydeDracheAce_RuminoaCity_Init(Model *self)
{
    EntityStats *stats;
    int life;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    stats = &g_entityVariantStats[self->type][1];
    life = stats->life << 3;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = g_glydeDracheAceRuminoaCityCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->scale.z = 192;
    self->scale.y = 192;
    self->scale.x = 192;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F3A8C */
void GlydeDrache_InitByVariant(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    data->status = 0;
    data->moveFlags = (data->moveFlags | 3) & 0xd7;
    switch (self->variant) {
        case 0:
            data->waitTimerData.waitTimer = 0;
            DRACHE_SCENE_MOTION(self).velocityXY = 0;
            self->velocity.z = -1024;
            DRACHE_SCENE_MOTION(self).accelerationXY = 0;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            GlydeDrache_AccelerateForward(self);
            break;
        case 1:
            data->waitTimerData.waitTimer = 256;
            DRACHE_SCENE_MOTION(self).velocityXY = 0;
            self->velocity.z = -1024;
            DRACHE_SCENE_MOTION(self).accelerationXY = 0;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            GlydeDrache_BankingTurn(self);
            break;
        case 2:
            data->waitTimerData.waitTimer = 0;
            DRACHE_SCENE_MOTION(self).velocityXY = 0;
            self->velocity.z = -768;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            GlydeDrache_WeaveAndSpawnRisingSmokeTrail(self);
            break;
    }
}

/* 0x800EF5A8 */
void GlydeDrache_NinoRoof_Fight(Model *self)
{
    GlydeDracheWork *work = (GlydeDracheWork *)&self->data;
    GlydeDracheData *data = &work->fields;
    switch (GlydeDrache_ApplyDamage(self)) {
        case 1:
            if ((work->words.motionFlags & 0x1004) == 0) {
                data->moveFlags |= GLYDE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            GlydeDrache_NinoRoof_SpinAndCrash(self);
            return;
    }
    g_glydeDracheNinoRoofSteps[self->step](self);
    if (data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self)) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if (data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
    GlydeDrache_NinoRoof_TestMapCollision(self);
    if (data->waitTimerData.turning.countdown) {
        data->waitTimerData.turning.countdown--;
    }
}
