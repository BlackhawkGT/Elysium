#include "actor_animation_status.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "geetz_wingtip_trail_work.h"
#include "golbesh_horokko.h"
#include "hit_record.h"
#include "horokko_contacts.h"
#include "jumping_horokko_callbacks.h"
#include "life_and_energy.h"
#include "long_vector_views.h"
#include "mammoo.h"
#include "menu_data.h"
#include "mirumijee_matrix_battery.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800E9994 */
uint32_t JumpingHorokko_FallAndBounce(Actor *self, uint32_t heading)
{
    int contacts;
    contacts = HOROKKO_DATA(self)->contact;
    if ((contacts & 0x10) != 0) {
        self->velocity.z = 0;
    }
    if ((contacts & 4) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z = self->velocity.z >> 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        PlaySoundAt(SOUND_BOUNCE_OFF_FLOOR, &self->position.coordinates);
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

void JumpingHorokko_StartJump(Actor *self);

/* 0x801009C4 */
uint8_t g_jumpingHorokkoModelVariants[8] = {
    2, 1, 0, 4, 3, 5, 0, 0,
};

/* 0x801009D4 */
uint8_t g_jumpingHorokkoStartModes[8] = {
    0, 0, 2, 1, 0, 0, 4, 0,
};

/* 0x801009CC */
uint8_t g_jumpingHorokkoStartSteps[8] = {
    3, 0, 12, 10, 1, 2, 13, 0,
};

/* 0x80100948 */
CollisionShape g_jumpingHorokkoCollisionShape = {
    -32, 32, -160, 0, -32, 32,
};

/* 0x800F0B90 */
signed char g_jumpingHorokkoSpinSpeeds[16] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
};

extern uint32_t g_jumpingHorokkoHitFlags[];
extern ActorFunc g_jumpingHorokkoStates[];

/* 0x800E8B18 */
void JumpingHorokko_LeapAtPlayer(Actor *self)
{
    EntityPosition target;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 0x48;
            self->acceleration.y = 64;
            *(short *)&self->phase = 1;
            self->animation = 0;
            data->extra.timer = 30;
        case 1:
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            if (--data->extra.timer == 0) {
                *(short *)&self->phase = 2;
                ResetScale(self);
            }
            break;
        case 2:
            *(short *)&self->phase = 3;
            self->animation = 2;
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            *(int *)&self->velocity = 0;
            self->velocity.x = 0;
            target = player->position.coordinates;
            target.y.value = self->position.components.y.value;
            self->velocity.y = CalcArcSpeedY(&self->position.coordinates, &target, 768, 64, 1024);
            self->velocity.z = -768;
            self->airborne = 1;
        case 3:
            data->status |= HOROKKO_ATTACKING;
            if (JumpingHorokko_FallAndBounce(self, (int)self->rotation.heading) != 0) {
                SetStateFromVariantA(self);
                self->airborne = 0;
                self->velocity.y = 0;
            }
    }
    g_attackClaimFlagsStorage.frames.current |= 1;
}

