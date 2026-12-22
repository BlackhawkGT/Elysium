#include "angles.h"
#include "audio_state.h"
#include "bonne_drache_hover.h"
#include "bonne_drache_kimotoma_states.h"
#include "bonne_drache_line.h"
#include "bonne_drache_pokte_states.h"
#include "bonne_drache_state_calls.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drache_small_steps.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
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
#include "jagd_krabbe.h"
#include "machine_functions.h"
#include "main_resource_bits.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_sparks.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
void BonneDrache_SpawnAttachedRisingSmoke();


/* 0x800EF408 */
void BonneDrache_SaulKada_StartFlyby(Model *self)
{
    BONNE_DRACHE_DATA(self)->climb = 48;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    *(uint32_t *)&self->acceleration = 0;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
    BonneDrache_SaulKada_FlybyAndFire(self);
}

/* 0x800EF7A4 */
void ResetBonneDracheMotion(Model *self)
{
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.y = 8;
    self->pitchSpeed = 0;
    self->turnSpeed = 0;
    BONNE_DRACHE_DATA(self)->climb = 48;
}

/* 0x800EEC60 */
void BonneDrache_SulphurBottomSpinner_Init(Model *self)
{
    BonneDracheData *data;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    data = BONNE_DRACHE_DATA(self);
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ZeroWordRange(data, &data->flags);
    self->velocity.z = 1536;
    self->rotation.pitch = 128;
    self->rotation.roll = -256;
    self->state = 1;
}

