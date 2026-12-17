#include "frame_counter.h"
#include "mutti_flight.h"
#include "mutti_turning.h"
#include "angles.h"
#include "audio_state.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "debris_chunk_collision.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "main_tables.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "mutti_dispatch.h"
#include "mutti_gun_collision_tables.h"
#include "player_hit_views.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "main_resource_bits.h"
int SlowMuttiToStop(Model *self);


/* 0x800F71EC */
int ApproachMuttiTarget(Model *self, const EntityPosition *target, int distance, int speed)
{
    int angle, current;
    void *position;
    self->velocity.z -= 2;
    if (self->velocity.z < -speed)
        self->velocity.z = (int16_t)-speed;
    position = &self->position;
    angle = GetHeadingTo(target, position);
    MovePositionAtHeading(position, angle, 0, 0, self->velocity.z);
    current = GetDistanceXZ(position, target);
    if (current <= distance)
        return -1;
    return (unsigned)(current + speed) < (unsigned)(speed * 2);
}

/* 0x800F75C4 */
unsigned Mutti_SpawnDamagedShipSmoke(Model *self, uint16_t *placement)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->type = 0x26;
        model->spawnFlags |= 2;
        model->subtype = 0;
        model->variant = 0;
        model->spawn.settings.spawnSetting = self->index;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.settings.spawnSetting3 = 33;
        model->position.components.x.parts.units = 0;
        model->position.components.y.parts.units = placement[2];
        model->position.components.z.parts.units = placement[0];
        model->rotation.heading = placement[1];
        return model->index;
    }
    return 0;
}