/* 0x800E8080 */
void JumpingHorokko_WaitForFlagThenMove(Actor *self)
{
    int flagSet;
    if (self->phase == 0) {
        JumpingHorokko_StartJump(self);
        self->animation = 0;
        *(signed char *)&HOROKKO_DATA(self)->status = (signed char)0x84;
        ENTITY_START_PHASE(self, 1);
    }
    flagSet = IsGameFlagSet((int)self->spawn.values.spawnValue2);
    if (flagSet != 0) {
        self->step = 11;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E81D8 */
void JumpingHorokko_WaitForFlagThenStart(Actor *self)
{
    EntityStats *stats;
    int life;
    if (self->phase == 0) {
        JumpingHorokko_StartJump(self);
        *(signed char *)&HOROKKO_DATA(self)->status = (signed char)0x8f;
        self->animation = 0;
        ENTITY_START_PHASE(self, 1);
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    if (IsGameFlagSet(self->spawn.values.spawnValue2) != 0) {
        stats = g_entityStats[self->type];
        life = stats[self->statsRow].life;
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        self->maxLife = life;
        self->life = life;
    }
}

/* 0x800E7B90 */
void JumpingHorokko_Init(Actor *self)
{
    HorokkoData *data;
    EntityStats *stats;
    int life;
    data = (HorokkoData *)&self->data;
    if (AttachEntityModelVariant(self, g_jumpingHorokkoModelVariants + self->statsRow) == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = g_entityStats[self->type];
    life = stats[self->statsRow].life;
    self->collisionShape = &g_jumpingHorokkoCollisionShape;
    self->extraCollisionShapes = g_jumpingHorokkoExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hitsLeft = 3;
    data->mode = g_jumpingHorokkoStartModes[self->variant & 0xf];
    data->attackSignalData.attackSignal = FindAreaSignalForEntity(self, 0);
    switch (self->variant & 0xf) {
        case 0:
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 2:
            self->pitchAcceleration = self->position.components.x.parts.units;
            self->turnAcceleration = self->position.components.z.parts.units;
            JumpingHorokko_StartJump(self);
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 3:
            self->moveHeading = self->rotation.heading;
            JumpingHorokko_StartJump(self);
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
            break;
        case 4:
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            break;
        case 5:
            self->life = 65535;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0)
                data->mode = 3;
            break;
        case 6:
            self->animation = 0;
            break;
    }
    switch (self->statsRow) {
        case 0:
            break;
        case 3:
        case 5:
            Horokko_SpawnAttachedFlame(self, 0, 140);
            Horokko_SpawnAttachedFlame(self, 1, 64);
            Horokko_SpawnAttachedFlame(self, 3, 64);
    }
    ENTITY_START_STATE(self, 1);
    self->step = g_jumpingHorokkoStartSteps[self->variant & 0xf];
    MarkEntityCell(self->index, 0);
}

/* 0x800E8890 */
void JumpingHorokko_Fall(Actor *self)
{
    int landed;
    HorokkoData *data = HOROKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4c;
            self->phase = 1;
            self->animation = 1;
            self->acceleration.y = 64;
            ResetScale(self);
        case 1:
            landed = JumpingHorokko_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                /* In this stage file the shared helper reads the jumping Horokko's mode table. */
                SetStateFromVariantA(self);
            }
    }
}

/* 0x800E8E94 */
void JumpingHorokko_MoveUntilWall(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8278 */
void JumpingHorokko_StartCircling(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    JumpingHorokko_StartJump(self);
    data->status = 0;
    self->step = 4;
    ENTITY_RESET_PHASE(self);
}

/* 0x800E833C */
void JumpingHorokko_CirclePlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &PLAYER_DATA(&g_player)->player;
    short *speed;
    uint32_t result;
    uint32_t heading;
    int playerDistance;
    uint32_t signal;
    uint32_t playerHeading;
    uint32_t random;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    heading = GetCircleHeadingAroundPlayer(self, (uint16_t *)&data->turnDirectionData.turnDirection, 500, 700);
    speed = &self->velocity.z;
    if (ApproachMagnitude(speed, -16, 384) != 0) {
        *speed = -384;
    }
    TurnEntityToward((struct EntityBody *)self, heading, 32);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    result = FindEntityInNearbyCells((EntityBody *)self, &data->turnDirectionData.turnDirection, 0);
    if (result != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    playerDistance = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
    if (data->waitTimer != 0) {
        data->waitTimer--;
    }
    if (data->waitTimer == 0 && (random = NEXT_RANDOM2(), ((0x2c0 >> (random & 0xf)) & 1) != 0)) {
        if ((self->variant & 0x80) == 0) {
            if (playerDistance < 700 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((signed char)data->attackSignalData.attackSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((signed char)data->attackSignalData.attackSignal, 1);
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
            }
        } else {
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            result = ShortestAngleDelta12((int)self->rotation.heading, (int)playerHeading);
            if (result + 384 < 768 && playerDistance < 1400 && (self->engineFlags & ENGINE_OUT_OF_VIEW) == 0) {
                signal = ReadAreaSignal((signed char)data->attackSignalData.attackSignal, 0);
                if ((signal & 1) == 0) {
                    RaiseAreaSignal((signed char)data->attackSignalData.attackSignal, 1);
                    self->step = 17;
                    ENTITY_RESET_PHASE(self);
                }
            }
        }
    }
    if (((data->mode == 3) && (result == 0)) &&
        ((random = NEXT_RANDOM2(), ((0x80 >> (random & 0xf)) & 1) != 0 && (1536 < playerDistance)))) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8774 */
void Horokko_State2_Step3(Actor *self)
{
    HorokkoData *data;
    int turnDelta;
    short turnSpeed;
    uint32_t random;
    data = (HorokkoData *)&self->data;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 4;
        turnDelta = self->rotation.heading - self->previousRotation.heading;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        turnSpeed = g_jumpingHorokkoSpinSpeeds[random & 0xf];
        data->turnSpeed = turnSpeed;
        if (turnDelta != 0) {
            if (turnDelta < 0) {
                data->turnSpeed = -turnSpeed;
            }
        } else if ((data->turnDirectionData.turnDirection & 1) != 0) {
            data->turnSpeed = -turnSpeed;
        }
        self->velocity.z = -384;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += data->turnSpeed;
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) == 0) {
        Horokko_SetStepFromMode(self);
    }
}

void JumpingHorokko_TurnAwayFromWall(Actor *self)
{
    HorokkoData *data;
    int turnDelta;
    short turnSpeed;
    uint32_t random;
    data = (HorokkoData *)&self->data;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 4;
        turnDelta = self->rotation.heading - self->previousRotation.heading;
        random = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = random;
        turnSpeed = g_jumpingHorokkoSpinSpeeds[random & 0xf];
        data->turnSpeed = turnSpeed;
        if (turnDelta != 0) {
            if (turnDelta < 0) {
                data->turnSpeed = -turnSpeed;
            }
        } else if ((data->turnDirectionData.turnDirection & 1) != 0) {
            data->turnSpeed = -turnSpeed;
        }
        self->velocity.z = -384;
        self->animation = 1;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += data->turnSpeed;
    if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) == 0) {
        SetStateFromVariantA(self);
    }
}