/* 0x800EEE4C */
void BonneDrache_SulphurBottom_Variant1_Init(Model *self)
{
    BonneDracheData *data;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    data = BONNE_DRACHE_DATA(self);
    ZeroWordRange(&self->velocity, &self->entityCollision);
    ZeroWordRange(data, &data->flags);
    data->statusData.heading = self->rotation.heading;
    self->velocity.z = 2048;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EF268 */
void BonneDrache_SpawnExplosionWithSound(Model *parent)
{
    Model *effect = CreateCommonModel();
    if (effect) {
        effect->flags = 1;
        effect->type = 7;
        effect->spawnFlags |= 2;
        effect->variant = 0x21;
        effect->position.components.x.parts.units = parent->position.components.x.parts.units;
        effect->position.components.y.parts.units = parent->position.components.y.parts.units;
        effect->position.components.z.parts.units = parent->position.components.z.parts.units;
        effect->spawn.values.spawnValue = 0x200;
        effect->spawn.values.spawnValue2 = 0;
        PlaySoundAt(SOUND_LARGE_EXPLOSION, 0);
    }
}

/* 0x800F73F0 */
void BonneDrache_Kimotoma_AccelerateUp(Model *self, EventScene *scene)
{
    switch (self->step) {
        case 0:
            self->velocity.y = 0;
            self->step++;
        case 1:
            self->velocity.y -= 4;
            if (self->velocity.y < -144) {
                self->velocity.y = -144;
                self->step++;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
}

/* 0x800EECDC */
void BonneDrache_SulphurBottomSpinner_Fly(Model *self)
{
    BonneDracheData *data;
    uint16_t hitCenter[3];
    data = BONNE_DRACHE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->rotation.heading += 16;
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    if ((data->work.collision.flags & DRACHE_FLASH_HIT_MASK) != 0) {
        self->tint = ENTITY_TINT_FLASH;
    }
    data->work.collision.flags = 0;
    data->work.hover.bobPhase = self->previousPosition.x.parts.units;
    data->work.hover.countdown = self->previousPosition.z.parts.units;
    hitCenter[0] = self->position.components.x.parts.units;
    hitCenter[1] = self->position.components.y.parts.units;
    hitCenter[2] = self->position.components.z.parts.units;
    AddHitSphere(hitCenter, &data->work.collision,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_OBJECT | 0x40,
                 HIT_NO_DANGER_WARNING | HIT_BODY | 2);
}

/* 0x800EBDC8 */
void BonneDrache_FireTwinShots(Model *self)
{
    int i;
    SceneObject *shot;
    LongVector gunPoint;
    for (i = 0; i < 2; i++) {
        shot = CreateStageObject();
        if (shot != 0) {
            gunPoint = RotateVectorYXZ(&self->rotation, i == 0 ? 1024 : -1024, 3712, -4992);
            shot->flags = 1;
            shot->type = 9;
            shot->variant = 4;
            shot->position.components.x.value = self->position.components.x.value + gunPoint.x;
            shot->position.components.y.value = self->position.components.y.value + gunPoint.y;
            shot->position.components.z.value = self->position.components.z.value + gunPoint.z;
            COPY_FACING(shot->rotation, self->rotation);
            shot->spawn.values.spawnValue = 0x40;
            shot->spawn.values.spawnValue2 = 1;
        }
    }
}

/* 0x800F72B0 */
void BonneDrache_Kimotoma_LandOnFloor(Model *self, EventScene *scene)
{
    int floorHeight;
    switch (self->step) {
        case 0:
            self->velocity.y = 128;
            self->step++;
        case 1:
            floorHeight = GetEntityFloorHeight(self);
            if (self->position.components.y.parts.units > floorHeight - 512) {
                self->step++;
            }
            break;
        case 2:
            self->velocity.y -= 8;
            if (self->velocity.y < 0) {
                self->acceleration.y = -2;
                self->velocity.y = 0;
                self->step++;
            }
            break;
        case 3:
            self->velocity.y += self->acceleration.y;
            if (self->velocity.y > 32) {
                self->velocity.y = 32;
                self->acceleration.y = -2;
            }
            if (self->velocity.y < -32) {
                self->velocity.y = -32;
                self->acceleration.y = 2;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
}

/* 0x800EEB44 */
void BonneDrache_SulphurBottom_SpiralDown(Model *self)
{
    int sine, cosine;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    data->work.hover.bobPhase++;
    if (data->work.hover.bobPhase == 128) {
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.parts.units = 4608;
        self->position.components.y.parts.units = 1536;
        self->position.components.z.parts.units = -9216;
        self->rotation.heading = ANGLE_180;
        data->work.hover.bobPhase = 0;
    }
    self->rotation.heading -= 8;
    sine = rsin(self->rotation.heading);
    self->position.components.x.parts.units -= (sine * 64) >> 12;
    self->position.components.y.parts.units += 18;
    cosine = rcos(self->rotation.heading);
    self->position.components.z.parts.units -= (cosine * 80) >> 12;
}

/* 0x800F0000 */
void BonneDrache_Pokte_RiseAndFlyOff(Model *self, BonneDracheData *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->step = 0;
    }
    switch (self->step) {
        case 0:
            self->velocity.y = 256;
            self->velocity.z = 0;
            self->step++;
        case 1:
            self->velocity.y -= 12;
            if (self->velocity.y <= 0) {
                self->velocity.y = 0;
                self->step++;
            }
            break;
        case 2:
            self->velocity.z += 32;
            if (self->velocity.z >= 768) {
                self->velocity.z = 768;
                self->step++;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, -self->velocity.z);
}

/* 0x800EEFB8 */
void UpdateBonneDrache_SaulKada(Model *self)
{
    BonneDracheData *data;
    EntityStats *stats;
    uint32_t hitFlags;
    short hitCenter[3];
    const EntityPosition *position;
    data = BONNE_DRACHE_DATA(self);
    position = &self->position.coordinates;
    stats = g_entityVariantStats[self->type] + (self->variant & 0xf);
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bonneDracheSaulKadaStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        {
            uint32_t fireRequests = data->statusData.bytes.status;
            if ((fireRequests & 1) != 0) {
                BonneDrache_FireStraightBulletAtPlayer(self, 0, 64);
            }
            if ((fireRequests & 2) != 0) {
                BonneDrache_FireStraightBulletAtPlayer(self, 1, 64);
            }
        }
        data->statusData.bytes.status &= ~3;
        hitCenter[0] = self->position.components.x.parts.units;
        hitCenter[1] = self->position.components.y.parts.units;
        hitCenter[2] = self->position.components.z.parts.units;
        data->work.collision.flags = 0;
        hitFlags = ((uint32_t)(data->statusData.bytes.status >> 7) << 19) | HIT_CLASS_ENEMY;
        data->work.hover.bobPhase = self->previousPosition.x.parts.units;
        data->work.hover.countdown = self->previousPosition.z.parts.units;
        AddHitSphere(hitCenter, &data->work.collision,
                     ((uint32_t)self->index << 24) | hitFlags | ((uint32_t)stats->hitStrength << 9) | 0x28,
                     stats->contactDamage | HIT_BODY);
        if (IsOffScreenAndFar(position, 0) != 0) {
            if ((signed char)data->counter < 127) {
                data->counter++;
            }
        } else {
            data->counter = 0;
        }
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
    if ((data->statusData.bytes.moveFlags & BONNE_DRACHE_OFF_MAP) != 0) {
        RemoveModel(self);
    }
}

/* 0x800EF450 */
void BonneDrache_SaulKada_FlybyAndFire(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    short *forwardSpeed;
    int result;
    uint32_t random;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0x70;
            data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
            self->acceleration.z = -16;
            self->targetZData.aimAngle = g_bonneDracheAimAngles[NEXT_RANDOM2() & 7];
            ENTITY_START_PHASE(self, 1);
        case 1:
            result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 3000);
            if (result == 0) {
                PlaySoundAt(SOUND_BONNE_DRACHE_FLYBY, &self->position.coordinates);
                random = NEXT_RANDOM2();
                if ((int32_t)(0x28000u << (random & 0x1f)) < 0) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            random = NEXT_RANDOM2();
            data->legTimer = g_bonneDracheFlybyBurstLengths[random & 0xf];
            ENTITY_START_PHASE(self, 3);
        case 3:
            if ((data->flags & BONNE_DRACHE_PENDULUM_SWING) == 0 && (data->legTimer & 1) == 0) {
                int side = (data->legTimer & 2) > 0;
                data->statusData.bytes.status |= side + 1;
            }
            if (--data->legTimer == 0) {
                self->step = 15;
                ENTITY_RESET_PHASE(self);
            }
    }
    result = BonneDrache_TurnTowardPlayer(self, self->targetZData.aimAngle + 384, 16, 128);
    if (result == 0) {
        DecayTurnSpeed(self, 16);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024);
    if (result != 0) {
        self->velocity.z = -1024;
    }
    BonneDrache_SaulKada_HoverAtHeight(self);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    if ((data->statusData.bytes.moveFlags & 2) != 0) {
        self->step = 14;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1B74 */
void BonneDrache_ChooseNextState(Model *self)
{
    if ((self->variant & 0xf) == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return;
    }
    self->step = 4;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F14FC */
int TurnBonneDracheTowardPoint(Model *self, EntityPosition *point, int maxTurnSpeed, int turnAcceleration)
{
    int angleDelta;
    short turnSpeed;
    uint32_t heading;
    heading = GetHeadingTo(point, &self->position.coordinates);
    angleDelta = ShortestAngleDelta12(self->rotation.heading, heading);
    self->turnAcceleration = 0;
    if (angleDelta < 0) {
        self->turnAcceleration = -turnAcceleration;
    }
    if (angleDelta > 0) {
        self->turnAcceleration = turnAcceleration;
    }
    self->rotation.heading += self->turnSpeed >> 4;
    turnSpeed = self->turnSpeed + self->turnAcceleration;
    self->turnSpeed = turnSpeed;
    if (turnSpeed > maxTurnSpeed) {
        self->turnSpeed = maxTurnSpeed;
    }
    if (self->turnSpeed < -maxTurnSpeed) {
        self->turnSpeed = -maxTurnSpeed;
    }
    return angleDelta;
}

/* 0x800F1A24 */
int BonneDrache_OscillateNearPlayerHeight(Model *self, int speed)
{
    int playerLevel;
    int ownLevel;
    int height;
    playerLevel = g_playerPosY.parts.units - 600;
    ownLevel = self->moveHeading - 400;
    if (playerLevel < ownLevel) {
        height = self->position.components.y.parts.units - playerLevel;
    } else {
        height = self->position.components.y.parts.units - ownLevel;
    }
    return OscillateBonneDracheSpeed(self, speed, height);
}

/* 0x800F1A7C */
int OscillateBonneDracheSpeed(Model *object, int speed, int limit)
{
    int projected;
    short finalSpeed;
    if (object->acceleration.y == (int16_t)limit) {
        object->acceleration.y = -object->acceleration.y;
    }
    projected = ComputeFixedPointProjectionTerm(object->velocity.y, -object->acceleration.y) >> 16;
    if (object->acceleration.y > 0) {
        limit = -limit;
    }
    if (limit > projected) {
        if (ApproachVerticalSpeed(object, speed) != 0) {
            finalSpeed = speed;
            if (object->acceleration.y <= 0) {
                finalSpeed = -finalSpeed;
            }
            object->velocity.y = finalSpeed;
        }
    } else if (ApproachVerticalSpeed(object, 0) != 0) {
        object->velocity.y = 0;
        return 1;
    }
    return 0;
}

/* 0x800F143C */
void BonneDrache_OscillateVerticalSpeed(Model *self)
{
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 128) {
        self->velocity.y = 128;
        self->acceleration.y = -8;
    }
    if (self->velocity.y < -128) {
        self->velocity.y = -128;
        self->acceleration.y = 8;
    }
}

/* 0x800EF2D0 */
void BonneDrache_SaulKada_RunStep(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    int damageResult;
    damageResult = BonneDrache_TakeDamage(self);
    switch (damageResult) {
        case 1:
            if (((data->statusData.bytes.status & 4) == 0) && ((data->flags & BONNE_DRACHE_PENDULUM_SWING) == 0)) {
                data->flags |= BONNE_DRACHE_PENDULUM_SWING;
                StartPendulumSwing(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            BonneDrache_SaulKada_SpinAndCrash(self);
            return;
    }
    g_bonneDracheSaulKadaSteps[self->step](self);
    if ((data->flags & BONNE_DRACHE_PENDULUM_SWING) != 0) {
        data->statusData.bytes.status |= BONNE_DRACHE_NO_BANKING;
        damageResult = UpdatePendulumSwing(self);
        if (damageResult != 0) {
            data->flags &= ~BONNE_DRACHE_PENDULUM_SWING;
            data->statusData.bytes.status &= ~BONNE_DRACHE_NO_BANKING;
        }
    }
    if ((data->statusData.bytes.status & BONNE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    BonneDrache_TurnTowardHeading(self);
    BonneDrache_SaulKada_CollideWithMap(self);
}

/* 0x800EF76C */
void BonneDrache_SaulKada_StartHovering(Model *self)
{
    ResetBonneDracheMotion(self);
    self->step = 4;
    ENTITY_RESET_PHASE(self);
    BonneDrache_SaulKada_HoverAndFire(self);
}

/* 0x800F08DC */
void BonneDrache_SaulKada_ClimbAwayAndRemove(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    int distanceToPlayer;
    if (self->phase == 0) {
        data->climb = -48;
        ENTITY_START_PHASE(self, 1);
    }
    self->velocity.y -= 64;
    if (self->velocity.y < -2048) {
        self->velocity.y = -2048;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    distanceToPlayer = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distanceToPlayer > 14336) {
        RemoveModel(self);
    }
}

/* 0x800F0C68 */
void BonneDrache_SaulKada_CruiseThenAttack(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    short *forwardSpeed;
    data->flags |= 1;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x70;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -16;
        NEXT_RANDOM2();
        data->legTimer = g_bonneDracheCruiseTimes[g_randomSeed & 0xf];
        ENTITY_START_PHASE(self, 1);
    }
    DecayTurnSpeed(self, 16);
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    if ((self->variant & 0xf) == 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
        if (--data->legTimer == 0) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        BonneDrache_SaulKada_HoverAbovePlayer(self);
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
        if (--data->legTimer == 0) {
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->statusData.bytes.moveFlags & 2) != 0) {
        self->step = 14;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F20D0 */
int BonneDrache_TestLineAhead(Model *self, int reach, EntityRotation *angles, EntityPosition *end)
{
    LongVector ahead;
    if (self->velocity.z > 0) {
        reach = -reach;
    }
    ahead = RotateVectorYXZ(angles, 0, 512, -(reach << 4));
    end->x.value = self->position.components.x.value + ahead.x;
    end->y.value = self->position.components.y.value + ahead.y;
    end->z.value = self->position.components.z.value + ahead.z;
    GetEntityCollisionGroup(self->index);
    return TestLineMapCollision(end, &self->position.coordinates, &g_bonneDracheCollisionShape, 0xff);
}

/* 0x800EF6C4 */
void BonneDrache_SaulKada_RockBeforeFlyby(Model *self)
{
    int swingDone;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x1c;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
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

/* 0x800EEEC4 */
void BonneDrache_SulphurBottom_Variant1_GetHitAndCrash(Model *self)
{
    ShortVector hitCenter;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    EventScene *scene = &g_eventScene;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    switch (scene->timeline->cue) {
        case 0:
        case 1:
        case 4:
            break;
        case 2:
            if (scene->cueTime == 0) {
                break;
            }
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 0;
                self->position.components.y.parts.units = -2048;
                self->position.components.z.parts.units = 0;
                self->velocity.z = 1536;
            }
            if (scene->cueTime == 30) {
                StartPendulumSwing(self);
                BonneDrache_SpawnExplosionWithSound(self);
                BonneDrache_SpawnAttachedRisingSmoke(self);
            }
            if (scene->cueTime > 30) {
                UpdatePendulumSwing(self);
            }
            break;
        case 3:
            if (scene->cueTime == 0) {
                break;
            }
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 1920;
                self->position.components.y.parts.units = -2400;
                self->position.components.z.parts.units = 704;
                self->rotation.heading = 1696;
                self->velocity.z = 896;
                self->velocity.y = -192;
                self->acceleration.y = 6;
                self->acceleration.z = 16;
                data->statusData.heading = self->rotation.heading;
                BonneDrache_SpawnAttachedRisingSmoke(self);
            }
            self->rotation.pitch += 8;
            self->rotation.heading -= 12;
            self->rotation.roll -= self->acceleration.z;
            self->acceleration.z += 2;
            if ((scene->cueTime & 0xf) == 0) {
                BonneDrache_SpawnAttachedRisingSmoke(self);
            }
            break;
    }
    self->velocity.y += self->acceleration.y;
    MovePositionAtHeading(&self->position.coordinates, data->statusData.heading, 0, self->velocity.y,
                          -self->velocity.z);
    data->work.collision.flags = 0;
    data->work.hover.bobPhase = self->previousPosition.x.parts.units;
    data->work.hover.countdown = self->previousPosition.z.parts.units;
    hitCenter.x = self->position.components.x.parts.units;
    hitCenter.y = self->position.components.y.parts.units;
    hitCenter.z = self->position.components.z.parts.units;
    AddHitSphere(&hitCenter.x, &data->work.collision,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_OBJECT | 0x20,
                 HIT_NO_DANGER_WARNING | HIT_TOUCH | 2);
}

/* 0x800F015C */
void BonneDrache_SaulKada_DescendAbovePlayer(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    short *forwardSpeed;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    int playerLevel;
    int heightAbovePlayer;
    int brakingDistance;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.y = -16;
        self->acceleration.z = -24;
        ENTITY_START_PHASE(self, 1);
    }
    playerLevel = player->position.components.y.parts.units - 1000;
    heightAbovePlayer = self->position.components.y.parts.units - playerLevel;
    brakingDistance = ComputeFixedPointProjectionTerm(self->velocity.y, -self->acceleration.y) >> 16;
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 0) != 0) {
        *forwardSpeed = 0;
    }
    if (heightAbovePlayer > brakingDistance) {
        if (ApproachVerticalSpeed(self, 768) != 0) {
            self->velocity.y = -768;
        }
    } else {
        if (ApproachVerticalSpeed(self, 0) != 0) {
            self->velocity.y = 0;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->velocity.y == 0) {
        self->velocity.z = 0;
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        data->flags |= 8;
    }
}

/* 0x800EEAD0 */
void BonneDrache_SulphurBottom_Init(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    BONNE_DRACHE_DATA(self)->work.hover.bobPhase = 0;
    self->scale.z = 256;
    self->scale.y = 256;
    self->scale.x = 256;
    self->rotation.pitch = 256;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->state = 1;
    self->step = 0;
    self->flags |= ENTITY_VISIBLE;
}

/* 0x800FB458 */
void (*g_bonneDracheSaulKadaStates[3])(Model *self) = { BonneDrache_SaulKada_Init, BonneDrache_SaulKada_RunStep,
                                                        BonneDrache_SaulKada_SpinAndCrash };

uint8_t g_bonneDracheFlybyBurstLengths[16] = { 60, 75, 60, 45, 60, 45, 60, 75, 60, 45, 60, 75, 60, 45, 60, 75 };

int16_t g_bonneDracheAimAngles[8] = { 0, 16, 32, 0, 0, -16, -32, 0 };

/* 0x800F0804 */
void BonneDrache_SaulKada_FireWhileLeaving(Model *self)
{
    int shot;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if (self->phase == 0) {
        data->legTimer = 30;
        ENTITY_START_PHASE(self, 1);
    }
    if ((data->flags & BONNE_DRACHE_PENDULUM_SWING) == 0 && (data->legTimer & 1) != 0) {
        shot = (data->legTimer & 2) > 0;
        data->statusData.bytes.status |= shot + 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (--data->legTimer != 0 &&
        GetDistanceXZ(&g_playerEntity.position.coordinates, &self->position.coordinates) <= 7000) {
        return;
    }
    self->step = 13;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F09C0 */
void BonneDrache_SaulKada_SlowAndTurnAround(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    short *forwardSpeed;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x20;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -16;
        if (self->turnSpeed > 0) {
            ACTOR_DATA(self)->turning.turnAcceleration = 64;
        } else {
            ACTOR_DATA(self)->turning.turnAcceleration = -64;
        }
        self->targetZData.turnRemaining = 1024;
        ENTITY_START_PHASE(self, 1);
    }
    if ((data->statusData.bytes.moveFlags & 2) == 0) {
        self->targetZData.turnRemaining -= abs(self->turnSpeed);
    } else {
        self->targetZData.turnRemaining = 1024;
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 0) != 0) {
        data->flags &= ~3;
        *forwardSpeed = 0;
    }
    ApplyBonneDracheTurnSpeed(self, 512);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->targetZData.turnRemaining <= 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFFE8 */
void BonneDrache_SaulKada_DescendIntoArea(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityPosition floorSpot;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    int height;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.y = -16;
        self->acceleration.z = -16;
        data->climb = -48;
        ENTITY_START_PHASE(self, 1);
    }
    floorSpot.x.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting3 << 24) >> 15) + 256;
    floorSpot.y.value = self->position.components.y.value;
    floorSpot.z.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting4 << 24) >> 15) + 256;
    height = FindFloorHeightAt(&floorSpot, &g_bonneDracheCollisionShape, 0, 0xffff) - 900;
    if (self->position.components.y.parts.units - height >
        ComputeFixedPointProjectionTerm(self->velocity.y, -self->acceleration.y) >> 16) {
        if (ApproachVerticalSpeed(self, 768) != 0) {
            self->velocity.y = -768;
        }
        if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 0) != 0) {
            self->velocity.z = 0;
        }
    } else {
        if (ApproachVerticalSpeed(self, 0) != 0) {
            self->velocity.y = 0;
        }
        if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 1024) != 0) {
            self->velocity.z = -1024;
        }
    }
    BonneDrache_SaulKada_TurnTowardPlayer(self, 384, 16);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->velocity.y == 0) {
        BonneDrache_ChooseNextState(self);
    }
}

