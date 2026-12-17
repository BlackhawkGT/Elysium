#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "small_actors.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "reaverbot_functions.h"
#include "nino_gun_crewman.h"
#include "entity_views.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800EBA10 */
void NinoGunCrewman_RunStep(Actor *self)
{
    int result;
    uint32_t lifted;
    result = NinoGunCrewman_TakeHit(self);
    if (result != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    g_ninoGunCrewmanSteps[self->step](self);
    result = NinoGunCrewman_MoveWithCollision(self);
    if ((result != 0) && ((NINO_GUN_CREWMAN_DATA(self)->status & 8) == 0)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EC3A8 */
uint32_t BounceNinoGunCrewman(Actor *self, uint32_t heading)
{
    if ((NINO_GUN_CREWMAN_DATA(self)->contact & 2) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 2);
        self->velocity.z >>= 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += 64;
    return 0;
}

/* 0x800EC094 */
void NinoGunCrewman_SlideAfterThrow(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->rotation.pitch = 0;
        ENTITY_START_PHASE(self, 1);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, self->headPitchData.travelHeading, 0, 0, self->velocity.z);
}

/* 0x800EBEBC */
void NinoGunCrewman_KnockedDown(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int angleGap;
    int landed;
    if ((data->contact & 1) != 0) {
        self->acceleration.z = 0;
        self->velocity.z = 0;
    }
    switch (self->phase) {
        case 0:
            data->status = 0x19;
            angleGap = ShortestAngleDelta12(self->rotation.heading, data->hitHeading);
            self->animation = 5;
            self->velocity.z = 384;
            self->acceleration.z = -16;
            if ((data->hit.flags & HIT_HEAVY) != 0) {
                self->velocity.y = -384;
            } else {
                self->velocity.y = -192;
            }
            if (angleGap + 1024U < ANGLE_180) {
                self->velocity.z = -(uint16_t)self->velocity.z;
                self->acceleration.z = -(uint16_t)self->acceleration.z;
            }
            self->acceleration.y = 64;
            PlaySoundAt(SOUND_NINO_GUN_CREWMAN_KNOCKED_DOWN, &self->position.coordinates);
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = BounceNinoGunCrewman(self, self->rotation.heading);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if ((data->contact & 4) != 0) {
                self->airborne = 1;
                ENTITY_START_PHASE(self, 1);
            } else {
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->step = 6;
                    ENTITY_RESET_PHASE(self);
                    self->spawn.settings.spawnSetting4 = 0;
                }
            }
            break;
    }
    if (((self->animationEvents & 1) != 0) &&
        (self->velocity.z = self->velocity.z + (uint16_t)self->acceleration.z,
         0 <= (short)((uint16_t)self->velocity.z ^ (uint16_t)self->acceleration.z))) {
        self->velocity.z = 0;
    }
}

/* 0x800EC2A4 */
void NinoGunCrewman_MoveAndBounce(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int landed;
    if ((data->contact & 1) != 0) {
        self->velocity.z >>= 1;
    }
    if ((self->phase == 0) && ((data->hit.flags & HIT_BODY) != 0)) {
        self->velocity.z >>= 1;
        self->headPitchData.travelHeading += ANGLE_180;
        data->status |= 4;
        ENTITY_START_PHASE(self, 1);
    }
    landed = BounceNinoGunCrewman(self, self->headPitchData.travelHeading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MovePositionAtHeading(&self->position.coordinates, self->headPitchData.travelHeading, 0, self->velocity.y,
                                  self->velocity.z);
            self->airborne = 1;
            self->subPhase = 1;
        } else {
            self->airborne = 0;
            ENTITY_START_STATE(self, 0x501);
        }
    }
    NinoGunCrewman_MoveWithCollision(self);
}