/* 0x800E8F10 */
void JumpingHorokko_ReturnHome(Actor *self)
{
    int16_t *speed;
    int reached;
    uint32_t found;
    uint32_t heading;
    int distance;
    EntityPosition home;
    uint32_t random;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        HOROKKO_DATA(self)->status = 4;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    speed = &self->velocity.z;
    reached = ApproachMagnitude(speed, -16, 384);
    if (reached != 0) {
        *speed = -384;
    }
    home.x.value = (int)(short)self->pitchAcceleration << 16;
    home.z.value = (int)*(short *)&self->turnAcceleration << 16;
    heading = GetHeadingTo(&home, &self->position.coordinates);
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, (int)g_jumpingHorokkoHomeTurnRates[random & 0xf]);
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)(short)*speed);
    found = FindEntityInNearbyCells((EntityBody *)self, &HOROKKO_DATA(self)->turnDirectionData.turnDirection, 0);
    if (found != 0) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (distance < 700) {
        data->mode = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E91E4 */
void JumpingHorokko_KnockedBack(Actor *self)
{
    uint8_t updatedFlags;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        data->status = 6;
        self->animation = 2;
        self->rotation.heading = (uint16_t)data->turnSpeed;
        self->velocity.x = 0;
        self->velocity.z = -672;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
        data->extra.timer = 6;
        data->hitsLeft = 3;
        if (self->life < 0) {
            updatedFlags = data->status | HOROKKO_NO_FALL;
        } else {
            updatedFlags = data->status & ~HOROKKO_NO_FALL;
        }
        data->status = updatedFlags;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if (self->life >= 0) {
        if (data->extra.timer != 0) {
            data->extra.timer--;
        }
        if ((data->extra.timer == 0) && (self->airborne == 0)) {
            SetStateFromVariantA(self);
            return;
        }
    } else {
        data->extra.timer--;
        if ((data->extra.timer == 0) || (self->airborne != 0)) {
            ENTITY_START_STATE(self, 3);
        }
    }
}

/* 0x800E9344 */
void JumpingHorokko_PushedBack(Actor *self)
{
    int landed;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        *(volatile uint8_t *)&data->status = 2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 0;
        self->velocity.x = 0;
        self->velocity.z = -384;
        self->acceleration.z = 64;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    }
    if (self->airborne != 0) {
        landed = JumpingHorokko_FallAndBounce(self, (int)data->turnSpeed);
        if (landed != 0) {
            self->airborne = 0;
            self->velocity.y = 0;
        }
    } else {
        MovePositionAtHeading(&self->position.coordinates, (int)data->turnSpeed, 0, (int)self->velocity.y,
                              (int)self->velocity.z);
    }
    self->velocity.z += self->acceleration.z;
    if (self->velocity.z >= 0) {
        self->velocity.z = 0;
    }
    if (self->velocity.z == 0 && self->airborne == 0) {
        SetStateFromVariantA(self);
    }
}

