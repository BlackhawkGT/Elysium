#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "nino_gun_crewman.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "small_actors.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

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

/* 0x800EBAAC */
void NinoGunCrewman_JumpOutSmoking(Actor *self)
{
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int landed;
    if (self->phase == 0) {
        data->status = 0x19;
        self->animation = 1;
        self->velocity.z = 0;
        self->velocity.y = -768;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    landed = BounceNinoGunCrewman(self, self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y, 0);
            self->airborne = 1;
            self->subPhase = 1;
        } else {
            self->airborne = 0;
            self->step = 6;
            ENTITY_RESET_PHASE(self);
        }
    }
    if ((data->downCount & 3) == 0) {
        NinoGunCrewman_SpawnRisingSmoke(self, 0, 8);
    }
    data->downCount++;
}

/* 0x800EC5C8 */
int NinoGunCrewman_TakeHit(Actor *self)
{
    uint32_t hit;
    NinoGunCrewmanData *data;
    EntityStats *stats;
    uint32_t damage;
    uint32_t staggered;
    staggered = 0;
    data = NINO_GUN_CREWMAN_DATA(self);
    hit = data->hit.flags;
    stats = g_entityStats[self->type];
    damage = hit & HIT_DAMAGE;
    if ((data->status & NINO_GUN_CREWMAN_IGNORES_HITS) != 0) {
        return 0;
    }
    if ((damage != 0) && ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN)) != 0)) {
        if ((int)(data->damageTaken + damage) >= 32) {
            staggered = 1;
            data->damageTaken = 0;
        } else {
            data->damageTaken += (char)damage;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((hit & HIT_FROM_PLAYER) != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                AdjustReputation(-(uint32_t)stats->hitRadiusData.hitReputationCost);
            } else {
                AdjustReputation(-(uint32_t)stats->reputationCost);
                staggered = 1;
                data->damageTaken = 0;
            }
        }
    }
    return staggered;
}

/* 0x800EC760 */
void NinoGunCrewman_LowerReputation(Actor *self)
{
    SmallEntity *smallEntity;
    int hit = (signed char)self->spawn.settings.spawnSetting4 << 16;
    if (self->state == 2) {
        /* AdjustReputation never reads the second argument, the saved hit flags. */
        ((int (*)())AdjustReputation)(-g_entityStats[self->type]->stunDamage << 12, hit);
        smallEntity = CreateSmallEntity();
        if (smallEntity != 0) {
            smallEntity->flags = ENTITY_ACTIVE;
            smallEntity->type = 0x1b; /* a message trigger */
            smallEntity->variant = 0;
            smallEntity->spawn.values.spawnValue = 0x16;
            smallEntity->spawn.settings.spawnSetting3 = 0x7f;
            smallEntity->extra.gameFlag = -1;
        }
    }
}

/* 0x800EB654 */
void UpdateNinoGunCrewman(Actor *self)
{
    EntityPosition *position;
    NinoGunCrewmanData *data;
    EntityStats *stats;
    int distance3D;
    short sphereCenter[3];
    uint32_t sphereMode;
    self->previousAnimation = self->animation;
    data = NINO_GUN_CREWMAN_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    position = &self->position.coordinates;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ninoGunCrewmanStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        distance3D = GetDistance3D(position, &g_player.position.coordinates);
        if ((data->contact & 8) != 0) {
            if (distance3D > g_drawDistance * 4 || IsOffScreenAndFar(position, 0) != 0) {
                NinoGunCrewman_LowerReputation(self);
                RemoveActor(self);
                return;
            }
        }
        if (self->position.components.y.parts.units > g_drawDistance * 2) {
            NinoGunCrewman_LowerReputation(self);
            RemoveActor(self);
            return;
        }
        if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
            if (--data->offScreenTimer == 0) {
                NinoGunCrewman_LowerReputation(self);
                RemoveActor(self);
                return;
            }
        } else {
            data->offScreenTimer = 30;
        }
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
            data->animationFrame = 0;
        }
        g_poseParts[1].pitch += self->headTurnData.aimPitch;
        g_poseParts[1].heading += self->moveHeading;
        SetOriginalStackRootTransformCaller(0x1F8003B8, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
        UpdateAnimationRootTransform(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        sphereMode = data->status;
        sphereCenter[0] = self->position.components.x.parts.units;
        sphereCenter[1] = self->position.components.y.parts.units - 100;
        sphereCenter[2] = self->position.components.z.parts.units;
        if ((sphereMode & 4) == 0) {
            if ((sphereMode & 2) == 0) {
                AddHitSphere(sphereCenter, &data->hit,
                             (uint32_t)self->index << 24 |
                                 (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0x10)),
                             HIT_BODY);
            } else {
                AddHitSphere(sphereCenter, &data->hit,
                             (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200010),
                             stats->contactDamage | HIT_FROM_PLAYER);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            WriteOriginalStackBeforeShadow(self, 64, 256, 0, 40); /* original stack */
            AddShadow((EntityBody *)self, 64, 256, 0);
            QueueCollisionProbe(self, 1, -1, 0);
            QueueCollisionBody(self);
            return;
        }
        QueueCollisionBody(self);
    }
}

/* 0x800EC18C */
void NinoGunCrewman_HoldWhileLifted(Actor *self)
{
    Player *player = &g_player;
    NinoGunCrewmanData *data = NINO_GUN_CREWMAN_DATA(self);
    int release;
    uint16_t playerHeading;
    LongVector throwVelocity;
    if (self->phase == 0) {
        data->status = 8;
        self->animation = 4;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -192, -768);
            self->velocity.x = 0;
            self->velocity.y = (short)throwVelocity.y;
            self->velocity.z = (short)throwVelocity.z;
            data->status = 0xb;
        } else {
            self->velocity.y = -448;
            self->velocity.z = -256;
            data->status = 9;
        }
        self->animation = 1;
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.pitch = 0;
        self->airborne = 1;
        self->rotation.heading = playerHeading;
        self->headPitchData.travelHeading = playerHeading;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        NinoGunCrewman_MoveAndBounce(self);
    }
}
