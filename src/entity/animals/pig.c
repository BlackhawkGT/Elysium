#include "actor_state_views.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "carryable_actor_data.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "pig_behavior.h"
#include "pig_movement.h"
#include "pig_update.h"
#include "pig_variant1_motion.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F05B4 */
signed char g_pigWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x800F0608 */
signed char g_pigIdleTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x800F93E4 */
unsigned char g_pigWalkTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x800F93F4 */
unsigned char g_pigDazedTimes[16] = {
    15, 30, 15, 30, 15, 15, 30, 15, 15, 30, 45, 15, 15, 30, 15, 30,
};

extern ActorFunc g_pigCarriedSteps[];

/* 0x800EAC50 */
void Pig_SquealAndRemove(Actor *self)
{
    Unit *spawned;
    spawned = CreateCommonUnit();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0;
        spawned->variant = 3;
        spawned->spawnFlags |= 5;
        spawned->position.x = self->position.components.x.parts.units;
        spawned->position.y = self->position.components.y.parts.units;
        spawned->position.z = self->position.components.z.parts.units;
        spawned->spawn.values.spawnValue = 0x40;
    }
    PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
    self->state = 4;
}

/* 0x800EAF28 */
uint32_t Pig_MoveWithCollision(Actor *self)
{
    int floorY;
    CarryableActorData *data = PIG_DATA(self);
    QueueCollisionBody(self);
    self->mapCollision = 0;
    floorY = TestEntityMapCollision((EntityBody *)self);
    if (floorY < 0) {
        self->mapCollision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)self->mapCollision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((self->mapCollision & COLLISION_WALL) != 0 &&
            (data->headingData.bytes.status & PIG_BOUNCES_OFF_WALLS) != 0) {
            ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
            data->headingData.bytes.status &= ~PIG_BOUNCES_OFF_WALLS;
            self->velocity.z >>= 1;
        }
        if ((self->mapCollision & COLLISION_CEILING) != 0 && self->velocity.y < 0) {
            self->velocity.y = -(self->velocity.y >> 2);
        }
    }
    floorY = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne != 0) {
        if (self->velocity.y > 0 && self->position.components.y.parts.units >= floorY) {
            self->velocity.y = 0;
            self->position.components.y.parts.units = (short)floorY;
            self->airborne = 0;
        } else {
            self->velocity.y += self->acceleration.y;
        }
    } else {
        if (floorY - self->position.components.y.parts.units > 16) {
            data->headingData.bytes.status |= PIG_BOUNCES_OFF_WALLS;
            self->airborne = 1;
            return 0xffffffff;
        }
        self->position.components.y.value = (uint32_t)floorY << 16;
    }
    return 0;
}

/* 0x800EAAC0 */
void Pig_SlideAfterThrow(Actor *self)
{
    CarryableActorData *data;
    data = PIG_DATA(self);
    if (((self->entityCollision & COLLISION_WALL) != 0) &&
        ((data->headingData.bytes.status & PIG_BOUNCES_OFF_WALLS) != 0)) {
        ReflectAnglesOnCollision(&self->rotation, self->entityCollision);
        data->headingData.bytes.status &= ~PIG_BOUNCES_OFF_WALLS;
        self->velocity.z = self->velocity.z >> 1;
    }
    switch (self->phase) {
        case 0:
            if ((data->parentData.collision.hit.flags & HIT_BODY) != 0) {
                self->rotation.heading += ANGLE_180;
                AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                         self->position.components.y.parts.units,
                                         self->position.components.z.parts.units);
            }
            if (self->airborne == 0) {
                self->velocity.y = 0;
                self->velocity.z = self->velocity.z >> 1;
                if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 9;
                    data->animationStartFrameData.animation.animationStartFrame = 0;
                    self->phase++;
                }
            }
            break;
        case 1:
            self->velocity.y = 0;
            self->velocity.z = self->velocity.z >> 1;
            if (self->animationStatus == 0xff) {
                ENTITY_START_STATE(self, 1);
                data->animationStartFrameData.animation.walkTimer = 0;
                data->headingData.bytes.status &= ~(PIG_HURTS_ON_TOUCH | PIG_KNOCKED_FLYING | PIG_HURT);
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y, self->velocity.z);
    data->headingData.bytes.status |= PIG_BOUNCES_OFF_WALLS;
    Pig_MoveWithCollision(self);
}