/* 0x800EC108 */
void NinoGunCrewman_GetUp(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBE2C */
void NinoGunCrewman_Fall(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int landed;
    switch (self->phase) {
        case 0:
            self->animation = 3;
            data->status = 9;
            self->acceleration.y = 64;
            self->velocity.y = 0;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = BounceNinoGunCrewman(self, self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EBD10 */
void NinoGunCrewman_TurnAwayFromWall(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    uint32_t collision;
    int turn;
    uint32_t heading;
    EntityPosition awayPoint;

    if (self->phase == 0) {
        data->status = 0;
        collision = self->mapCollision;
        awayPoint.z.value = 0;
        awayPoint.x.value = 0;
        if ((collision & COLLISION_WALL_PLUS_X) != 0) {
            awayPoint.x.value = -0x1000000;
        }
        if ((collision & COLLISION_WALL_MINUS_X) != 0) {
            awayPoint.x.value = 0x1000000;
        }
        if ((collision & COLLISION_WALL_PLUS_Z) != 0) {
            awayPoint.z.value = -0x1000000;
        }
        if ((collision & COLLISION_WALL_MINUS_Z) != 0) {
            awayPoint.z.value = 0x1000000;
        }
        awayPoint.x.value += self->position.components.x.value;
        awayPoint.z.value += self->position.components.z.value;
        heading = GetHeadingTo(&awayPoint, &self->position.coordinates);
        turn = ShortestAngleDelta12(self->rotation.heading, heading);
        self->turnSpeed = (turn < 0) ? -48 : 48;
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & 1) == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBB94 */
void NinoGunCrewman_RunFromPlayer(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int headingFromPlayer;
    int turnSpeed;
    switch (self->phase) {
        case 0:
            self->animation = 3;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -320;
            data->status = 0;
            NEXT_RANDOM2();
            if (((uint8_t)(0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1) != 0) {
                turnSpeed = 1536;
            } else {
                turnSpeed = -1536;
            }
            self->turnSpeed = turnSpeed;
            ENTITY_START_PHASE(self, 1);
        case 1:
            headingFromPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, headingFromPlayer + self->turnSpeed, 48);
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->frameCount & 7) == 0) {
        NEXT_RANDOM2();
        if ((int)(0x15c200u << (g_randomSeed & 0x1f)) < 0) {
            NinoGunCrewman_SpawnRisingSmoke(self, -140, 8);
        }
    }
    data->frameCount++;
}

/* 0x800EC6C4 */
Model *NinoGunCrewman_SpawnRisingSmoke(Actor *self, short height, uint8_t variant)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 3;
        model->variant = variant;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = self->position.components.x.parts.units;
        model->position.components.y.parts.units = self->position.components.y.parts.units + height;
        model->position.components.z.parts.units = self->position.components.z.parts.units;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 4;
    }
    return model;
}

/* 0x800EC428 */
uint32_t NinoGunCrewman_MoveWithCollision(Actor *self)
{
    uint16_t floorHeight;
    uint32_t test;
    int floorY;
    int bounced;
    uint32_t collision;
    EntityRotation angles;
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);

    collision = 0;
    data->contact = 0;
    test = TestEntityMapCollision((EntityBody *)self);
    if ((test & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)test < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->status & 1) != 0) {
            angles.pitch = self->rotation.pitch;
            angles.heading = self->headPitchData.travelHeading;
            angles.roll = self->rotation.roll;
            bounced = ReflectAnglesOnCollision(&angles, collision);
            if (bounced != 0) {
                data->contact |= 2;
            }
            self->headPitchData.travelHeading = (uint16_t)angles.heading;
            self->rotation.roll = (uint16_t)angles.roll;
        }
    }
    if ((signed char)self->airborne == 0) {
        floorY = GetEntityFloorHeight((EntityBody *)self);
        if (32 < floorY - self->position.components.y.parts.units) {
            data->contact |= 4;
            return 1;
        }
        self->position.components.y.parts.units = (short)floorY;
        return 0;
    }
    if (((data->status & 1) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        floorHeight = GetEntityFloorHeight((EntityBody *)self);
        self->position.components.y.parts.units = floorHeight;
        data->contact |= 2;
    }
    return 0;
}

/* 0x800EC14C */
void NinoGunCrewman_Carried(Actor *self)
{
    if (self->step == 0) {
        NinoGunCrewman_HoldWhileLifted(self);
        return;
    }
    NinoGunCrewman_MoveAndBounce(self);
}

/* 0x800EB930 */
void NinoGunCrewman_Init(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->headTurnData.aimPitch = 0;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_ninoGunCrewmanCollisionShape;
    self->extraCollisionShapes = g_ninoGunCrewmanExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->offScreenTimer = 30;
    ENTITY_START_STATE(self, 1);
}