/* 0x800EF7C8 */
void BonneDrache_SaulKada_HoverAndFire(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    EntityPosition *position;
    int distanceToPlayer;
    int accel;
    int speed;
    /* One variable holds the heading and angle to the player, the old turn acceleration and the flags. */
    int value;
    uint32_t random;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0x60;
            data->legTimer = 120;
            data->timer = 1;
            data->climb = 48;
            data->flags &= ~0x23;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (data->timer != 0) {
                data->timer--;
            } else if (CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)player, 512, 3000) ==
                       0) {
                random = NEXT_RANDOM2();
                if ((int32_t)(0x28000u << (random & 0x1f)) < 0) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            random = NEXT_RANDOM2();
            data->timer = g_bonneDracheBurstLengths[random & 0xf];
            ENTITY_START_PHASE(self, 3);
        case 3:
            if ((data->flags & BONNE_DRACHE_PENDULUM_SWING) == 0) {
                if ((data->timer & 1) == 0) {
                    int shot = (data->timer & 2) > 0;
                    data->statusData.bytes.status |= shot + 1;
                }
            }
            if (--data->timer == 0) {
                random = NEXT_RANDOM2();
                data->timer = g_bonneDracheBurstPauses[random & 0xf] << 1;
                ENTITY_START_PHASE(self, 1);
            }
            break;
    }
    position = &self->position.coordinates;
    value = GetHeadingTo(&g_player.position.coordinates, position);
    value = ShortestAngleDelta12(self->rotation.heading, value);
    distanceToPlayer = GetDistanceXZ(&player->position.coordinates, position);
    if ((data->flags & 3) == 0) {
        accel = 288;
        speed = 16;
        if ((uint32_t)(value + 256) < 512) {
            if ((uint16_t)(self->turnSpeed + 96) <= 192) {
                accel = 96;
                speed = 4;
            }
            if (self->velocity.z == 0) {
                if (distanceToPlayer > 1600) {
                    self->acceleration.z = -16;
                    data->flags |= 1;
                }
                if (distanceToPlayer < 1200) {
                    self->acceleration.z = 16;
                    data->flags |= 2;
                }
            } else if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 0) != 0) {
                self->velocity.z = 0;
            }
        }
    } else {
        accel = 384;
        speed = 16;
        data->statusData.bytes.status |= BONNE_DRACHE_ROTATE_AROUND_PIVOT;
        if (BonneDrache_KeepDistanceFromPlayer(self, 1024) != 0) {
            data->flags &= ~3;
            data->statusData.bytes.status &= ~BONNE_DRACHE_ROTATE_AROUND_PIVOT;
        }
    }
    BonneDrache_SaulKada_HoverAbovePlayer(self);
    value = (short)self->turnAcceleration;
    BonneDrache_SaulKada_TurnTowardPlayer(self, accel, speed);
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (((self->turnAcceleration ^ value) & 0x8000) == 0 && distanceToPlayer < 1600) {
        if (--data->legTimer == 0) {
            if (self->velocity.z > 0) {
                self->step = 7;
            } else {
                self->step = 15;
            }
            ENTITY_RESET_PHASE(self);
        }
    } else {
        data->legTimer = 120;
    }
    if ((signed char)data->counter > 60 && self->velocity.z == 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
        data->flags &= ~8;
    }
    value = data->flags;
    if ((data->statusData.bytes.moveFlags & 2) && (value & 3)) {
        if (value & 1) {
            self->step = 14;
        } else {
            self->step = 7;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBB1C */
void UpdateBonneDrache_SulphurBottomScene(Model *self)
{
    BonneDracheSceneData *data = BONNE_DRACHE_SCENE_DATA(self);
    EventScene *scene = &g_eventScene;
    short frame;
    int frameCount;
    int factor;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveModel(self);
                return;
            }
            self->collisionShape = &g_bonneDracheSulphurBottomSceneCollisionShape;
            self->airborne = 0;
            ZeroWordRange(data, &self->data.words[3]);
            self->rotation.roll = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            ENTITY_START_STATE(self, 1);
            data->targetYData.targetY = data->startY = self->position.components.y.value;
            data->frameData.frame = 0;
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->rotation.pitch = 56;
                    data->targetYData.units.targetYUnits += 500;
                    data->frameCount = 12;
                    break;
                case 1:
                    self->rotation.pitch = 112;
                    data->targetYData.units.targetYUnits += 600;
                    data->frameCount = 15;
                    break;
                default:
                    self->rotation.pitch = 88;
                    data->targetYData.units.targetYUnits += 450;
                    data->frameCount = 10;
                    break;
            }
            self->position.components.y.value = data->targetYData.targetY;
            return;
        case 1:
            frame = data->frameData.frame;
            if (frame == 0) {
                self->position.components.y.value = data->targetYData.targetY;
                data->frameData.frame++;
                return;
            }
            frameCount = data->frameCount;
            if (frame == frameCount - 1) {
                self->position.components.y.value = data->startY;
                data->frameData.frame = 0;
                ENTITY_START_STATE(self, 2);
                return;
            }
            factor = ((frame - frameCount) * 256) / frameCount;
            factor = factor * factor >> 8;
            self->position.components.y.value = (data->targetYData.targetY - data->startY >> 8) * factor + data->startY;
            data->frameData.frame++;
            return;
        case 2:
            self->position.components.y.value = data->startY + SIN(data->frameData.frame << 6) * 512;
            if (scene->cueTime < 230 && (data->frameData.frame & 3) == 0) {
                BonneDrache_FireTwinShots(self);
            }
            data->frameData.frame++;
            return;
    }
}