/* 0x800E97AC */
void Pig_ChooseAction(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    uint32_t nextSeed;
    uint8_t direction;
    short turn;
    uint8_t *step = &self->step;
    short random;
    nextSeed = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = nextSeed;
    random = (short)nextSeed;
    self->phase = 0;
    self->subPhase = 0;
    if (Pig_CheckPartnerNear(self) == 0) {
        if ((random & 7) == 0) {
            *step = 1;
            return;
        }
        data->headingData.bytes.action = (uint8_t)(0xaaaaaaaa >> ((random >> 3) & 0x1f)) & 1;
        *step = 2;
        if (((random >> 7) & 0xff) == 0) {
            *step = 2;
            self->phase = 1;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->animation = 0;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            NEXT_RANDOM2();
            data->timerData.timer = g_pigWanderTimes[g_randomSeed & 0xf];
            NEXT_RANDOM2();
            direction = (uint8_t)(0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
            data->headingData.bytes.action = direction;
            turn = direction ? 2047 : -2047;
            data->moveHeadingData.moveHeading = turn;
            data->moveHeadingData.moveHeading = turn + self->rotation.heading;
        }
    }
}

/* 0x800E9914 */
void Pig_IdleAndOink(Actor *self)
{
    short timer;
    CarryableActorData *data = PIG_DATA(self);
    int partnerNear;
    if (self->phase == 0) {
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0) {
            self->animation = 2;
        } else {
            self->animation = 3;
        }
        data->animationStartFrameData.animation.animationStartFrame = 0;
        NEXT_RANDOM2();
        data->timerData.timer = (short)g_pigIdleTimes[g_randomSeed & 0xf] * 2;
        self->phase++;
    }
    if ((data->timerData.timer & 0x1f) == 0) {
        PlaySoundAt(SOUND_PIG_OINK, &self->position.coordinates);
    }
    timer = --data->timerData.timer;
    if (timer == -1) {
        self->step = 0;
        self->phase = 0;
    }
    partnerNear = Pig_CheckPartnerNear(self);
    if (partnerNear == 0) {
        WakePigNearPlayer(self);
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    }
}

/* 0x800EA730 */
void Pig_WalkToPartner(Actor *self)
{
    char phase;
    EntityBody *partner;
    uint32_t partnerDistance;
    int16_t heading;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        self->step = 0;
        self->phase = 0;
        return;
    }
    partner = GetEntityByHandle(self->spawn.settings.spawnSetting);
    if (partner == 0) {
        return;
    }
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = -64;
            self->animation = 0;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->phase++;
        case 1:
            heading = GetHeadingTo(&partner->position.coordinates, &self->position.coordinates);
            data->moveHeadingData.moveHeading = heading;
            TurnEntityToward((struct EntityBody *)self, heading, 64);
            WakePigNearPlayer(self);
            partnerDistance = GetEntityDistance((struct EntityBody *)self, partner);
            if (partnerDistance > 72) {
                break;
            }
            partner->spawn.settings.spawnSetting3 |= 2;
            partner->spawn.values.spawnValue2 = 0x100;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            heading = GetHeadingTo(&partner->position.coordinates, &self->position.coordinates);
            self->rotation.heading = heading;
            self->animation = 3;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->phase++;
        case 2:
            partner->spawn.settings.spawnSetting2 = 1;
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800EA4EC */
void Pig_JumpFromHit(Actor *self)
{
    char phase;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = -512;
            self->velocity.z = -256;
            self->animation = 8;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moveHeadingData.moveHeading = data->parentData.second.hit.x & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->airborne != 0 || ((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->animation = 9;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->phase++;
            break;
        case 2:
            data->animationStartFrameData.animation.walkTimer = 0;
            data->headingData.bytes.status &= ~PIG_HURT;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, data->moveHeadingData.moveHeading, 0, self->velocity.y,
                          self->velocity.z);
}

/* 0x800E9410 */
void UpdatePig(Actor *self)
{
    uint32_t brightness;
    EntityHeader *linked;
    int dimming;
    CarryableActorData *data = PIG_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (data->shooterFlagsData.hits.totalHits > 16) {
        dimming = data->shooterFlagsData.hits.totalHits - 0x10 >> 2;
        if (dimming >= 15) {
            dimming = 14;
        }
        brightness = 16 - dimming;
    } else {
        brightness = 16;
    }
    self->tint = brightness | brightness << 5 | brightness << 10;
    data->headingData.bytes.status &= ~PIG_BOUNCES_OFF_WALLS;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        linked = GetEntityByHandle(self->spawn.settings.spawnSetting);
        if ((signed char)linked->flags == 0) {
            self->spawn.settings.spawnSetting = 0;
        }
    }
    g_pigStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              data->animationStartFrameData.animation.animationStartFrame);
        }
        if (ACTOR_STATE_DATA(self)->state.stateAndStep != 2) {
            AddShadow((struct EntityBody *)self, 56, 160, 0);
        }
        Pig_SetHitSpheres(self);
    }
}