/* 0x800F61B4 */
void Mutti_RunCurrentAction(Model *self)
{
    switch (Mutti_TakeDamage(self)) {
        case 1:
            ENTITY_START_STATE(self, 2);
            Mutti_ExplodeAndCrash(self);
            return;
        case 2:
            if (*(signed char *)&self->spawn.settings.spawnSetting == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    g_muttiActions[self->step](self);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 32) {
        self->velocity.y = 32;
        self->acceleration.y = -1;
    }
    if (self->velocity.y < -32) {
        self->velocity.y = -32;
        self->acceleration.y = 1;
    }
    self->position.coordinates.y.value += (uint32_t)(int32_t)self->velocity.y * 4096;
    Mutti_FireAtPlayerFromSide(self, (struct MuttiData *)&self->data);
}

/* 0x800F7814 */
void PlayMuttiLoopSound(Model *self)
{
    if (--self->travelHeadingData.soundTimer == 0) {
        PlaySoundAt(SOUND_MUTTI_FLYING, &self->position.coordinates);
        self->travelHeadingData.soundTimer = 20;
    }
}

/* 0x800F658C */
void Mutti_FlyToThirdPosition(Model *self)
{
    MuttiData *data = MUTTI_DATA(self);
    EntityPosition target;
    self->spawn.settings.spawnSetting = 1;
    switch (self->phase) {
        case 0:
            target.x.value = -0x4500000;
            target.z.value = 0x2800000;
            if (MoveMuttiTowardTarget(self, &target, 64, 256) < 0) {
                ENTITY_START_PHASE(self, 1);
                PlayMuttiLoopSound(self);
                return;
            }
            break;
        case 1:
            if (SlowMuttiToStop(self) != 0) {
                ENTITY_START_PHASE(self, 2);
                PlayMuttiLoopSound(self);
                return;
            }
            break;
        case 2:
            target.x.value = -0x5c00000;
            target.z.value = 0x2800000;
            if (ApproachMuttiTarget(self, &target, 184, 64) < 0) {
                ENTITY_START_PHASE(self, 3);
                PlayMuttiLoopSound(self);
                return;
            }
            break;
        case 3:
            if (SlowMuttiToStop(self) != 0) {
                data->battlePhase = 2;
                SetGameFlag(FLAG_MUTTI_THIRD_PHASE_STARTED);
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    PlayMuttiLoopSound(self);
}

/* 0x800F7664 */
uint8_t *Mutti_FireStraightBulletAtPlayer(Model *self, int gun, int aimLow)
{
    SceneObject *shot = CreateStageObject();
    EntityPosition target;
    LongVector v;
    int heading, delta;
    MuttiGunSpot *spot;
    if (shot != 0) {
        shot->flags = 1;
        spot = &g_muttiGunCollisionTables[gun];
        shot->type = 9;
        shot->variant = 0;
        RotateVectorY(&v, self->rotation.heading, spot->x * 16, 0, spot->z * 16);
        shot->position.components.x.value = self->position.components.x.value + v.x;
        shot->position.components.y.value = self->position.components.y.value - 0xaa0000;
        shot->position.components.z.value = self->position.components.z.value + v.z;
        target = g_player.position.coordinates;
        heading = self->rotation.heading + spot->heading;
        delta = ShortestAngleDelta12(heading, GetHeadingTo(&target, &shot->position.coordinates));
        if (delta > 512)
            delta = 512;
        if (delta < -512)
            delta = -512;
        shot->rotation.heading = (int16_t)(heading + delta);
        if (IsOffScreenAndFar(&self->position.coordinates, 0) == 0 || aimLow != 0)
            target.y.value -= 0x5a0000;
        shot->rotation.pitch = (int16_t)(GetPitchTo(&shot->position.coordinates, &target) + ANGLE_180);
        shot->rotation.roll = 0;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[self->type]->attackDamage;
    }
    return (uint8_t *)shot;
}

/* 0x800F6844 */
void Mutti_RockFromHit(Model *self)
{
    short swingLimit;
    int ilim;
    uint32_t roll;
    if (self->phase == 0) {
        self->pitchAcceleration = 256;
        self->acceleration.x = 256;
        ENTITY_START_PHASE(self, 1);
    }
    roll = self->rotation.roll & ANGLE_MASK;
    ilim = (int16_t)self->pitchAcceleration;
    self->rotation.roll += (short)(self->acceleration.x >> 4);
    if (roll < ANGLE_180) {
        self->acceleration.x -= 32;
    }
    if (roll > ANGLE_180) {
        self->acceleration.x += 32;
    }
    if (self->acceleration.x > ilim) {
        self->acceleration.x = ilim;
    }
    if (self->acceleration.x < -ilim) {
        self->acceleration.x = -ilim;
    }
    if ((short)((self->rotation.roll ^ self->previousRotation.roll) & 0x800) != 0) {
        swingLimit = self->pitchAcceleration;
        swingLimit -= (short)(swingLimit >> 2);
        self->pitchAcceleration = swingLimit;
        if ((uint16_t)(swingLimit + 64) < 128) {
            self->step = 0;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F738C */
int SlowMuttiToStop(Model *self)
{
    self->velocity.z += 2;
    if (self->velocity.z >= 0) {
        self->velocity.z = 0;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, self->velocity.z);
    return 0;
}

/* 0x800F7148 */
int Mutti_TurnTowardSlow(Model *self, unsigned target)
{
    int direction = 0, delta = ShortestAngleDelta12(self->rotation.heading, target);
    if (delta)
        direction = (((delta <= 0) - 1) & 2) - 1;
    self->turnSpeed += (int16_t)direction;
    if (self->turnSpeed > 16)
        self->turnSpeed = 16;
    if (self->turnSpeed < -16)
        self->turnSpeed = -16;
    self->rotation.heading += self->turnSpeed >> 4;
    return 0;
}

/* 0x800F7090 */
int Mutti_TurnTowardFast(Model *self, unsigned target)
{
    int direction = 0, delta = ShortestAngleDelta12(self->rotation.heading, target);
    if (delta)
        direction = (((delta <= 0) - 1) & 2) - 1;
    self->turnSpeed += (int16_t)direction;
    if (self->turnSpeed > 256)
        self->turnSpeed = 256;
    if (self->turnSpeed < -256)
        self->turnSpeed = -256;
    self->rotation.heading += self->turnSpeed >> 4;
    if ((self->turnSpeed ^ direction) >= 0 && direction)
        return 0;
    return 1;
}

/* 0x800F66B0 */
void Mutti_SurgeThenBackAway(Model *self)
{
    MuttiData *data = MUTTI_DATA(self);
    switch (self->phase) {
        case 0:
            self->spawn.settings.spawnSetting = 1;
            data->fireTimer = 30;
            self->velocity.z = 0;
            self->phase = 1;
        case 1:
            self->velocity.z += 4;
            if (--data->fireTimer == 0) {
                self->phase = 2;
            }
            break;
        case 2:
            self->velocity.z -= 4;
            if (self->velocity.z <= 0) {
                self->velocity.z = 0;
                self->phase = 3;
            }
            break;
        case 3:
            self->velocity.z -= 16;
            if (self->velocity.z < -256) {
                self->velocity.z = -256;
            }
            if (self->position.components.z.value > -0x7400000) {
                data->flags |= MUTTI_RAM_IMPACT;
                self->velocity.z = 32;
                self->phase = 4;
            }
            break;
        case 4:
            if (self->position.components.z.value < -0x7800000) {
                self->velocity.z = 0;
                self->position.components.z.value = -0x7800000;
                self->phase = 5;
            }
            break;
        case 5:
            data->fireTimer = 90;
            self->spawn.settings.spawnSetting = 0;
            self->phase = 6;
        case 6:
            if (--data->fireTimer == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800F6A54 */
void Mutti_RunFlightSequence(Model *self)
{
    Actor *birdbot;
    EntityPosition target;
    MuttiData *data = MUTTI_DATA(self);
    switch (self->step) {
        case 0:
            self->velocity.z = -128;
            self->step = 1;
            data->fireTimer = 30;
            PlaySoundAt(SOUND_MUTTI_FLYING, &self->position.coordinates);
        case 1:
            target.x.value = 0x1000000;
            target.y.value = self->position.components.y.value;
            target.z.value = 0xf2000000;
            if (MoveMuttiTowardTarget(self, &target, 0, 256) < 0) {
                self->step = 2;
            }
            if (--data->fireTimer == 0) {
                data->fireTimer = 30;
                PlaySoundAt(SOUND_MUTTI_FLYING, &self->position.coordinates);
            }
            break;
        case 2:
            if (SlowMuttiToStop(self) != 0) {
                self->step = 3;
            }
            if (--data->fireTimer == 0) {
                data->fireTimer = 30;
                PlaySoundAt(SOUND_MUTTI_FLYING, &self->position.coordinates);
            }
            break;
        case 3:
            if (g_eventSceneCue == 0) {
                break;
            }
            data->fireTimer = 10;
            self->step = 4;
        case 4:
        case 5:
        case 6:
            if (--data->fireTimer == 0) {
                birdbot = CreateActor();
                if (birdbot != 0) {
                    birdbot->flags = 3;
                    birdbot->type = 0x2d;
                    birdbot->subtype = 1;
                    birdbot->spawnFlags |= 2;
                    birdbot->variant = 4;
                    *(signed char *)&birdbot->spawn.settings.spawnSetting = -63;
                    birdbot->spawn.settings.spawnSetting2 = 0;
                    birdbot->spawn.settings.spawnSetting3 = self->index;
                    birdbot->spawn.settings.spawnSetting4 = 0;
                    birdbot->headPitchData.targetX = 2176;
                    birdbot->headTurnData.targetZ = -2688;
                    birdbot->rotation.heading = 0;
                }
                data->fireTimer = g_muttiBirdbotDropDelays[(unsigned)self->step - 4];
                self->step++;
            }
            break;
        case 7:
            break;
    }
    if (g_eventSceneCue == 1) {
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
    }
}

/* 0x800F6174 */
void Mutti_RunVariant(Model *self)
{
    if (self->variant == 0)
        Mutti_RunCurrentAction(self);
    else
        Mutti_RunFlightSequence(self);
}

/* 0x800F6944 */
int Mutti_FireAtPlayerFromSide(Model *self, MuttiData *data)
{
    const Player *player = &g_player;
    void *position = &self->position;
    int delta;
    unsigned phase;
    uint16_t frame;
    if (GetDistanceXZ(&player->position.coordinates, position) < 2000) {
        delta = ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&player->position.coordinates, position));
        frame = g_frameCounter;
        if (frame & 0x20)
            return 0;
        if (frame & 3)
            return 0;
        if (++data->frame > 12)
            data->frame = 0;
        phase = data->frame >> 2;
        if (delta > 512) {
            Mutti_FireStraightBulletAtPlayer(self, phase + 3, phase & 2);
            return 1;
        }
        if (delta < -512) {
            Mutti_FireStraightBulletAtPlayer(self, phase, phase & 2);
            return 1;
        }
    } else
        data->frame = 0;
    return 0;
}

/* 0x800F62BC */
void Mutti_WaitForNextPhase(Model *self)
{
    int flagSet;
    SmallEntity *spawned;
    int maxLife;
    MuttiData *data = MUTTI_DATA(self);
    maxLife = (short)self->maxLife;
    self->spawn.settings.spawnSetting = 0;
    switch (data->battlePhase) {
        case 0:
            if (IsGameFlagSet(FLAG_NINO_SHIP_DOCK_LOWER_PIECE_DESTROYED) == 0 &&
                IsGameFlagSet(FLAG_NINO_SHIP_DOCK_UPPER_LEFT_PIECE_DESTROYED) == 0 && IsGameFlagSet(0x682) == 0 &&
                (int)self->life >= maxLife - (maxLife >> 2)) {
                return;
            }
            spawned = CreateSmallEntity();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0x1b;
                spawned->variant = 0;
                spawned->spawn.values.spawnValue = 0x22;
                spawned->spawn.settings.spawnSetting3 = 0x7f;
                spawned->extra.gameFlag = -1;
            }
            self->travelHeadingData.soundTimer = 1;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            break;
        case 1:
            if ((IsGameFlagSet(0x683) != 0 || (int)self->life < maxLife >> 1) &&
                IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_DESTROYED) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            flagSet = IsStageFlagSet(STAGE_FLAG_NINO_SHIP_DOCK_SKOVOROD_WRECK_GONE);
            if (flagSet != 0) {
                self->travelHeadingData.soundTimer = 1;
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 2:
            break;
    }
}