/* 0x800E9F30 */
int JumpingHorokko_ApplyHitDamage(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hit;
    int damage;
    int lifeLost;
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->turnSpeed = data->hitHeading;
            data->hitsLeft--;
            self->tint = ENTITY_TINT_FLASH;
            self->step = 14;
            ENTITY_RESET_PHASE(self);
            lifeLost = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->turnSpeed = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 15;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 16;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0 || data->hitsLeft <= 0) {
            self->step = 15;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}

/* 0x800EA210 */
uint32_t JumpingHorokko_ReadCollisionFlags(Actor *self)
{
    uint32_t collision;
    HorokkoData *data = HOROKKO_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->contact |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->contact |= 2;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 0x10;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            data->contact |= 4;
        }
    }
    return 0;
}

/* 0x800EA034 */
uint32_t JumpingHorokko_MoveWithCollisionAndBody(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= HOROKKO_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= HOROKKO_CONTACT_WALL_Z;
        }
        if ((data->status & HOROKKO_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= HOROKKO_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= HOROKKO_CONTACT_WALL_Z;
            }
        }
    }
    if (0 <= self->life) {
        QueueCollisionBody(self);
    }
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (self->onEntity == 0) {
            if (16 < result - self->position.components.y.parts.units) {
                data->contact |= 8;
                return 1;
            }
            self->position.components.y.parts.units = (short)result;
            return 0;
        }
    } else if (((data->status & HOROKKO_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800E7EEC */
void JumpingHorokko_Fight(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    EntityPosition *position;
    self->tint = ENTITY_TINT_NORMAL;
    JumpingHorokko_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    position = &self->position.coordinates;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((data->status & HOROKKO_IGNORES_HITS) == 0) {
        JumpingHorokko_ApplyHitDamage(self);
    }
    g_jumpingHorokkoFightSteps[self->step](self);
    if (((signed char)self->animationEvents & 0x80) != 0) {
        PlaySoundAt(SOUND_HOROKKO_STEP, position);
    }
    if (JumpingHorokko_MoveWithCollisionAndBody(self) != 0) {
        self->airborne = 1;
        if ((data->status & HOROKKO_NO_FALL) == 0) {
            self->step = 9;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((data->contact & (HOROKKO_CONTACT_WALL_X | HOROKKO_CONTACT_WALL_Z)) != 0 &&
               (data->status & HOROKKO_IGNORES_WALLS) == 0) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
    if (self->life >= 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            data->status |= HOROKKO_NO_HIT_SPHERE;
            self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
        }
    }
}

/* 0x800E9698 */
void JumpingHorokko_RunCarriedSteps(Actor *self)
{
    if (self->step != 0) {
        JumpingHorokko_ReadCollisionFlags(self);
    }
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_jumpingHorokkoCarriedSteps[self->step](self);
}

/* 0x800E9880 */
void JumpingHorokko_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t landed;
    if (((data->hit.flags & HIT_BODY) != 0) && (0 <= self->life)) {
        self->velocity.z = (short)(-(int)self->velocity.z >> 1);
        self->life = -1;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
    }
    landed = JumpingHorokko_FallAndBounce(self, (int)(int16_t)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->subPhase++;
            self->animation = 2;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (self->life >= 0) {
                if (data->mode != 4) {
                    data->mode = 0;
                }
                ENTITY_START_STATE(self, 1);
                /* This copy uses the jumping Horokko's mode table. */
                SetStateFromVariantA(self);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    JumpingHorokko_MoveWithCollisionAndBody(self);
}

/* 0x800E9748 */
void JumpingHorokko_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->phase = 1;
        self->animation = 5;
        ResetScale(self);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        data->status &= ~HOROKKO_NO_HIT_SPHERE;
        self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
        data->turnSpeed = g_playerRotY;
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -896);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.y;
            self->velocity.z = throwVelocity.z;
            data->status |= HOROKKO_HURTS_ON_TOUCH;
        } else {
            self->velocity.y = -768;
            self->velocity.z = -64;
        }
        self->acceleration.y = 64;
        self->rotation.heading = data->turnSpeed;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        JumpingHorokko_FallAfterThrow(self);
    }
}

/* 0x800E7984 */
void UpdateJumpingHorokko(Actor *self)
{
    HorokkoData *data;
    int hitState;
    PartPosition *bodyPosition;
    uint32_t noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    EntityStats *stats;
    data = HOROKKO_DATA(self);
    g_jumpingHorokkoStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hitState = (signed char)data->status;
        stats = &g_entityStats[self->type][self->statsRow];
        bodyPosition = GetModelPartPosition(self, 0);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & HOROKKO_NO_HIT_SPHERE) == 0) {
            noLockOn = ((hitState & HOROKKO_NO_LOCK_ON) != 0) << 19;
            if (self->state != 3) {
                if ((hitState & HOROKKO_HURTS_ON_TOUCH) == 0) {
                    if ((hitState & HOROKKO_ATTACKING) == 0) {
                        damage = stats->contactDamage;
                        hitKind = HIT_BODY;
                    } else {
                        damage = stats->attackDamage;
                        hitKind = 0x180000;
                    }
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 |
                                     ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                     ((stats->hitStrength << 9 | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) | 0x12,
                                 hitKind | g_jumpingHorokkoHitFlags[self->statsRow] | damage);
                } else {
                    AddHitSphere(&bodyPosition->x, &data->hit,
                                 (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                                 g_jumpingHorokkoHitFlags[self->statsRow] |
                                     ((stats->stunDamage | HIT_FROM_PLAYER) & 0x00ffffffu));
                }
            } else {
                AddHitSphere(&bodyPosition->x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (HIT_RECORD_ATTACKER_DIRECTION | 0x12),
                             HIT_TOUCH);
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800E944C */
void JumpingHorokko_AttackPlayer(Actor *self)
{
    /* This position is prepared but never passed to the shot. */
    EntityPosition playerPosition;
    HorokkoData *data = HOROKKO_DATA(self);
    Player *player = &g_player;
    SceneObject *shot;
    Unit *muzzleFlash;
    uint32_t playerHeading;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 3;
            NEXT_RANDOM2();
            data->waitTimer = g_jumpingHorokkoCooldowns[g_randomSeed & 0xf];
            self->phase++;
            break;
        case 1:
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, playerHeading, 32);
            RaiseAreaSignal((int)(signed char)data->attackSignalData.attackSignal, 1);
            if (self->animationFrame == 11) {
                playerPosition.x.value = player->position.components.x.value;
                playerPosition.y.value = player->position.components.y.value - 0x640000;
                playerPosition.z.value = player->position.components.z.value;
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 7;
                    shot->variant = 1;
                    shot->position.components.x.value = self->position.components.x.value;
                    shot->position.components.y.value = self->position.components.y.value - 0x400000;
                    shot->position.components.z.value = self->position.components.z.value;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = self->rotation.heading;
                    shot->rotation.roll = 0;
                    shot->moveHeading = 32;
                    shot->velocity.x = 0;
                    shot->velocity.y = -256;
                    shot->velocity.z = -512;
                    shot->acceleration.y = 32;
                    shot->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].shotDamage;
                    shot->spawn.values.spawnValue2 = 0x161;
                }
                muzzleFlash = CreateCommonUnit();
                if (muzzleFlash != 0) {
                    muzzleFlash->flags = 3;
                    muzzleFlash->type = 0;
                    muzzleFlash->variant = 3;
                    muzzleFlash->spawnFlags |= 2;
                    muzzleFlash->position.x = shot->position.components.x.parts.units;
                    muzzleFlash->position.y = shot->position.components.y.parts.units;
                    muzzleFlash->position.z = shot->position.components.z.parts.units;
                    muzzleFlash->spawn.values.spawnValue = 0xc0;
                }
                self->phase++;
            }
            break;
        case 2:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800E8918 */
void JumpingHorokko_ShakeThenLunge(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->extra.timer = 90;
            NEXT_RANDOM2();
            data->waitTimer = g_jumpingHorokkoCooldowns[g_randomSeed & 0xf];
        case 1:
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->scale.x = (data->extra.timer & 1) * 32 + 512;
            self->scale.y = 512 - (data->extra.timer & 1) * 32;
            self->scale.z = (data->extra.timer & 1) * 32 + 512;
            if (--data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                ResetScale(self);
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 2;
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = -768;
            data->extra.timer = 15;
            PlaySoundAt(SOUND_HOROKKO_LUNGE, &self->position.coordinates);
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            data->status |= HOROKKO_ATTACKING;
    }
    g_gameplayState.attackClaimFlags.frames.current |= 1;
}

/* 0x800E9A3C */
void JumpingHorokko_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityStats *stats;
    Model *explosion;
    HorokkoData *data = HOROKKO_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    JumpingHorokko_ReadCollisionFlags(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->step == 0) {
        self->step = 1;
        data->extra.timer = 20;
        if (self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        self->animation = 2;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
        CountEnemyDefeat();
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 5) {
        data->status |= HOROKKO_NO_LOCK_ON;
    }
    if (--data->extra.timer == 0) {
        stats = g_entityStats[self->type] + self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    JumpingHorokko_MoveWithCollisionAndBody(self);
    if ((signed char)self->wasAirborne != 0 && (self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800E9C7C */
void JumpingHorokko_SinkIntoGround(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int floorHeight;
    uint32_t zone;
    PartPosition *partPosition;
    EntityPosition *position = &self->position.coordinates;
    HorokkoData *data = HOROKKO_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = *position;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->step == 0) {
        self->animation = 4;
        data->extra.timer = 0;
        PlaySoundAt(SOUND_SINK_INTO_GROUND, position);
        self->step = 1;
        return;
    }
    self->position.components.y.value += 0x100000;
    floorHeight = GetEntityFloorHeight(self);
    if (data->extra.timer % 3 == 0) {
        zone = GetMapCellZone(position);
        NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, (g_randomSeed & 3) + 1);
        SpawnSmokePuffVariant5At(partPosition->x, floorHeight - 10, partPosition->z, zone);
        if (data->extra.timer == 0) {
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
            SpawnEffectUnitByKind(self->position.components.x.parts.units, floorHeight,
                                  self->position.components.z.parts.units, zone);
        }
    }
    data->extra.timer++;
    if (floorHeight < self->position.components.y.parts.units - 180) {
        RemoveActor(self);
    }
}

/* 0x800E82B8 */
void JumpingHorokko_StartJump(Actor *self)
{
    uint32_t random;
    self->animation = 1;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -384;
    self->acceleration.z = -16;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    HOROKKO_DATA(self)->turnDirectionData.turnDirection = random & 1;
    ResetScale(self);
    self->engineFlags = self->engineFlags & ~ENGINE_ALWAYS_IN_VIEW;
}

/* 0x800E9050 */
void JumpingHorokko_WaitForFlagThenCircle(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t seed;
    int gameFlag;
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->acceleration.z = 0;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        data->turnDirectionData.turnDirection = seed & 1;
        ResetScale(self);
        self->phase = 1;
        self->engineFlags &= ~ENGINE_ALWAYS_IN_VIEW;
    }
    gameFlag = self->spawn.values.spawnValue2;
    /* gameFlag is sign-extended, so it never equals 0xFFFF and the flag is always checked. */
    if (gameFlag != 0xFFFF && IsGameFlagSet(gameFlag) != 0) {
        data->mode = 0;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E80E8 */
void JumpingHorokko_DropToFloor(Actor *self)
{
    int landed;
    uint32_t random;
    if (self->phase == 0) {
        self->animation = 2;
        *(signed char *)&HOROKKO_DATA(self)->status = -0x3c;
        self->velocity.y = 64;
        self->acceleration.y = 64;
        self->velocity.z = 0;
        self->airborne = 1;
        ENTITY_START_PHASE(self, 1);
    }
    landed = JumpingHorokko_FallAndBounce(self, (int)self->rotation.heading);
    if (landed != 0) {
        if (self->subPhase == 0) {
            self->velocity.z = -128;
            random = NEXT_RANDOM2();
            self->rotation.heading = (short)((random & 0xff) << 4);
            self->subPhase++;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            return;
        }
        SetStateFromVariantA(self);
        self->velocity.y = 0;
        self->airborne = 0;
    }
}

/* 0x800E9110 */
void JumpingHorokko_Flinch(Actor *self)
{
    HorokkoData *data = HOROKKO_DATA(self);
    uint32_t hitWall;
    if (self->phase == 0) {
        ENTITY_START_PHASE(self, 1);
        *(volatile uint8_t *)&data->status = 6;
        self->animation = 0;
        self->velocity.z = 0;
        if (self->airborne != 0) {
            self->acceleration.y = 64;
        } else {
            self->velocity.y = 0;
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        ResetScale(self);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (self->airborne == 0) {
            SetStateFromVariantA(self);
        }
    }
    if (self->airborne == 0) {
        return;
    }
    hitWall = JumpingHorokko_FallAndBounce(self, (int)self->rotation.heading);
    if (hitWall != 0) {
        self->airborne = 0;
        self->velocity.y = 0;
    }
}