/* 0x800E96A4 */
void Pig_RunStepUntilLifted(Actor *self)
{
    int result;
    uint32_t lifted;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    result = Pig_TakeDamage(self);
    if (result != 0) {
        if (data->shooterFlagsData.hits.totalHits < 32767) {
            data->shooterFlagsData.hits.totalHits++;
        }
        PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
        if ((data->headingData.bytes.status & PIG_KNOCKED_FLYING) != 0) {
            self->step = 6;
        } else {
            self->step = 5;
        }
        self->phase = 0;
    }
    g_pigRoamSteps[self->step](self);
    Pig_MoveWithCollision(self);
    lifted = TryPlayerLiftEntity(self, 0);
    if (lifted != 0) {
        ENTITY_START_STATE(self, 2);
        data->headingData.bytes.status |= PIG_NO_HIT_SPHERE;
    }
    result = IsPlayerExaminingEntity(self);
    if (result != 0 && g_dialogueEvent.active == 0) {
        BeginDialogueWithEntity((EntityBody *)self, 0x10000, 0, -1);
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800EC570 */
void Pig_KnockedFlying(Actor *self)
{
    char phase;
    short playerSpeed;
    CarryableActorData *data = PIG_DATA(self);
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.z = -256;
            playerSpeed = g_playerVelocityZ;
            self->animation = 8;
            self->velocity.y = (playerSpeed >> 2) - 256;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moveHeadingData.moveHeading = data->parentData.second.hit.x & ANGLE_MASK;
            self->phase++;
            break;
        case 1:
            if ((signed char)self->airborne != 0 || ((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->animation = 9;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->velocity.z = self->velocity.z >> 1;
            self->velocity.y = 0;
            self->phase++;
            break;
        case 2:
            if (self->animationStatus == 0xff) {
                data->shooterFlagsData.hits.hitCooldown = 8;
                data->animationStartFrameData.animation.walkTimer = 0;
                data->headingData.bytes.status &= ~PIG_HURT;
                self->step = 3;
                self->phase = 0;
                self->subPhase = 1;
            }
            break;
    }
    MovePositionAtHeading(&self->position.coordinates, data->moveHeadingData.moveHeading, 0, self->velocity.y,
                          self->velocity.z);
}

/* 0x800E95A8 */
void Pig_Init(Actor *self)
{
    CarryableActorData *data = (CarryableActorData *)&self->data;
    EntityStats *stats;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(data, &self->data.words[7]);
    self->animation = 2;
    self->previousAnimation = ANIMATION_NONE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->acceleration.z = 0;
    self->acceleration.x = 0;
    self->acceleration.y = 64;
    stats = EntityStatsOf(self->type);
    self->maxLife = stats->life;
    self->life = self->maxLife;
    self->collisionShape = &g_pigCollisionShape;
    self->extraCollisionShapes = g_pigExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    if (self->variant == 1) {
        self->extraCollisionShapeCount = 3;
    }
    self->airborne = 0;
    self->onEntity = 0;
    self->mapCollision = 0;
    self->entityCollision = 0;
    data->moodData.home.homeX = self->position.components.x.parts.units;
    data->moodData.home.homeZ = self->position.components.z.parts.units;
    data->headingData.bytes.status |= PIG_UNSEEN;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EA8B0 */
void Pig_RunCarriedStep(Actor *self)
{
    ENTITY_HANDLER(self, g_pigCarriedSteps, step)(self);
}

/* 0x800EC294 */
void Pig_NoticePlayerAndTurnAway(Actor *self)
{
    int turnLeft;
    int turnSize;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    switch (self->phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->animation = 0;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moveHeadingData.moveHeading =
                GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
            self->phase++;
            return;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->moveHeadingData.moveHeading, 384);
            turnSize = abs(turnLeft);
            if (turnSize > 384) {
                if (turnLeft > 0) {
                    self->animation = 6;
                } else {
                    self->animation = 5;
                }
                data->animationStartFrameData.animation.animationStartFrame = self->animationPose;
                return;
            }
            self->animation = 7;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->phase++;
            return;
        case 2:
            if (self->animationStatus == 0xff) {
                self->animation = 0;
                data->animationStartFrameData.animation.animationStartFrame = 0;
                NEXT_RANDOM2();
                data->headingData.bytes.action = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
                data->moveHeadingData.moveHeading =
                    GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->moveHeadingData.moveHeading += (data->headingData.bytes.action ? 2047 : -2047) & ANGLE_MASK;
                self->phase++;
            }
            return;
        case 3:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->moveHeadingData.moveHeading, 384);
            turnSize = abs(turnLeft);
            if (turnSize > 384) {
                if (turnLeft > 0) {
                    self->animation = 6;
                } else {
                    self->animation = 5;
                }
                data->animationStartFrameData.animation.animationStartFrame = self->animationPose;
                return;
            }
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        default:
            return;
    }
}

/* 0x800ED1A8 */
void UpdatePig_Variant1(Actor *self)
{
    uint16_t floorHeight;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_pigVariant1Actors[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->variant == 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
            AddShadow((struct EntityBody *)self, 48, 160, 0);
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (uint32_t)PIG_DATA(self)->parentData.second.animationFrame);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800ED2A4 */
void Pig_Variant1_InitPosed(Actor *self)
{
    CarryableActorData *work = PIG_DATA(self);
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(&self->data, &self->data.words[7]);
        self->collisionShape = &g_pigVariant1CollisionShape;
        self->scale.x = 416;
        self->scale.y = 416;
        self->scale.z = 416;
        self->animation = 3;
        self->previousAnimation = ANIMATION_NONE;
        work->parentData.second.animationFrame = self->spawn.settings.spawnSetting;
        self->state++;
    }
}

/* Plain char is unsigned here, so the countdowns and delay tables use signed char. */
/* 0x800EBBB0 */
void Servbot_Common_WalkAround(Actor *self)
{
    signed char value;
    uint32_t heading;
    CarryableActorData *data = PIG_DATA(self);
    value = self->phase;
    switch ((uint8_t)value) {
        case 0:
            self->animation = 4;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -192;
            NEXT_RANDOM2();
            data->moveHeadingData.stateTimer = (short)(signed char)g_pigWalkTimes[g_randomSeed & 0xf];
            SetEyesFrame(self, 0);
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moodData.behavior.mood = 1;
            data->moodData.behavior.startled = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (data->timerData.contactAndTurn.contact != 0) {
                self->rotation.heading += ANGLE_180;
                data->animationStartFrameData.animation.walkTimer = 30;
                ENTITY_START_PHASE(self, 2);
            } else {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                if ((signed char)data->timerData.contactAndTurn.turnSide != 0) {
                    heading += ANGLE_135;
                } else {
                    heading -= ANGLE_135;
                }
                TurnEntityTowardNoSnap((struct EntityBody *)self, heading, 32);
            }
            break;
        case 2:
            value = --data->animationStartFrameData.animation.walkTimer;
            if (value == 0) {
                ENTITY_START_PHASE(self, 1);
                data->timerData.contactAndTurn.turnSide ^= 1;
            }
            if (data->timerData.contactAndTurn.contact != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    data->moveHeadingData.stateTimer -= 1;
    if (data->moveHeadingData.stateTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EBD84 */
void Servbot_Common_Startle(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            SetEyesFrame(self, 6);
            PlaySoundAt(SOUND_BODY_THUD, &self->position.coordinates);
            if (self->life >= 0) {
                data->animationStartFrameData.animation.animationStartFrame = 0;
            } else {
                data->animationStartFrameData.animation.animationStartFrame = 7;
            }
            data->moodData.behavior.mood = 2;
            data->moodData.behavior.startled = 1;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 6;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                NEXT_RANDOM2();
                data->moveHeadingData.stateTimer = (short)(signed char)g_pigDazedTimes[g_randomSeed & 0xf];
                return;
            }
            break;
        case 3:
            data->moveHeadingData.stateTimer -= 1;
            if (data->moveHeadingData.stateTimer == 0) {
                self->step = 5;
                ENTITY_RESET_PHASE(self);
            }
            if (self->life < 0) {
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
    }
}