/* 0x800EFCD0 */
void BonneDrache_Pokte_BobUpAndDown(Model *self, BonneDracheData *data)
{
    self->position.components.y.parts.units =
        data->work.hover.baseHeight - ((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
    data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
}

/* 0x800EFD10 */
void BonneDrache_Pokte_BobUpAndDown2(Model *self, BonneDracheData *data)
{
    self->position.components.y.parts.units =
        data->work.hover.baseHeight - ((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
    data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
}

extern Handler g_bonneDrachePokteSteps[];

/* 0x800EF964 */
void BonneDrache_Pokte_RunAction(Model *self, BonneDracheData *track, EventScene *scene)
{
    SceneContextAction action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_bonneDrachePokteSteps[scene->actorTimeData.actor.actorCue];
        if (action) {
            action(self, track, scene);
        }
    }
}

extern ModelFunc g_bonneDracheSulphurBottomStates[];

/* 0x800EEA94 */
void UpdateBonneDrache_SulphurBottom(Model *self)
{
    ENTITY_HANDLER(self, g_bonneDracheSulphurBottomStates, state)(self);
}

extern ModelFunc g_bonneDracheSpinnerStates[];

/* 0x800EEC24 */
void UpdateBonneDrache_SulphurBottomSpinner(Model *self)
{
    ENTITY_HANDLER(self, g_bonneDracheSpinnerStates, state)(self);
}

/* 0x800F03F8 */
void BonneDrache_SaulKada_WaitForPlayerThenStrafe(Model *self)
{
    int angleToPlayer;
    int trigger;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0xe4;
            data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            trigger = GetEntityDistance((struct EntityBody *)player, (struct EntityBody *)self) < 10000;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                trigger = IsStageFlagSet((signed char)self->spawn.settings.spawnSetting2);
            }
            if (trigger == 0 && (data->statusData.bytes.moveFlags & 2) != 0) {
                return;
            }
            ENTITY_START_PHASE(self, 2);
        case 2:
            ResetBonneDracheMotion(self);
            data->statusData.bytes.status &= ~BONNE_DRACHE_NO_LOCK_ON;
            self->acceleration.y = -16;
            data->climb = 0;
            data->flags |= 4;
            ENTITY_START_PHASE(self, 3);
        case 3:
            if (BonneDrache_OscillateNearPlayerHeight(self, 512) != 0) {
                angleToPlayer = ShortestAngleDelta12(
                    self->rotation.heading, GetHeadingTo(&player->position.coordinates, &self->position.coordinates));
                if ((unsigned)(angleToPlayer + 512) <= 1024) {
                    if (angleToPlayer >= 0) {
                        self->acceleration.x = -16;
                    } else {
                        self->acceleration.x = 16;
                    }
                    ENTITY_START_PHASE(self, 4);
                } else {
                    BonneDrache_ChooseNextState(self);
                }
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            return;
        case 4:
            self->velocity.z = -1024;
            self->velocity.x = 0;
            ENTITY_START_PHASE(self, 5);
            self->targetZData.flightHeading = self->rotation.heading;
        case 5:
            self->velocity.x += self->acceleration.x;
            if ((uint16_t)(self->velocity.x + 512) >= 1024) {
                ENTITY_START_PHASE(self, 6);
            }
            BonneDrache_SaulKada_TurnTowardPlayer(self, 384, 16);
            MovePositionAtHeading(&self->position.coordinates, self->targetZData.flightHeading, self->velocity.x,
                                  self->velocity.y, 0);
            return;
        case 6:
            self->velocity.x -= self->acceleration.x;
            if (((self->velocity.x ^ self->acceleration.x) & 0x8000) != 0) {
                self->acceleration.x = 0;
                self->velocity.x = 0;
                self->velocity.z = 0;
                BonneDrache_ChooseNextState(self);
            }
            BonneDrache_SaulKada_TurnTowardPlayer(self, 384, 16);
            MovePositionAtHeading(&self->position.coordinates, self->targetZData.flightHeading, self->velocity.x,
                                  self->velocity.y, 0);
            return;
        default:
            return;
    }
}

/* 0x800F0758 */
void BonneDrache_SaulKada_FlyInUntilNearPlayer(Model *self)
{
    int distanceToPlayer;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    if (self->phase == 0) {
        ResetBonneDracheMotion(self);
        data->statusData.bytes.status = 0x20;
        data->flags |= BONNE_DRACHE_NO_WALL_COLLISION;
        self->velocity.z = -3072;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    distanceToPlayer = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distanceToPlayer < 7000) {
        self->step = 12;
        ENTITY_RESET_PHASE(self);
        PlaySoundAt(SOUND_BONNE_DRACHE_FLYBY, &self->position.coordinates);
    }
}

/* 0x800EFD50 */
void BonneDrache_Pokte_HoverThenRise(Model *self, BonneDracheData *data, EventScene *scene)
{
    Unit *particle;
    int i;
    int radius;
    int angle;
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->step = 0;
        self->phase = 0;
    }
    switch (self->step) {
        case 0:
            data->work.hover.bobPhase = 0;
            self->velocity.y = 0;
            self->step++;
        case 1:
            self->position.components.y.parts.units =
                data->work.hover.baseHeight -
                (short)((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
            if ((signed char)self->spawn.settings.spawnSetting != 0 && (short)data->work.hover.bobPhase == 0) {
                self->spawn.settings.spawnSetting = 0;
                data->work.hover.countdown = 4;
                self->step++;
            } else {
                data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
            }
            break;
        case 2:
            self->velocity.y += 8;
            if (self->velocity.y >= 256) {
                self->velocity.y = 256;
                self->step++;
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, -self->velocity.y, 0);
    if (data->work.hover.countdown > 0) {
        for (i = 0; i < 4; i++) {
            particle = CreateCommonUnit();
            if (particle != 0) {
                particle->type = 3;
                particle->subtype = 0;
                particle->flags |= 1;
                particle->variant = 10;
                angle = i * 1024 + data->work.hover.countdown * 512;
                radius = (NEXT_RANDOM2() & 0x1f) + 180;
                *(uint16_t *)&particle->spawn.values.spawnValue = angle;
                angle = (angle >> 6) + (NEXT_RANDOM2() & 7);
                particle->position.x =
                    (short)((g_sinTable64[angle & 0x3f] * radius) >> 12) + self->position.components.x.parts.units;
                particle->position.y = (NEXT_RANDOM2() & 3) | -0xc0;
                particle->position.z =
                    self->position.components.z.parts.units - (short)((g_cosTable64[angle & 0x3f] * radius) >> 12);
            }
        }
        data->work.hover.countdown--;
    }
}

/* 0x800EF9B4 */
void BonneDrache_Pokte_DescendAndHover(Model *self, BonneDracheData *data)
{
    Unit *particle;
    int i;
    int radius;
    int angle;
    switch (self->step) {
        case 0:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.parts.units >= data->work.hover.topHeight) {
                self->step++;
            }
            break;
        case 1:
            self->velocity.y -= 8;
            if (self->velocity.y <= 64) {
                self->velocity.y = 64;
                if (self->phase == 0 && self->position.components.y.parts.units >= data->work.hover.baseHeight - 96) {
                    data->work.hover.countdown = 4;
                    self->phase++;
                }
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
            if (self->position.components.y.parts.units >= data->work.hover.baseHeight) {
                self->step++;
                self->position.components.y.parts.units = data->work.hover.baseHeight;
                data->work.hover.bobPhase = 0;
            }
            break;
        case 2:
            self->position.components.y.parts.units =
                data->work.hover.baseHeight - ((g_sinTable64[(data->work.hover.bobPhase >> 1) & 0x3f] * 32) >> 12);
            if ((signed char)self->spawn.settings.spawnSetting != 0 && (short)data->work.hover.bobPhase == 0) {
                self->spawn.settings.spawnSetting = 0;
                self->step++;
                self->velocity.y = 0;
            } else {
                data->work.hover.bobPhase = (data->work.hover.bobPhase + 1) & 0x7f;
            }
            break;
    }
    if (data->work.hover.countdown > 0) {
        for (i = 0; i < 4; i++) {
            particle = CreateCommonUnit();
            if (particle != 0) {
                particle->type = 3;
                particle->subtype = 0;
                particle->flags |= 1;
                particle->variant = 10;
                angle = i * 1024 + data->work.hover.countdown * 512;
                radius = (NEXT_RANDOM2() & 0x1f) + 180;
                *(uint16_t *)&particle->spawn.values.spawnValue = angle;
                angle = (angle >> 6) + (NEXT_RANDOM2() & 7);
                particle->position.x =
                    ((g_sinTable64[angle & 0x3f] * radius) >> 12) + self->position.components.x.parts.units;
                particle->position.y = (NEXT_RANDOM2() & 3) | -0xc0;
                particle->position.z =
                    self->position.components.z.parts.units - ((g_cosTable64[angle & 0x3f] * radius) >> 12);
            }
        }
        data->work.hover.countdown--;
    }
}

/* 0x800F0288 */
void BonneDrache_SaulKada_WaitForPlayer(Model *self)
{
    int distanceToPlayer;
    int trigger;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0xe0;
            data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            distanceToPlayer = GetEntityDistance((struct EntityBody *)player, (struct EntityBody *)self);
            trigger = distanceToPlayer < 10000;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                trigger = IsStageFlagSet((signed char)self->spawn.settings.spawnSetting2);
            }
            if (trigger == 0 && (data->statusData.bytes.moveFlags & 2) != 0) {
                return;
            }
            ENTITY_START_PHASE(self, 2);
        case 2:
            ResetBonneDracheMotion(self);
            data->statusData.bytes.status &= ~BONNE_DRACHE_NO_LOCK_ON;
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&player->position.coordinates,
                                                                                     &self->position.coordinates)) +
                           ANGLE_45) <= ANGLE_90) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            } else {
                ENTITY_START_PHASE(self, 3);
            }
            return;
        case 3:
            self->acceleration.y = -16;
            data->climb = 0;
            data->flags |= 4;
            ENTITY_START_PHASE(self, 4);
        case 4:
            if (BonneDrache_OscillateNearPlayerHeight(self, 512) != 0) {
                BonneDrache_ChooseNextState(self);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    }
}

/* 0x800EF830 */
void UpdateBonneDrache_Pokte(Model *self)
{
    g_bonneDrachePokteStates[self->state](self, BONNE_DRACHE_DATA(self), &g_eventScene);
    if (self->flags & ENTITY_ACTIVE) {
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800F715C */
void UpdateBonneDrache_Kimotoma(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bonneDracheKimotomaStates[self->state](self);
}

/* 0x800EEDF0 */
void BonneDrache_SulphurBottomSpinner_Remove(Model *self)
{
    RemoveModel(self);
}

/* 0x800F0AD4 */
void BonneDrache_SaulKada_TurnTowardHomeAndGo(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int turnDelta;
    EntityPosition home;
    BonneDracheData *data;
    short *forwardSpeed;
    data = (BonneDracheData *)&self->data;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x20;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -16;
        home.x.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting3 << 24) >> 15) + 256;
        home.y.value = self->position.components.y.value;
        home.z.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting4 << 24) >> 15) + 256;
        turnDelta =
            ShortestAngleDelta12((int)self->rotation.heading, (int)GetHeadingTo(&home, &self->position.coordinates));
        if (turnDelta < 0) {
            self->turnAcceleration = 16;
        }
        if (turnDelta > 0) {
            *(short *)&self->turnAcceleration = -16;
        }
        self->targetZData.turnRemaining = 1024;
        ENTITY_START_PHASE(self, 1);
    }
    if ((data->statusData.bytes.moveFlags & 2) == 0) {
        data->flags |= 1;
        self->targetZData.turnRemaining -= abs(self->turnSpeed);
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 384) != 0) {
            *forwardSpeed = -384;
        }
    } else {
        self->targetZData.turnRemaining = 1024;
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 0) != 0) {
            data->flags &= 0xfc;
            *forwardSpeed = 0;
        }
    }
    BonneDrache_SaulKada_HoverAbovePlayer(self);
    ApplyBonneDracheTurnSpeed(self, 384);
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if (self->targetZData.turnRemaining < 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F7268 */
void BonneDrache_Kimotoma_RunVariant(Model *self)
{
    if (!self->variant) {
        BonneDrache_Kimotoma_LandOnFloor(self, &g_eventScene);
    } else {
        BonneDrache_Kimotoma_AccelerateUp(self, &g_eventScene);
    }
}

extern ModelFunc g_bonneDracheSulphurBottomVariant1States[];

/* 0x800EEE10 */
void UpdateBonneDrache_SulphurBottom_Variant1(Model *self)
{
    ENTITY_HANDLER(self, g_bonneDracheSulphurBottomVariant1States, state)(self);
}

/* 0x800F097C */
void BonneDrache_SaulKada_TurnBack(Model *self)
{
    if ((self->variant & 0xf) == 0) {
        BonneDrache_SaulKada_SlowAndTurnAround(self);
        return;
    }
    BonneDrache_SaulKada_TurnTowardHomeAndGo(self);
}

/* 0x800F0624 */
void BonneDrache_SaulKada_ClimbAway(Model *self)
{
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    uint32_t random;
    short unusedA;
    short unusedB;
    int heightAboveTarget;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x60;
        ResetBonneDracheMotion(self);
        data->flags |= BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.y = -16;
        self->acceleration.z = -16;
        self->velocity.z = 0;
        random = NEXT_RANDOM2();
        self->rotation.roll = (random & 0x3f) - 32;
        data->climb = -48;
        ENTITY_START_PHASE(self, 1);
        self->targetZData.targetY = self->position.components.y.parts.units - 800;
    }
    heightAboveTarget = self->position.components.y.parts.units - self->targetZData.targetY;
    if (heightAboveTarget > ComputeFixedPointProjectionTerm((int)self->velocity.y, -(int)self->acceleration.y) >> 16) {
        if (ApproachVerticalSpeed(self, 768) != 0) {
            self->velocity.y = -768;
        }
    } else {
        if (ApproachVerticalSpeed(self, 0) != 0) {
            self->velocity.y = 0;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, 0);
    if (self->velocity.y == 0) {
        self->step = 16;
        ENTITY_RESET_PHASE(self);
    }
}
